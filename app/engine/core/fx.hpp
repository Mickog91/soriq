// Effets natifs de Soriq : gate, égaliseur 3 bandes, compresseur, écho, réverbération, limiteur de sortie.
// Règle produit (besoin n°1 : retour casque sans décalage) : AUCUN de ces effets ne retarde le son.
//   - pas d'anticipation (lookahead) : latence = 0 échantillon, le casque les entend sans délai ;
//   - le repère « Écoute » (monitor_marker.hpp) décide quels effets le casque entend ; le stream les reçoit tous ;
//   - activer / couper un effet se fait par un fondu de 5 ms (pas de « clic »).
// Portable (aucune dépendance Windows) et sans allocation dans le fil audio (sauf au tout premier appel).
// Les réglages sont des atomiques : l'API les écrit, les fils audio les lisent.
#pragma once
#include "audio_health.hpp"
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <vector>
#include "mixer.hpp"
#include "monitor_marker.hpp"

namespace soriq {

inline float linToDb(float lin) { return 20.f * std::log10(std::max(lin, 1e-9f)); }
inline float dbToLinFast(float db) { return std::exp(db * 0.115129255f); }          // 10^(db/20)
inline float flushTiny(float v) { return std::fabs(v) < 1e-20f ? 0.f : v; }   // évite les nombres dénormalisés (ralentissent le processeur)
constexpr double kPi = 3.14159265358979323846;
inline float msToCoef(float ms, float sr) { return 1.f - std::exp(-1.f / (std::max(0.01f, ms) * 0.001f * sr)); }

// ───────────────────────── réglages (écrits par l'API, lus par le fil audio) ─────────────────────────
struct GateParams {
    std::atomic<bool>  on{false};
    std::atomic<float> thresholdDb{-50.f}, attackMs{2.f}, releaseMs{150.f}, rangeDb{-60.f};
};
struct EqParams {   // préréglage « voix » léger par défaut : un peu moins de grave, un peu de présence et d'air
    std::atomic<bool>  on{false};
    std::atomic<float> lowDb{-2.f}, midDb{2.f}, midHz{2500.f}, highDb{3.f};
};
struct CompParams {
    std::atomic<bool>  on{false};
    std::atomic<float> thresholdDb{-20.f}, ratio{3.f}, attackMs{10.f}, releaseMs{150.f}, makeupDb{3.f};
};
struct NrParams {   // anti-bruit de voix par réseau de neurones (RNNoise) : chemin STREAM seulement, jamais dans le casque (voir denoise.hpp)
    std::atomic<bool>  on{false};
    std::atomic<float> amountPct{100.f};   // 0..100 : part de son nettoyé mélangée au son d'origine
};
struct ReverbParams {   // réverbération « en parallèle » : la voix directe n'est jamais retardée, on AJOUTE seulement l'écho de salle → latence 0
    std::atomic<bool>  on{false};           // dans le stream ; dans le casque seulement si FxParams::monitorFx est allumé
    std::atomic<float> mixPct{25.f}, sizePct{50.f}, dampPct{50.f}, predelayMs{0.f};   // quantité / taille de la salle / adoucissement des aigus / attente avant l'écho (0..200 ms)
};
struct EchoParams {     // écho (répétitions), en parallèle lui aussi : la voix directe n'est jamais retardée
    std::atomic<bool>  on{false};
    std::atomic<float> timeMs{350.f}, feedbackPct{35.f}, mixPct{30.f}, dampPct{40.f};   // délai entre répétitions (20..1000 ms) / nombre de répétitions (0..90 %) / quantité / aigus qui s'éteignent à chaque répétition
};
struct VoiceParams {    // changeur de voix (voir voicechange.hpp) : chemin STREAM seulement
    std::atomic<bool>  on{false};
    std::atomic<float> pitchSt{0.f};        // -12..+12 demi-tons : hauteur de la voix
    std::atomic<float> formantSt{0.f};      // -6..+6 demi-tons : timbre (« taille de la gorge »)
};
constexpr int kFxCount = 3;   // ordre fixe de la chaîne : 0 gate, 1 égaliseur, 2 compresseur
struct FxParams {
    GateParams gate; EqParams eq; CompParams comp; NrParams nr; VoiceParams voice; EchoParams echo; ReverbParams rev;
    std::atomic<bool> monitorFx{false};     // « m'entendre avec écho et réverb » : les ajoute aussi au casque (la voix directe y reste instantanée)
    std::atomic<bool> monitorVoice{false};  // « m'entendre avec ma voix changée » : le casque reçoit la voix transformée À LA PLACE de la voix directe, donc +50 ms dans le casque (seulement tant que le changeur est allumé)
    std::atomic<int> marker{-1};            // repère « Écoute » : nombre d'effets entendus dans le casque, -1 = automatique
    std::atomic<int> periodFrames{144};     // période du casque (pour la règle « effet lent »)
    bool onAt(int i) const { return i == 0 ? gate.on.load() : i == 1 ? eq.on.load() : comp.on.load(); }
};
struct HeadBoostParams {                    // renfort du casque seulement (ni le vocal ni le live) : remplace les « améliorations » de la sortie Windows, que le mode exclusif contourne
    std::atomic<bool>  bassOn{true}, levelOn{true};    // allumés par défaut : retrouver le son d'avant le passage à Soriq
    std::atomic<float> bassDb{6.f}, bassHz{80.f};      // booster de basses : étagère grave, 0 à +12 dB, 40 à 250 Hz ; 6 dB à 80 Hz = les réglages qu'avait la sortie Windows de Mike
    std::atomic<float> levelPct{60.f};                 // égalisation du niveau sonore : 0 = aucune, 100 = très forte (rapproche les sons forts et faibles)
};
struct DuckParams {                         // ducking : voir ducker.hpp
    std::atomic<bool>  on{false}, head{false};        // head : aussi dans le casque
    std::atomic<float> db{12.f}, thresholdDb{-35.f}, releaseMs{600.f};
    std::atomic<float> gain{1.f};                     // gain en cours (écrit par le fil stream, lu par le casque et la page)
};
struct MasterParams {                       // limiteur de sortie, un par bus (casque, stream), mêmes réglages
    HeadBoostParams head;
    DuckParams duck;
    std::atomic<bool>  vodOn{false};          // vrai quand la sortie VOD (3e) est configurée et ouverte : écrit par le moteur
    std::atomic<double> vodPeak{0.0};
    std::atomic<float> micOut{0.f};           // niveau de ta voix après les effets (retombe seul) : pour « pourquoi on ne m'entend pas ? »
    std::atomic<bool>  limiterOn{true};
    std::atomic<double> obsPeak{0.0};         // crête écrite vers la 2e sortie (OBS), pour la jauge de la page
    std::atomic<bool>  obsOn{false};          // vrai quand une 2e sortie stream (OBS) est configurée et ouverte : écrit par le moteur, lu par la page
    std::atomic<float> ceilingDb{-1.f};
    std::atomic<float> outHeadDb{0.f}, outStreamDb{0.f}, outObsDb{0.f};   // volume général de chaque sortie (avant le limiteur), de -60 à +12 dB ; 0 = inchangé
    // charge mesurée par le moteur (écrite par lui, lue par la page) : part du temps passée à calculer dans chaque fil audio, et CPU total du processus (en % d'UN cœur)
    std::atomic<float> loadHeadPct{0.f}, loadStreamPct{0.f}, loadProcessPct{0.f};
    std::atomic<unsigned long> catchups{0};   // combien de fois le moteur a jeté un retard accumulé après un à-coup (voir DriftReader) : 0 = jamais eu besoin
    health::Bus healthHead, healthStream;     // durée de chaque cycle audio, retards de réveil, étape la plus lente (voir audio_health.hpp) : écrit par les fils audio, lu par la page
};

// Ce que chaque chemin doit entendre : une seule définition, utilisée par le moteur et testée.
inline bool streamHearsVoice(const FxParams& p)  { return p.voice.on.load(); }
inline bool headHearsVoice(const FxParams& p)    { return p.voice.on.load() && p.monitorVoice.load(); }      // casque : voix changée seulement si demandé
inline bool headHearsEcho(const FxParams& p)     { return p.echo.on.load() && p.monitorFx.load(); }
inline bool headHearsReverb(const FxParams& p)   { return p.rev.on.load() && p.monitorFx.load(); }

// Tous les effets natifs ont une latence nulle ; un futur effet à anticipation la déclarerait ici.
inline std::array<FxSlot, kFxCount> fxSlots(const FxParams& p) {
    std::array<FxSlot, kFxCount> s{};
    for (int i = 0; i < kFxCount; ++i) { s[i].latencySamples = 0; s[i].bypass = !p.onAt(i); s[i].monitorOnly = false; }
    return s;
}
// Nombre d'effets entendus dans le casque. Même règle que autoMarker(), sans allocation (appelé dans le fil audio).
inline int heardCount(const FxParams& p, int periodFrames) {
    const int m = p.marker.load();
    if (m >= 0) return std::min(m, kFxCount);
    const long thr = slowThresholdSamples(periodFrames);
    const auto slots = fxSlots(p);
    for (int i = 0; i < kFxCount; ++i) if (!slots[i].bypass && slots[i].latencySamples > thr) return i;
    return kFxCount;
}

// ───────────────────────── gate ─────────────────────────
// Ouvre quand le niveau dépasse le seuil, se referme 4 dB plus bas après 60 ms de maintien (pas de « mâchonnage » en fin de mot).
// Les temps d'attaque et de relâchement sont des durées pour parcourir 60 dB (rampe en dB) : « relâchement 150 ms » veut dire 150 ms.
class Gate {
public:
    explicit Gate(float sr = 48000.f) : sr_(sr) {}
    void reset() { gainDb_ = 0.f; env_ = 0.f; open_ = true; hold_ = holdSamples(); }
    void process(float* x, std::size_t n, const GateParams& p) {
        const float thrDb = p.thresholdDb.load();
        const float openLin = dbToLin(thrDb), closeLin = dbToLin(thrDb - 4.f);
        const float stepUp = 60.f / (std::max(0.1f, p.attackMs.load()) * 0.001f * sr_), stepDown = 60.f / (std::max(1.f, p.releaseMs.load()) * 0.001f * sr_);
        const float rangeDb = std::min(0.f, std::max(-90.f, p.rangeDb.load()));
        const float envRel = msToCoef(10.f, sr_);
        for (std::size_t i = 0; i < n; ++i) {
            const float a = std::fabs(x[i]);
            env_ = a > env_ ? a : flushTiny(env_ - env_ * envRel);
            if (env_ > openLin) { open_ = true; hold_ = holdSamples(); }
            else if (open_) { if (env_ > closeLin) hold_ = holdSamples(); else if (--hold_ <= 0) open_ = false; }
            const float target = open_ ? 0.f : rangeDb;
            if (gainDb_ < target) gainDb_ = std::min(target, gainDb_ + stepUp); else if (gainDb_ > target) gainDb_ = std::max(target, gainDb_ - stepDown);
            x[i] *= gainDb_ >= 0.f ? 1.f : gainDb_ <= -90.f ? 0.f : dbToLinFast(gainDb_);
        }
    }
    bool isOpen() const { return open_; }
private:
    int holdSamples() const { return static_cast<int>(0.060f * sr_); }
    float sr_, gainDb_ = 0.f, env_ = 0.f; bool open_ = true; int hold_ = 0;
};

// ───────────────────────── égaliseur 3 bandes (filtres « cookbook » de R. Bristow-Johnson) ─────────────────────────
struct Biquad {
    double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;
    float process(float x) {
        const double y = b0 * x + z1; z1 = b1 * x - a1 * y + z2; z2 = b2 * x - a2 * y;
        if (std::fabs(z1) < 1e-25) z1 = 0;   // pas de dénormalisés
        if (std::fabs(z2) < 1e-25) z2 = 0;
        return static_cast<float>(y);
    }
    void clear() { z1 = z2 = 0; }
    void set(double B0, double B1, double B2, double A0, double A1, double A2) { b0 = B0 / A0; b1 = B1 / A0; b2 = B2 / A0; a1 = A1 / A0; a2 = A2 / A0; }
    static Biquad peaking(double sr, double f, double db, double q) {
        Biquad b; const double A = std::pow(10.0, db / 40.0), w = 2 * kPi * f / sr, c = std::cos(w), al = std::sin(w) / (2 * q);
        b.set(1 + al * A, -2 * c, 1 - al * A, 1 + al / A, -2 * c, 1 - al / A); return b;
    }
    static Biquad lowShelf(double sr, double f, double db) {   // pente S = 1
        Biquad b; const double A = std::pow(10.0, db / 40.0), w = 2 * kPi * f / sr, c = std::cos(w), al = std::sin(w) / std::sqrt(2.0), t = 2 * std::sqrt(A) * al;
        b.set(A * ((A + 1) - (A - 1) * c + t), 2 * A * ((A - 1) - (A + 1) * c), A * ((A + 1) - (A - 1) * c - t),
              (A + 1) + (A - 1) * c + t, -2 * ((A - 1) + (A + 1) * c), (A + 1) + (A - 1) * c - t); return b;
    }
    static Biquad highShelf(double sr, double f, double db) {
        Biquad b; const double A = std::pow(10.0, db / 40.0), w = 2 * kPi * f / sr, c = std::cos(w), al = std::sin(w) / std::sqrt(2.0), t = 2 * std::sqrt(A) * al;
        b.set(A * ((A + 1) + (A - 1) * c + t), -2 * A * ((A - 1) + (A + 1) * c), A * ((A + 1) + (A - 1) * c - t),
              (A + 1) - (A - 1) * c + t, 2 * ((A - 1) - (A + 1) * c), (A + 1) - (A - 1) * c - t); return b;
    }
};

class Eq3 {
public:
    explicit Eq3(float sr = 48000.f) : sr_(sr) {}
    void reset() { low_.clear(); mid_.clear(); high_.clear(); }
    void process(float* x, std::size_t n, const EqParams& p) {
        const float l = p.lowDb.load(), m = p.midDb.load(), f = p.midHz.load(), h = p.highDb.load();
        if (l != cl_ || m != cm_ || f != cf_ || h != ch_) {          // on ne recalcule que si un réglage a bougé
            auto keep = [](Biquad& dst, Biquad src) { src.z1 = dst.z1; src.z2 = dst.z2; dst = src; };
            keep(low_, Biquad::lowShelf(sr_, 120.0, l)); keep(mid_, Biquad::peaking(sr_, f, m, 1.0)); keep(high_, Biquad::highShelf(sr_, 8000.0, h));
            cl_ = l; cm_ = m; cf_ = f; ch_ = h;
        }
        for (std::size_t i = 0; i < n; ++i) x[i] = high_.process(mid_.process(low_.process(x[i])));
    }
private:
    float sr_, cl_ = 1e9f, cm_ = 1e9f, cf_ = 1e9f, ch_ = 1e9f; Biquad low_, mid_, high_;
};

// ───────────────────────── compresseur ─────────────────────────
// Direct (sans anticipation), détecteur de crête lissé en dB, coude doux de 6 dB.
class Compressor {
public:
    explicit Compressor(float sr = 48000.f) : sr_(sr) {}
    void reset() { gr_ = 0.f; }
    static float gainReductionDb(float levelDb, float thr, float ratio, float knee = 6.f) {   // ≤ 0
        const float over = levelDb - thr;
        float outDb;
        if (2.f * over < -knee) outDb = levelDb;
        else if (2.f * std::fabs(over) <= knee) outDb = levelDb + (1.f / ratio - 1.f) * (over + knee / 2.f) * (over + knee / 2.f) / (2.f * knee);
        else outDb = thr + over / ratio;
        return outDb - levelDb;
    }
    void process(float* x, std::size_t n, const CompParams& p) {
        const float thr = p.thresholdDb.load(), ratio = std::max(1.f, p.ratio.load()), mk = p.makeupDb.load();
        const float aA = msToCoef(p.attackMs.load(), sr_), aR = msToCoef(p.releaseMs.load(), sr_);
        for (std::size_t i = 0; i < n; ++i) {
            const float target = gainReductionDb(linToDb(std::fabs(x[i])), thr, ratio);
            gr_ = flushTiny(gr_ + (target - gr_) * (target < gr_ ? aA : aR));
            x[i] *= dbToLinFast(gr_ + mk);
        }
    }
    float grDb() const { return gr_; }
private:
    float sr_, gr_ = 0.f;
};

// ───────────────────────── réverbération (Freeverb : 8 filtres en peigne + 4 passe-tout, domaine public) ─────────────────────────
// Hors de la chaîne ordonnée (ni gate, ni repère « Écoute ») : sortie = voix directe + écho de salle. Aucun retard sur la voix directe.
// Les tampons sont alloués une fois à l'init (pas d'allocation dans le fil audio).
class Reverb {
public:
    void init(float sr) {
        sr_ = sr; const float k = sr / 44100.f;
        static const int cT[8] = {1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617}, aT[4] = {556, 441, 341, 225};
        for (int i = 0; i < 8; ++i) { comb_[i].buf.assign(static_cast<std::size_t>(cT[i] * k) + 1, 0.f); comb_[i].pos = 0; comb_[i].store = 0.f; }
        for (int i = 0; i < 4; ++i) { ap_[i].buf.assign(static_cast<std::size_t>(aT[i] * k) + 1, 0.f); ap_[i].pos = 0; }
        step_ = 1.f / (0.005f * sr); wet_ = 0.f; ready_ = true;
        pre_.assign(static_cast<std::size_t>(0.2f * sr) + 4, 0.f); prePos_ = 0; preCur_ = 0.f;
    }
    void reset() { std::fill(pre_.begin(), pre_.end(), 0.f); preCur_ = 0.f; for (auto& c : comb_) { std::fill(c.buf.begin(), c.buf.end(), 0.f); c.store = 0.f; } for (auto& a : ap_) std::fill(a.buf.begin(), a.buf.end(), 0.f); wet_ = 0.f; }
    bool active() const { return wet_ > 0.f; }
    // wanted : l'effet doit être entendu ; quand il est coupé, l'écho est fondu en 5 ms puis le calcul s'arrête.
    void process(float* x, std::size_t n, const ReverbParams& p, bool wanted) {
        if (!ready_) return;
        if (!wanted && wet_ <= 0.f) return;
        const float preTgt = std::min(std::max(0.f, p.predelayMs.load()), 200.f) * 0.001f * sr_;    // attente avant l'écho, en échantillons
        if (wanted && wet_ <= 0.f) { reset(); preCur_ = preTgt; }                                    // départ propre : pas de vieille queue, pré-délai déjà à la bonne valeur
        const float size = std::min(1.f, std::max(0.f, p.sizePct.load() * 0.01f)), damp = std::min(1.f, std::max(0.f, p.dampPct.load() * 0.01f));
        const float mix = std::min(1.f, std::max(0.f, p.mixPct.load() * 0.01f));
        const float fb = 0.70f + 0.28f * size, d1 = damp * 0.4f, d2 = 1.f - d1;
        const float tgt = wanted ? mix * kWetScale : 0.f;
        const std::size_t L = pre_.size();
        for (std::size_t i = 0; i < n; ++i) {
            if (wet_ < tgt) wet_ = std::min(tgt, wet_ + step_ * kWetScale); else if (wet_ > tgt) wet_ = std::max(tgt, wet_ - step_ * kWetScale);
            // pré-délai : on glisse (au plus 10 % de vitesse, ~1 s pour 100 ms) vers la nouvelle valeur pour ne pas « claquer » quand on bouge le curseur
            preCur_ += std::min(0.1f, std::max(-0.1f, preTgt - preCur_));
            pre_[prePos_] = x[i];
            float rp = static_cast<float>(prePos_) - preCur_; if (rp < 0.f) rp += static_cast<float>(L);
            const std::size_t i0 = static_cast<std::size_t>(rp) % L, i1 = (i0 + 1) % L; const float fr = rp - std::floor(rp);
            const float delayed = pre_[i0] + (pre_[i1] - pre_[i0]) * fr;
            if (++prePos_ >= L) prePos_ = 0;
            const float in = delayed * 0.015f; float acc = 0.f;
            for (auto& c : comb_) {
                const float o = c.buf[c.pos];
                c.store = flushTiny(o * d2 + c.store * d1);
                c.buf[c.pos] = flushTiny(in + c.store * fb);
                if (++c.pos >= c.buf.size()) c.pos = 0;
                acc += o;
            }
            for (auto& a : ap_) {
                const float b = a.buf[a.pos], o = -acc + b;
                a.buf[a.pos] = flushTiny(acc + b * 0.5f);
                if (++a.pos >= a.buf.size()) a.pos = 0;
                acc = o;
            }
            x[i] += acc * wet_;
        }
    }
private:
    static constexpr float kWetScale = 3.f;
    struct Comb { std::vector<float> buf; std::size_t pos = 0; float store = 0.f; };
    struct Allpass { std::vector<float> buf; std::size_t pos = 0; };
    float sr_ = 48000.f, step_ = 0.004f, wet_ = 0.f, preCur_ = 0.f; bool ready_ = false; std::size_t prePos_ = 0; std::vector<float> pre_; Comb comb_[8]; Allpass ap_[4];
};

// ───────────────────────── écho (répétitions) ─────────────────────────
// En parallèle comme la réverb : sortie = voix directe + répétitions. Le délai glisse doucement quand on le change (comme un vieil écho à bande :
// la hauteur des répétitions bouge un instant, pas de « clic »). Tampon alloué à l'init (1 s + marge).
class Echo {
public:
    void init(float sr) {
        sr_ = sr; buf_.assign(static_cast<std::size_t>(1.1f * sr) + 4, 0.f); pos_ = 0; cur_ = 0.f; lp_ = 0.f; wet_ = 0.f;
        step_ = 1.f / (0.005f * sr); ready_ = true;
    }
    void reset() { std::fill(buf_.begin(), buf_.end(), 0.f); lp_ = 0.f; wet_ = 0.f; cur_ = 0.f; }
    bool active() const { return wet_ > 0.f; }
    void process(float* x, std::size_t n, const EchoParams& p, bool wanted) {
        if (!ready_) return;
        if (!wanted && wet_ <= 0.f) return;
        if (wanted && wet_ <= 0.f) { reset(); cur_ = target(p); }                 // départ propre : pas de vieilles répétitions, délai déjà à la bonne valeur
        const float tgtDelay = target(p);
        const float fb = std::min(0.9f, std::max(0.f, p.feedbackPct.load() * 0.01f)), mix = std::min(1.f, std::max(0.f, p.mixPct.load() * 0.01f));
        const float damp = std::min(1.f, std::max(0.f, p.dampPct.load() * 0.01f));
        const float fc = 12000.f * (1.f - damp) + 1500.f * damp, a = 1.f - std::exp(-2.f * static_cast<float>(kPi) * fc / sr_);   // filtre passe-bas dans la boucle
        const float tgt = wanted ? mix : 0.f; const std::size_t L = buf_.size();
        for (std::size_t i = 0; i < n; ++i) {
            if (wet_ < tgt) wet_ = std::min(tgt, wet_ + step_); else if (wet_ > tgt) wet_ = std::max(tgt, wet_ - step_);
            cur_ += std::min(0.25f, std::max(-0.25f, tgtDelay - cur_));          // glisse d'au plus 25 % de vitesse (~0,6 s pour changer de 150 ms)
            float rp = static_cast<float>(pos_) - cur_; if (rp < 0.f) rp += static_cast<float>(L);
            const std::size_t i0 = static_cast<std::size_t>(rp) % L, i1 = (i0 + 1) % L; const float fr = rp - std::floor(rp);
            const float d = buf_[i0] + (buf_[i1] - buf_[i0]) * fr;
            lp_ = flushTiny(lp_ + (d - lp_) * a);
            buf_[pos_] = flushTiny(x[i] + lp_ * fb);
            if (++pos_ >= L) pos_ = 0;
            x[i] += d * wet_;
        }
    }
private:
    float target(const EchoParams& p) const { return std::min(1000.f, std::max(20.f, p.timeMs.load())) * 0.001f * sr_; }
    float sr_ = 48000.f, step_ = 0.004f, cur_ = 0.f, lp_ = 0.f, wet_ = 0.f; bool ready_ = false; std::size_t pos_ = 0; std::vector<float> buf_;
};

// ───────────────────────── limiteur de sortie ─────────────────────────
// Attaque instantanée, sans anticipation : latence nulle et la sortie ne dépasse JAMAIS le plafond.
// Contrepartie : sur un pic très brutal il peut ajouter un peu de distorsion (c'est une sécurité, pas un effet de studio).
class Limiter {
public:
    explicit Limiter(float sr = 48000.f) : rel_(msToCoef(80.f, sr)) {}
    void reset() { gr_ = 1.f; }
    void process(float* x, std::size_t n, const MasterParams& p) {
        if (!p.limiterOn.load()) { gr_ = 1.f; return; }
        const float ceil = dbToLin(std::min(0.f, p.ceilingDb.load()));
        for (std::size_t i = 0; i < n; ++i) {
            const float a = std::fabs(x[i]);
            const float need = a > ceil ? ceil / a : 1.f;
            float g = gr_ + (1.f - gr_) * rel_;
            if (need < g) g = need;
            gr_ = g;
            x[i] *= g;
        }
    }
    float grDb() const { return linToDb(gr_); }
private:
    float rel_, gr_ = 1.f;
};

// ───────────────────────── chaîne d'une source ─────────────────────────
// Une instance par chemin (casque, stream) : les deux chemins ont chacun leur état interne, mais les mêmes réglages.
class FxChain {
public:
    void init(float sr) {
        sr_ = sr; gate_ = Gate(sr); eq_ = Eq3(sr); comp_ = Compressor(sr); echo_.init(sr); rev_.init(sr);
        step_ = 1.f / (0.005f * sr); scratch_.reserve(4096);
    }
    // `heard` : nombre d'effets appliqués (les premiers de la chaîne). Le stream passe kFxCount, le casque passe heardCount().
    void process(float* x, std::size_t n, const FxParams& p, int heard) {
        stage(0, p.gate.on.load() && heard > 0, gate_, p.gate, x, n);
        stage(1, p.eq.on.load() && heard > 1, eq_, p.eq, x, n);
        stage(2, p.comp.on.load() && heard > 2, comp_, p.comp, x, n);
    }
    // écho puis réverbération (en parallèle, sans retard sur la voix directe) : à appeler APRÈS process() ; `echoOn` / `reverbOn` = ce que CE chemin doit entendre
    void ambience(float* x, std::size_t n, const FxParams& p, bool echoOn, bool reverbOn) { echo_.process(x, n, p.echo, echoOn); rev_.process(x, n, p.rev, reverbOn); }
    const Reverb& reverbState() const { return rev_; }
    const Echo& echoState() const { return echo_; }
    const Gate& gate() const { return gate_; }
    const Compressor& comp() const { return comp_; }
private:
    template <class Fx, class Par>
    void stage(int idx, bool wanted, Fx& fx, const Par& par, float* x, std::size_t n) {
        float& m = mix_[idx];
        if (!wanted && m <= 0.f) return;
        if (wanted && m <= 0.f) fx.reset();
        scratch_.assign(x, x + n);
        fx.process(scratch_.data(), n, par);
        const float tgt = wanted ? 1.f : 0.f;
        for (std::size_t i = 0; i < n; ++i) {
            if (m < tgt) m = std::min(tgt, m + step_); else if (m > tgt) m = std::max(tgt, m - step_);
            x[i] += m * (scratch_[i] - x[i]);
        }
    }
    float sr_ = 48000.f, step_ = 0.004f, mix_[kFxCount] = {0.f, 0.f, 0.f};
    Gate gate_; Eq3 eq_; Compressor comp_; Echo echo_; Reverb rev_; std::vector<float> scratch_;
};

}  // namespace soriq
