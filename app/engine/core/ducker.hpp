// Ducking : quand tu parles, les pistes choisies (la musique par exemple) baissent, puis remontent quand tu te tais.
// Le détecteur écoute ta voix APRÈS les effets (anti-bruit compris) : un clavier que le gate coupe ne fait rien baisser.
// Portable, testé sous Linux (tests/core_tests.cpp). Aucune allocation : le fil audio fournit les tampons.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <string>

namespace soriq {

class Ducker {
public:
    static constexpr float kAttackMs = 30.f, kHoldMs = 400.f;    // baisse vite, attend entre deux mots avant de remonter
    void init(float sr) { sr_ = sr; gain_ = 1.f; env_ = 0.f; hold_ = 0; }

    // Écoute `voice` (nul ou armed faux : personne ne parle) et écrit dans `gain` le gain à appliquer aux pistes qui baissent.
    void process(const float* voice, float* gain, std::size_t n, bool armed, float thresholdDb, float amountDb, float releaseMs) {
        const float thr = std::pow(10.f, std::clamp(thresholdDb, -60.f, 0.f) / 20.f);
        const float low = lowGain(amountDb), decay = coef(10.f);
        const long holdN = static_cast<long>(kHoldMs * 0.001f * sr_);
        for (std::size_t i = 0; i < n; ++i) {
            const float x = armed && voice ? std::fabs(voice[i]) : 0.f;
            env_ = x > env_ ? x : env_ * (1.f - decay);
            if (armed && env_ > thr) hold_ = holdN; else if (hold_ > 0) --hold_;
            if (!armed) hold_ = 0;
            gain[i] = step(hold_ > 0 ? low : 1.f, releaseMs);
        }
    }
    // Un second chemin (le casque, sur son propre fil) suit la même décision : `target` est le gain visé par le premier.
    void follow(float target, float* gain, std::size_t n, float releaseMs) { for (std::size_t i = 0; i < n; ++i) gain[i] = step(std::clamp(target, 0.f, 1.f), releaseMs); }
    bool talking() const { return hold_ > 0; }
    float current() const { return gain_; }
    static float lowGain(float amountDb) { return std::pow(10.f, -std::clamp(amountDb, 0.f, 40.f) / 20.f); }

private:
    float coef(float ms) const { return 1.f - std::exp(-1.f / (std::max(1.f, ms) * 0.001f * sr_)); }
    float step(float target, float releaseMs) {
        gain_ += (target - gain_) * coef(target < gain_ ? kAttackMs : releaseMs / 3.f);   // « remontée » = à 95 % au bout du temps choisi
        if (std::fabs(target - gain_) < 1e-3f) gain_ = target;
        return gain_;
    }
    float sr_ = 48000.f, gain_ = 1.f, env_ = 0.f;
    long hold_ = 0;
};

// Une application de musique, d'après son nom : elle baisse par défaut quand tu parles, et reste hors de la VOD.
inline bool isMusicApp(const std::string& name) {
    std::string n = name; for (char& c : n) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    for (const char* w : {"spotify", "deezer", "apple music", "applemusic", "youtube music", "tidal", "amazon music", "soundcloud", "vlc", "foobar", "aimp", "musicbee", "winamp", "itunes", "pretzel", "qobuz", "musique", "music"})
        if (n.find(w) != std::string::npos) return true;
    return false;
}

}  // namespace soriq
