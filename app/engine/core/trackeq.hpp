// Égaliseur de piste (musique, jeu, périphérique) : 5 bandes — basses (étagère grave), bas-médiums, médiums, présence (cloches), aigus (étagère aiguë) —
// chacune de -12 à +12 dB avec sa fréquence réglable, plus un gain d'entrée pour ne pas saturer quand on booste.
// Un exemplaire par chemin (casque, stream) : chaque chemin garde son propre état de filtre, comme les effets du micro.
// Latence nulle (filtres récursifs, pas de buffer). Éteint ou à plat : aucun calcul, le son passe tel quel.
// Portable, testé sous Linux (réponse mesurée avec des sinus, comparée à la formule utilisée pour dessiner la courbe de la page).
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <initializer_list>
#include <string>
#include "fx.hpp"
#include "mixer.hpp"

namespace soriq {

constexpr int kTeqBands = 5;
struct TeqBandSpec { double loHz, hiHz, defHz; };
constexpr TeqBandSpec kTeqSpec[kTeqBands] = {{40, 300, 100}, {100, 800, 250}, {400, 3000, 1000}, {1500, 8000, 4000}, {4000, 16000, 10000}};
constexpr float kTeqMaxDb = 12.f, kTeqPreMinDb = -12.f, kTeqPreMaxDb = 6.f;
constexpr double kTeqQ = 1.0;

struct TrackEqParams {
    std::atomic<bool> on{false};
    std::atomic<float> preampDb{0.f};
    std::atomic<float> db[kTeqBands];
    std::atomic<float> hz[kTeqBands];
    TrackEqParams() { for (int i = 0; i < kTeqBands; ++i) { db[i] = 0.f; hz[i] = static_cast<float>(kTeqSpec[i].defHz); } }
};

// Réglages « comme avant » : retrouver le son que l'utilisateur avait sous son ancien mixeur (graves et aigus poussés, sans baisse du gain d'entrée).
//  - musique et jeu : basses +8 dB, aigus +4 dB ; sons du système et alertes du stream : aigus +4 dB seulement ;
//  - les applis de discussion (leurs voix ne doivent pas être gonflées en graves) et les périphériques restent à plat.
// Appliqués une seule fois par piste (au premier ajout, ou au premier lancement après la mise à jour si la piste était à plat) : jamais par-dessus un réglage choisi.
enum class TeqDefault { None, MusicGame, Alerts };
constexpr float kTeqPresetMusicGame[kTeqBands] = {8.f, 0.f, 0.f, 0.f, 4.f};
constexpr float kTeqPresetAlerts[kTeqBands] = {0.f, 0.f, 0.f, 0.f, 4.f};

inline std::string teqLower(std::string s) { for (char& c : s) if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); return s; }
inline bool teqHasAny(const std::string& s, std::initializer_list<const char*> words) { for (const char* w : words) if (s.find(w) != std::string::npos) return true; return false; }

inline TeqDefault teqDefaultFor(const std::string& kind, const std::string& name) {
    if (kind != "app") return TeqDefault::None;
    const std::string n = teqLower(name);
    if (teqHasAny(n, {"discord", "teams", "zoom", "skype", "teamspeak", "mumble", "whatsapp", "telegram", "slack", "webex"})) return TeqDefault::None;
    if (teqHasAny(n, {"tiktok", "live studio", "livestudio", "tikfinity", "obs", "streamlabs", "streamelements", "twitch"})) return TeqDefault::Alerts;
    return TeqDefault::MusicGame;
}
inline bool teqIsPlain(const TrackEqParams& p) {     // éteint et à plat : rien n'a été réglé
    if (p.on.load() || p.preampDb.load() != 0.f) return false;
    for (int i = 0; i < kTeqBands; ++i) if (p.db[i].load() != 0.f) return false;
    return true;
}
inline void teqApplyDefault(TrackEqParams& p, TeqDefault d) {
    if (d == TeqDefault::None) return;
    const float* g = d == TeqDefault::MusicGame ? kTeqPresetMusicGame : kTeqPresetAlerts;
    for (int i = 0; i < kTeqBands; ++i) { p.db[i] = g[i]; p.hz[i] = static_cast<float>(kTeqSpec[i].defHz); }
    p.preampDb = 0.f; p.on = true;
}

