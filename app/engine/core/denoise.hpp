// Anti-bruit de voix par réseau de neurones (RNNoise, BSD) : pour le chemin STREAM seulement.
// Règle produit : le casque reste instantané (jamais de réseau de neurones dans son chemin). Le stream accepte ~20 ms de plus :
// RNNoise travaille par trames de 480 échantillons (10 ms à 48 kHz) ET sa sortie est elle-même en retard d'une trame sur son entrée
// (mesuré : 479 échantillons). La sortie est donc TOUJOURS retardée de 960 échantillons (20 ms), activé ou non, et le son d'origine
// est retardé pareil pour rester aligné avec le son nettoyé : activer / couper = un simple fondu de 5 ms, pas de « clic », pas de filtre en peigne.
// Allocation à l'initialisation seulement (rnnoise_create) ; aucune dans process(). Un seul fil appelle process().
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>
extern "C" {
#include "../third_party/rnnoise/rnnoise.h"
}

namespace soriq {

class VoiceDenoiser {
public:
    static constexpr int kFrame = 480;       // 10 ms à 48 kHz : taille imposée par RNNoise
    static constexpr int kLatency = 2 * kFrame;  // retard constant du chemin, en échantillons (20 ms)
    VoiceDenoiser() = default;
    VoiceDenoiser(const VoiceDenoiser&) = delete; VoiceDenoiser& operator=(const VoiceDenoiser&) = delete;
    ~VoiceDenoiser() { if (st_) rnnoise_destroy(st_); }

    bool init() {                            // à appeler hors du fil audio
        if (st_) return true;
        st_ = rnnoise_create(nullptr);
        in_.assign(kFrame, 0.f); wetFrame_.assign(kFrame, 0.f); dryOut_.assign(kFrame, 0.f); dryHold_.assign(kFrame, 0.f); out_.assign(kFrame, 0.f);
        return st_ != nullptr;
    }
    bool ready() const { return st_ != nullptr; }
    float lastVoiceProbability() const { return vad_; }

    // x : n échantillons mono (±1.0), remplacés sur place par la même chose retardée de kLatency, nettoyée à `amount` (0..1) si `on`.
    // Sans init() réussi : le son passe tel quel, SANS retard (le moteur reste utilisable si le réseau ne démarre pas).
    void process(float* x, std::size_t n, bool on, float amount) {
        if (!st_) return;
        const float target = on ? std::min(1.f, std::max(0.f, amount)) : 0.f;
        for (std::size_t i = 0; i < n; ++i) {
            const float dryIn = x[i];
            in_[fill_] = dryIn * 32768.f;
            const float wet = wetFrame_[fill_], dry = dryOut_[fill_];
            if (mix_ < target) mix_ = std::min(target, mix_ + kStep); else if (mix_ > target) mix_ = std::max(target, mix_ - kStep);
            x[i] = dry + mix_ * (wet - dry);
            if (++fill_ == kFrame) {
                fill_ = 0;
                dryOut_ = dryHold_;                                            // le son d'origine qui correspond à la sortie de RNNoise (une trame plus tôt)
                for (int k = 0; k < kFrame; ++k) dryHold_[k] = in_[k] * (1.f / 32768.f);
                // Le réseau garde un recouvrement d'une trame à l'autre : s'il saute des trames, la première après la coupure « claque ».
                // On le laisse donc tourner pendant 2 s après l'arrêt (reprise sans accroc), puis on arrête de calculer pour économiser le processeur.
                const bool run = on || mix_ > 0.f || idle_ < kIdleFrames;
                if (run) {
                    if (on || mix_ > 0.f) idle_ = 0; else ++idle_;
                    if (resumed_) { warm_ = kWarmFrames; resumed_ = false; }   // reprise après une longue pause : le réseau a perdu le fil, on le laisse se recaler
                    vad_ = rnnoise_process_frame(st_, out_.data(), in_.data());
                    for (int k = 0; k < kFrame; ++k) wetFrame_[k] = out_[k] * (1.f / 32768.f);
                    if (warm_ > 0) { --warm_; wetFrame_ = dryOut_; }           // pendant le recalage : son d'origine
                } else {
                    resumed_ = true;
                    wetFrame_ = dryOut_;
                }
            }
        }
    }

private:
    static constexpr float kStep = 1.f / (0.005f * 48000.f);   // fondu de 5 ms
    static constexpr int kIdleFrames = 200;                    // 2 s sans effet : on arrête de calculer
    static constexpr int kWarmFrames = 5;                      // 50 ms de recalage à la reprise
    DenoiseState* st_ = nullptr;
    std::vector<float> in_, out_, wetFrame_, dryOut_, dryHold_;
    int fill_ = 0, idle_ = kIdleFrames, warm_ = 0; bool resumed_ = true; float mix_ = 0.f, vad_ = 0.f;
};

}  // namespace soriq
