// Renfort du casque : « Booster de basses » et « Égalisation du niveau sonore », comme les améliorations de la sortie Windows,
// mais appliqués par Soriq (qui tient le casque en exclusif : Windows ne peut plus les appliquer lui-même).
// Casque seulement : le vocal et le live ne sont jamais touchés. Latence nulle (étagère récursive + compresseur sans anticipation).
// Éteint, le son passe tel quel (aucun calcul) ; allumer ou éteindre se fait par un fondu de 5 ms (pas de clic).
// Portable, testé sous Linux.
#pragma once
#include <algorithm>
#include <cmath>
#include "fx.hpp"

namespace soriq {

constexpr float kHbBassMaxDb = 12.f, kHbBassMinHz = 40.f, kHbBassMaxHz = 250.f, kHbLevelThrDb = -24.f;

class HeadBoost {
public:
    explicit HeadBoost(float sr = 48000.f) : sr_(sr) { fade_ = msToCoef(5.f, sr); aA_ = msToCoef(10.f, sr); aR_ = msToCoef(300.f, sr); }
    void init(float sr) { *this = HeadBoost(sr); }
    void reset() { shelf_.clear(); gr_ = 0.f; bassAmt_ = levelAmt_ = 0.f; }
    void process(float* x, std::size_t n, const HeadBoostParams& p) {
        const float bassT = p.bassOn.load() ? 1.f : 0.f, levelT = p.levelOn.load() ? 1.f : 0.f;
        if (bassT == 0.f && levelT == 0.f && bassAmt_ < 1e-4f && levelAmt_ < 1e-4f) { bassAmt_ = levelAmt_ = 0.f; return; }   // éteint depuis un moment : le son passe tel quel
        const float db = std::clamp(p.bassDb.load(), 0.f, kHbBassMaxDb), hz = std::clamp(p.bassHz.load(), kHbBassMinHz, kHbBassMaxHz), pct = std::clamp(p.levelPct.load(), 0.f, 100.f);
        if (db != cDb_ || hz != cHz_) { Biquad nb = Biquad::lowShelf(sr_, hz, db); nb.z1 = shelf_.z1; nb.z2 = shelf_.z2; shelf_ = nb; cDb_ = db; cHz_ = hz; }
        const float ratio = 1.f + 3.f * pct * 0.01f, makeup = 6.f * pct * 0.01f;   // 0 % : rapport 1 (rien) ; 100 % : rapport 4 et +6 dB de compensation (les sons faibles montent, les forts descendent)
        for (std::size_t i = 0; i < n; ++i) {
            bassAmt_ += (bassT - bassAmt_) * fade_; levelAmt_ += (levelT - levelAmt_) * fade_;
            float v = x[i];
            if (bassAmt_ > 1e-4f || bassT > 0.f) { const float w = shelf_.process(v); v += (w - v) * bassAmt_; }
            if (levelAmt_ > 1e-4f || levelT > 0.f) {
                const float target = Compressor::gainReductionDb(linToDb(std::fabs(v)), kHbLevelThrDb, ratio);
                gr_ = flushTiny(gr_ + (target - gr_) * (target < gr_ ? aA_ : aR_));
                const float w = v * dbToLinFast(gr_ + makeup); v += (w - v) * levelAmt_;
            }
            x[i] = v;
        }
    }
private:
    float sr_, fade_ = 0.f, aA_ = 0.f, aR_ = 0.f, bassAmt_ = 0.f, levelAmt_ = 0.f, cDb_ = -1.f, cHz_ = -1.f, gr_ = 0.f;
    Biquad shelf_;
};

}  // namespace soriq
