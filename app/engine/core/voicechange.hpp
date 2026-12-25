// Changeur de voix (hauteur + timbre) pour le chemin STREAM seulement : « femme », « homme très grave », ou réglage libre.
// Moteur : Signalsmith Stretch (MIT, third_party/signalsmith), un « phase vocoder » : hauteur ET formants réglables séparément.
// Règle produit : COUPÉ = aucun calcul et aucun retard (le son passe tel quel). ALLUMÉ = le stream est retardé de kLatency (50 ms),
// le casque n'est jamais concerné. Passer de l'un à l'autre se fait par un fondu enchaîné de 20 ms (pas de « clic »).
// Allocation à l'init seulement ; un seul fil appelle process().
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <vector>
#include "signalsmith-stretch/signalsmith-stretch.h"

namespace soriq {

class VoiceChanger {
public:
    static constexpr float kBlockSeconds = 0.05f;        // taille de bloc = latence (mesuré : 50 ms)
    static constexpr float kIntervalSeconds = 0.0125f;
    VoiceChanger() : st_(20260101) {}                    // graine fixe : pas de std::random_device (comportement variable sous mingw)
    VoiceChanger(const VoiceChanger&) = delete; VoiceChanger& operator=(const VoiceChanger&) = delete;

    void init(float sr) {                                // hors du fil audio
        sr_ = sr;
        st_.configure(1, static_cast<int>(sr * kBlockSeconds), static_cast<int>(sr * kIntervalSeconds), false);
        latency_ = st_.inputLatency() + st_.outputLatency();
        step_ = 1.f / (0.020f * sr);
        in_.assign(kChunk, 0.f); out_.assign(kChunk, 0.f);
        st_.setTransposeSemitones(0.f); st_.setFormantSemitones(0.f, false);
        ready_ = true;
    }
    bool ready() const { return ready_; }
    int latencySamples() const { return latency_; }      // retard du son transformé, en échantillons
    bool running() const { return running_; }

    // x : n échantillons mono, remplacés sur place. Sans init() : le son passe tel quel.
    void process(float* x, std::size_t n, bool on, float pitchSt, float formantSt) {
        if (!ready_) return;
        if (!on && !running_) return;                    // coupé et au repos : rien à calculer, aucun retard
        if (on && !running_) { st_.reset(); fed_ = 0; mix_ = 0.f; running_ = true; lastP_ = lastF_ = 1e9f; }
        const float p = std::min(12.f, std::max(-12.f, pitchSt)), f = std::min(6.f, std::max(-6.f, formantSt));
        if (p != lastP_ || f != lastF_) { st_.setTransposeSemitones(p); st_.setFormantSemitones(f, false); lastP_ = p; lastF_ = f; }
        std::size_t done = 0;
        while (done < n) {
            const std::size_t m = std::min<std::size_t>(kChunk, n - done);
            std::copy(x + done, x + done + m, in_.begin());
            float* ip[1] = {in_.data()}; float* op[1] = {out_.data()};
            st_.process(ip, static_cast<int>(m), op, static_cast<int>(m));
            for (std::size_t i = 0; i < m; ++i) {
                ++fed_;
                const bool valid = fed_ > static_cast<long>(latency_);          // la sortie ne contient la voix qu'après un temps de latence
                const float target = (on && valid) ? 1.f : 0.f;
                if (mix_ < target) mix_ = std::min(target, mix_ + step_); else if (mix_ > target) mix_ = std::max(target, mix_ - step_);
                const float dry = in_[i];
                x[done + i] = dry + mix_ * (flush(out_[i]) - dry);
            }
            done += m;
        }
        if (!on && mix_ <= 0.f) running_ = false;        // fondu de sortie fini : on arrête de calculer
    }

private:
    static constexpr std::size_t kChunk = 2048;
    static float flush(float v) { return std::isfinite(v) ? v : 0.f; }
    signalsmith::stretch::SignalsmithStretch<float> st_;
    std::vector<float> in_, out_;
    float sr_ = 48000.f, step_ = 0.001f, mix_ = 0.f, lastP_ = 1e9f, lastF_ = 1e9f;
    int latency_ = 0; long fed_ = 0; bool running_ = false, ready_ = false;
};

}  // namespace soriq