inline Biquad teqBand(int i, double sr, double hz, double db) {
    hz = std::clamp(hz, kTeqSpec[i].loHz, std::min(kTeqSpec[i].hiHz, sr * 0.45));
    db = std::clamp(db, -static_cast<double>(kTeqMaxDb), static_cast<double>(kTeqMaxDb));
    return i == 0 ? Biquad::lowShelf(sr, hz, db) : i == kTeqBands - 1 ? Biquad::highShelf(sr, hz, db) : Biquad::peaking(sr, hz, db, kTeqQ);
}
inline double biquadMagDb(const Biquad& b, double sr, double f) {      // |H(e^jw)| en dB
    const double w = 2 * kPi * f / sr, c1 = std::cos(w), s1 = std::sin(w), c2 = std::cos(2 * w), s2 = std::sin(2 * w);
    const double nr = b.b0 + b.b1 * c1 + b.b2 * c2, ni = -(b.b1 * s1 + b.b2 * s2), dr = 1 + b.a1 * c1 + b.a2 * c2, di = -(b.a1 * s1 + b.a2 * s2);
    return 10.0 * std::log10((nr * nr + ni * ni) / (dr * dr + di * di));
}
// Réponse de l'égaliseur seul (sans le gain d'entrée) à la fréquence f. Même formule que la courbe dessinée par la page.
inline double teqResponseDb(const TrackEqParams& p, double sr, double f) {
    if (!p.on.load()) return 0.0;
    double d = 0; for (int i = 0; i < kTeqBands; ++i) d += biquadMagDb(teqBand(i, sr, p.hz[i].load(), p.db[i].load()), sr, f);
    return d;
}

class TrackEq {
public:
    explicit TrackEq(float sr = 48000.f) : sr_(sr), pre_(sr) { pre_.jumpTo(1.f); for (auto& v : cd_) v = 1e9f; for (auto& v : cf_) v = 1e9f; }
    void init(float sr) { *this = TrackEq(sr); }                       // à appeler avant que les fils audio ne voient la piste
    void reset() { for (auto& b : band_) b.clear(); active_ = false; pre_.jumpTo(1.f); }
    void process(float* x, std::size_t n, const TrackEqParams& p) {
        const bool on = p.on.load();
        float g[kTeqBands], f[kTeqBands]; bool flat = true;
        for (int i = 0; i < kTeqBands; ++i) { g[i] = on ? std::clamp(p.db[i].load(), -kTeqMaxDb, kTeqMaxDb) : 0.f; f[i] = p.hz[i].load(); if (g[i] != 0.f) flat = false; }
        const float pre = on ? std::clamp(p.preampDb.load(), kTeqPreMinDb, kTeqPreMaxDb) : 0.f; if (pre != 0.f) flat = false;
        if (flat && !active_) return;                                   // à plat depuis un moment : le son passe tel quel, aucun calcul
        for (int i = 0; i < kTeqBands; ++i) if (g[i] != cd_[i] || f[i] != cf_[i]) {            // on ne recalcule que si un réglage a bougé ; l'état du filtre est gardé (pas de clic)
            Biquad nb = teqBand(i, sr_, f[i], g[i]); nb.z1 = band_[i].z1; nb.z2 = band_[i].z2; band_[i] = nb; cd_[i] = g[i]; cf_[i] = f[i];
        }
        const float lin = std::pow(10.f, pre / 20.f);
        pre_.process(x, x, n, lin);
        for (std::size_t k = 0; k < n; ++k) { float v = x[k]; for (int i = 0; i < kTeqBands; ++i) v = band_[i].process(v); x[k] = v; }
        if (flat) { for (auto& b : band_) b.clear(); active_ = false; } else active_ = true;     // retour à plat : un dernier bloc pour finir en douceur, puis on repart d'un état propre
    }
private:
    float sr_; SmoothGain pre_; Biquad band_[kTeqBands]; float cd_[kTeqBands], cf_[kTeqBands]; bool active_ = false;
};

}  // namespace soriq
