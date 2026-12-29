// Gains du mélangeur : dB -> linéaire, lissage anti-craquement, envois « casque » et « stream » indépendants.
// Portable (aucune dépendance Windows) : testé sous Linux dans tests/core_tests.cpp.
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>

namespace soriq {

inline float dbToLin(float db) { return db <= -90.f ? 0.f : std::pow(10.f, db / 20.f); }

// Gain avec lissage (filtre à un pôle) : un changement de volume ou de muet ne fait pas de « clic ».
class SmoothGain {
public:
    explicit SmoothGain(float sampleRate, float timeMs = 5.f)
        : alpha_(1.f - std::exp(-1.f / (std::max(0.1f, timeMs) * 0.001f * sampleRate))) {}
    void jumpTo(float lin) { cur_ = lin; }
    // Applique le gain visé `target` (linéaire) à n échantillons.
    void process(const float* in, float* out, std::size_t n, float target) {
        for (std::size_t i = 0; i < n; ++i) { cur_ += (target - cur_) * alpha_; out[i] = in[i] * cur_; }
    }
    float current() const { return cur_; }
private:
    float alpha_;
    float cur_ = 0.f;
};

// Réglages d'une source (strip) vers deux sorties. Écrits par l'interface, lus par les fils audio.
// Le volume du casque ne touche JAMAIS celui du stream : ce sont deux lignes distinctes (besoin n°1).
struct StripSends {
    std::atomic<float> headDb{0.f};
    std::atomic<float> streamDb{-6.f};
    std::atomic<bool> headMute{false};
    std::atomic<bool> streamMute{false};
    std::atomic<bool> duck{false};     // « baisse quand je parle » (voir ducker.hpp)
    std::atomic<bool> toVod{true};     // présent dans la VOD (3e sortie, seulement si elle est configurée)
    std::atomic<bool> toStream{true}, toObs{true};   // routage de la source vers chaque sortie « stream » : la 1re (ex. Discord) et la 2e (OBS, seulement si un 2e câble est configuré). Par défaut vers les deux.
    std::atomic<bool> solo{false};    // « Solo » : quand au moins une source est solo, le CASQUE n'entend que les sources solo. Le stream n'est jamais touché. Jamais enregistré : on ne relance pas Soriq avec un casque muet.
    float headTarget() const { return headMute.load() ? 0.f : dbToLin(headDb.load()); }
    // Casque avec solo : si une autre source est solo et pas celle-ci, elle devient silencieuse (le gain lisse le passage, pas de claquement).
    float headTargetSolo(bool anySolo) const { return anySolo && !solo.load() ? 0.f : headTarget(); }
    float streamTarget() const { return streamMute.load() ? 0.f : dbToLin(streamDb.load()); }
    static float clampDb(float db) { return std::clamp(db, -90.f, 60.f); }
};

// Ajoute `in` à `out` si la route est ouverte ; un changement de route est une rampe sur le bloc (pas de claquement). `cur` = état de la rampe (0 fermé, 1 ouvert), propre à un fil audio.
inline void addRouted(float* out, const float* in, std::size_t n, float& cur, bool on) {
    const float tgt = on ? 1.f : 0.f;
    if (cur == tgt) { if (on) for (std::size_t i = 0; i < n; ++i) out[i] += in[i]; return; }
    const float step = (tgt - cur) / static_cast<float>(n ? n : 1);
    for (std::size_t i = 0; i < n; ++i) { cur += step; out[i] += in[i] * cur; }
    cur = tgt;
}

}  // namespace soriq
