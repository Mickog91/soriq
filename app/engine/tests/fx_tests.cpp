// Tests des effets natifs (gate, égaliseur, compresseur, limiteur, chaîne, repère « Écoute »).
// g++ -std=c++17 -O2 -Wall -Wextra -o fx_tests tests/fx_tests.cpp && ./fx_tests
// On mesure de vrais signaux (sinus, bruit, rafales) et on compare aux valeurs attendues par le calcul.
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>
#include "../core/fx.hpp"
using namespace soriq;

static int failures = 0;
#define CHECK(c) do{ if(!(c)){ std::printf("ÉCHEC ligne %d : %s\n",__LINE__,#c); ++failures; } }while(0)
#define NEAR(a,b,tol) do{ const double _a=(a), _b=(b); if(!(std::fabs(_a-_b) <= (tol))){ std::printf("ÉCHEC ligne %d : %s = %.4f, attendu %.4f ± %.4f\n",__LINE__,#a,_a,_b,(double)(tol)); ++failures; } }while(0)

static const float SR = 48000.f;

static std::vector<float> sine(double hz, double amp, std::size_t n, double phase = 0) {
    std::vector<float> v(n); for (std::size_t i = 0; i < n; ++i) v[i] = (float)(amp * std::sin(2 * kPi * hz * i / SR + phase)); return v;
}
// Traite par blocs de 144 images, comme le fil casque du moteur (tampon exclusif de 3 ms).
template <class F> static void blocks(std::vector<float>& v, F&& f, std::size_t bs = 144) {
    for (std::size_t i = 0; i < v.size(); i += bs) f(v.data() + i, std::min(bs, v.size() - i));
}
static double peakOf(const std::vector<float>& v, std::size_t from, std::size_t to) { double p = 0; for (std::size_t i = from; i < to && i < v.size(); ++i) p = std::max(p, (double)std::fabs(v[i])); return p; }
static double rmsOf(const std::vector<float>& v, std::size_t from, std::size_t to) { double s = 0; for (std::size_t i = from; i < to; ++i) s += (double)v[i] * v[i]; return std::sqrt(s / (to - from)); }
static double db(double lin) { return 20 * std::log10(std::max(lin, 1e-12)); }

// ───────── latence nulle : sous leur seuil, les effets rendent le signal échantillon par échantillon identique ─────────
static void testZeroLatency() {
    std::mt19937 rng(1); std::uniform_real_distribution<float> d(-0.05f, 0.05f);   // ≈ -26 dBFS crête
    std::vector<float> in(48000); for (auto& s : in) s = d(rng);
    { GateParams p; p.thresholdDb = -60.f; Gate g(SR); auto v = in; blocks(v, [&](float* x, std::size_t n) { g.process(x, n, p); }); CHECK(v == in); }   // gate ouvert
    { CompParams p; p.thresholdDb = -10.f; p.makeupDb = 0.f; Compressor c(SR); auto v = in; blocks(v, [&](float* x, std::size_t n) { c.process(x, n, p); }); CHECK(v == in); }   // sous le seuil
    { MasterParams p; Limiter l(SR); auto v = in; blocks(v, [&](float* x, std::size_t n) { l.process(x, n, p); }); CHECK(v == in); }
    { EqParams p; p.lowDb = p.midDb = p.highDb = 0.f; Eq3 e(SR); auto v = in; blocks(v, [&](float* x, std::size_t n) { e.process(x, n, p); }); double m = 0; for (std::size_t i = 0; i < v.size(); ++i) m = std::max(m, (double)std::fabs(v[i] - in[i])); CHECK(m < 1e-6); }
    // une impulsion ressort au même échantillon (pas de retard) à travers la chaîne complète réglée en « neutre »
    FxParams fp; fp.gate.on = fp.comp.on = true; fp.gate.thresholdDb = -90.f; fp.comp.thresholdDb = 0.f; fp.comp.makeupDb = 0.f;
    FxChain ch; ch.init(SR);
    std::vector<float> imp(48000, 0.f); imp[10000] = 0.5f;
    auto o = imp; blocks(o, [&](float* x, std::size_t n) { ch.process(x, n, fp, kFxCount); });
    std::size_t at = 0; double best = 0; for (std::size_t i = 0; i < o.size(); ++i) if (std::fabs(o[i]) > best) { best = std::fabs(o[i]); at = i; }
    CHECK(at == 10000);
}

// ───────── gate ─────────
static void testGate() {
    GateParams p; p.thresholdDb = -40.f; p.attackMs = 2.f; p.releaseMs = 100.f; p.rangeDb = -60.f;
    Gate g(SR);
    // voix forte (-20 dBFS) : passe sans changement de niveau
    auto loud = sine(300, 0.1, 24000); blocks(loud, [&](float* x, std::size_t n) { g.process(x, n, p); });
    NEAR(db(rmsOf(loud, 12000, 24000)), db(0.1 / std::sqrt(2.0)), 0.1);
    CHECK(g.isOpen());
    // bruit de fond à -70 dBFS : fermé après maintien, atténué d'environ 60 dB
    std::mt19937 rng(2); std::uniform_real_distribution<float> d(-0.0003f, 0.0003f);
    std::vector<float> noise(48000); for (auto& s : noise) s = d(rng);
    const double before = rmsOf(noise, 36000, 48000);
    blocks(noise, [&](float* x, std::size_t n) { g.process(x, n, p); });
    CHECK(!g.isOpen());
    NEAR(db(rmsOf(noise, 36000, 48000)) - db(before), -60.0, 3.0);
    // la parole revient : rouvert en quelques ms
    auto burst = sine(300, 0.1, 4800); blocks(burst, [&](float* x, std::size_t n) { g.process(x, n, p); });
    CHECK(g.isOpen());
    NEAR(db(peakOf(burst, 960, 4800)), db(0.1), 0.5);      // après 20 ms le niveau est revenu
    // pas de « mâchonnage » : une pause de 40 ms au milieu d'une phrase ne ferme pas le gate (maintien 60 ms)
    Gate g2(SR); auto phrase = sine(300, 0.1, 9600); for (std::size_t i = 4000; i < 4000 + 1920; ++i) phrase[i] = 0.f;
    bool closedDuring = false; for (std::size_t i = 0; i < phrase.size(); i += 144) { g2.process(phrase.data() + i, std::min<std::size_t>(144, phrase.size() - i), p); if (i > 4000 && i < 5900 && !g2.isOpen()) closedDuring = true; }
    CHECK(!closedDuring);
}

// ───────── égaliseur ─────────
static double eqGainDb(const EqParams& p, double hz) {
    Eq3 e(SR); auto v = sine(hz, 0.1, 48000); blocks(v, [&](float* x, std::size_t n) { e.process(x, n, p); });
    return db(rmsOf(v, 24000, 48000)) - db(0.1 / std::sqrt(2.0));
}
static void testEq() {
    EqParams p; p.lowDb = -6.f; p.midDb = 6.f; p.midHz = 2500.f; p.highDb = 6.f;
    NEAR(eqGainDb(p, 30), -6.0, 0.7);          // grave bien en dessous de 120 Hz : plateau du shelf
    NEAR(eqGainDb(p, 1000), 0.0, 2.5);         // zone intermédiaire : les trois filtres se recouvrent un peu (cloche +6 dB à 2,5 kHz, Q = 1)
    NEAR(eqGainDb(p, 2500), 6.0, 1.0);         // sommet de la cloche (recouvre un peu le shelf aigu)
    NEAR(eqGainDb(p, 16000), 6.0, 1.0);        // aigu au-dessus de 8 kHz : plateau du shelf
    EqParams q; q.lowDb = 0.f; q.midDb = 0.f; q.highDb = -9.f;
    NEAR(eqGainDb(q, 100), 0.0, 0.2); NEAR(eqGainDb(q, 20000), -9.0, 1.0);
    // changer un réglage en cours de route ne fait ni NaN ni explosion
    Eq3 e(SR); EqParams r; auto v = sine(1000, 0.2, 48000);
    for (std::size_t i = 0; i < v.size(); i += 144) { r.midDb = (float)(12.0 * std::sin(i / 4800.0)); r.midHz = 500.f + (float)((i / 144) % 100) * 40.f; e.process(v.data() + i, std::min<std::size_t>(144, v.size() - i), r); }
    bool finite = true; for (float s : v) if (!std::isfinite(s) || std::fabs(s) > 2.f) finite = false; CHECK(finite);
}

// ───────── compresseur ─────────
static void testComp() {
    // la loi statique (valeurs calculées à la main)
    NEAR(Compressor::gainReductionDb(-10, -30, 4), -15.0, 1e-4);        // 20 dB au-dessus du seuil, 4:1 → sort à -25 dB
    NEAR(Compressor::gainReductionDb(-40, -30, 4), 0.0, 1e-4);          // sous le coude : rien
    NEAR(Compressor::gainReductionDb(-30, -30, 4), -0.5625, 1e-4);      // au seuil, milieu du coude de 6 dB
    NEAR(Compressor::gainReductionDb(-5, -30, 1), 0.0, 1e-4);           // ratio 1:1 : jamais de réduction
    // sur un vrai signal : sinus à -10 dBFS crête, seuil -30, 4:1, attaque 5 ms
    CompParams p; p.thresholdDb = -30.f; p.ratio = 4.f; p.attackMs = 5.f; p.releaseMs = 100.f; p.makeupDb = 0.f;
    Compressor c(SR); auto v = sine(200, 0.3162, 48000); blocks(v, [&](float* x, std::size_t n) { c.process(x, n, p); });
    NEAR(db(peakOf(v, 24000, 48000)), -25.0, 2.5);                      // ≈ -25 dBFS (réduction ≈ 15 dB), un peu de souplesse : le détecteur est lissé
    // le gain de compensation s'ajoute
    CompParams q; q.thresholdDb = -30.f; q.ratio = 4.f; q.attackMs = 5.f; q.releaseMs = 100.f; q.makeupDb = 6.f; Compressor c2(SR); auto w = sine(200, 0.3162, 48000); blocks(w, [&](float* x, std::size_t n) { c2.process(x, n, q); });
    NEAR(db(peakOf(w, 24000, 48000)) - db(peakOf(v, 24000, 48000)), 6.0, 0.2);
    // relâchement : après la fin du son fort, le gain revient vers 0 dB réduction
    auto quiet = sine(200, 0.01, 24000); blocks(quiet, [&](float* x, std::size_t n) { c.process(x, n, p); });
    NEAR(c.grDb(), 0.0, 0.5);
}

// ───────── limiteur ─────────
static void testLimiter() {
    MasterParams p; p.ceilingDb = -1.f; const float ceil = dbToLin(-1.f);
    Limiter l(SR); std::mt19937 rng(3); std::uniform_real_distribution<float> d(-4.f, 4.f);
    std::vector<float> v(480000); for (auto& s : v) s = d(rng);                    // 10 s de signal très au-dessus de 0 dBFS
    blocks(v, [&](float* x, std::size_t n) { l.process(x, n, p); });
    double mx = 0; for (float s : v) mx = std::max(mx, (double)std::fabs(s));
    CHECK(mx <= ceil + 1e-6);                                                      // JAMAIS au-dessus du plafond
    // un seul pic isolé : plafonné, puis le niveau normal revient (relâchement 80 ms)
    Limiter l2(SR); auto s = sine(440, 0.3, 48000); s[5000] = 3.f; blocks(s, [&](float* x, std::size_t n) { l2.process(x, n, p); });
    CHECK(std::fabs(s[5000]) <= ceil + 1e-6);
    NEAR(db(peakOf(s, 40000, 48000)), db(0.3), 0.1);
    // limiteur coupé : le signal passe tel quel
    MasterParams off; off.limiterOn = false; Limiter l3(SR); std::vector<float> big(1000, 2.f); l3.process(big.data(), big.size(), off); CHECK(big[0] == 2.f);
    // plafond réglable
    MasterParams p6; p6.ceilingDb = -6.f; Limiter l4(SR); std::vector<float> w(1000, 1.f); l4.process(w.data(), w.size(), p6); CHECK(std::fabs(w[0]) <= dbToLin(-6.f) + 1e-6);
}

// ───────── chaîne : fondu à l'activation, repère « Écoute » ─────────
static void testChain() {
    // activer le compresseur au pic du sinus : pas de saut (un interrupteur brutal en ferait un de ≈ 0,2)
    FxParams p; p.comp.thresholdDb = 0.f; p.comp.makeupDb = 3.f; FxChain ch; ch.init(SR);
    auto v = sine(1000, 0.5, 9504, kPi / 2);          // cosinus : au moment de la bascule le signal est AU SOMMET, là où un saut se verrait
    for (std::size_t i = 0; i < v.size(); i += 144) { if (i == 144 * 20) p.comp.on = true; ch.process(v.data() + i, 144, p, kFxCount); }
    double maxStep = 0; for (std::size_t i = 144 * 20 - 5; i < v.size(); ++i) maxStep = std::max(maxStep, (double)std::fabs(v[i] - v[i - 1]));
    CHECK(maxStep < 0.12);
    NEAR(db(peakOf(v, 8000, 9600)), db(0.5) + 3.0, 0.3);                           // le fondu est fini : +3 dB de compensation
    // couper l'effet : retour au signal d'origine, sans saut non plus
    auto w = sine(1000, 0.5, 9504, kPi / 2);
    for (std::size_t i = 0; i < w.size(); i += 144) { if (i == 144 * 20) p.comp.on = false; ch.process(w.data() + i, 144, p, kFxCount); }
    maxStep = 0; for (std::size_t i = 144 * 20 - 5; i < w.size(); ++i) maxStep = std::max(maxStep, (double)std::fabs(w[i] - w[i - 1]));
    CHECK(maxStep < 0.12);
    NEAR(db(peakOf(w, 8000, 9600)), db(0.5), 0.05);

    // repère « Écoute » : le casque n'entend que les premiers effets
    FxParams q; q.eq.on = true; q.eq.highDb = 12.f; q.comp.on = true; q.comp.thresholdDb = -60.f; q.comp.ratio = 20.f; q.comp.makeupDb = 0.f;
    FxChain chHead, chStream; chHead.init(SR); chStream.init(SR);
    auto a = sine(12000, 0.1, 9504), b = a, none = a;
    q.marker = 0; CHECK(heardCount(q, 144) == 0);
    FxChain c0; c0.init(SR);
    for (std::size_t i = 0; i < a.size(); i += 144) c0.process(a.data() + i, 144, q, heardCount(q, 144));
    CHECK(a == none);                                                              // marqueur à 0 : rien d'entendu
    q.marker = 2; CHECK(heardCount(q, 144) == 2);
    for (std::size_t i = 0; i < b.size(); i += 144) chHead.process(b.data() + i, 144, q, heardCount(q, 144));
    auto s = none; for (std::size_t i = 0; i < s.size(); i += 144) chStream.process(s.data() + i, 144, q, kFxCount);
    CHECK(peakOf(b, 8000, 9600) > peakOf(none, 8000, 9600) * 2.5);                 // l'égaliseur (+12 dB aigu) est entendu
    CHECK(peakOf(s, 8000, 9600) < peakOf(b, 8000, 9600) * 0.5);                    // le stream a en plus le compresseur 20:1, pas le casque
    q.marker = 9; CHECK(heardCount(q, 144) == kFxCount);                           // borné
    q.marker = -1; CHECK(heardCount(q, 144) == kFxCount);                          // automatique : tous les effets sont rapides, tous entendus

    // heardCount() doit rendre la même chose que autoMarker() du noyau, quelle que soit la combinaison actif / coupé
    for (int mask = 0; mask < 8; ++mask) {
        FxParams z; z.gate.on = mask & 1; z.eq.on = mask & 2; z.comp.on = mask & 4;
        const auto slots = fxSlots(z);
        const MarkerResult ref = autoMarker({slots.begin(), slots.end()}, 144);
        CHECK((int)ref.index == heardCount(z, 144));
    }
}

// ───────── robustesse et coût ─────────
static void testRobustness() {
    FxParams p; p.gate.on = p.eq.on = p.comp.on = true; p.gate.rangeDb = -90.f; FxChain ch; ch.init(SR);
    MasterParams m; Limiter lim(SR);
    std::vector<float> weird = {0.f, 1e-30f, -1e-30f, 1.f, -1.f, 100.f, -100.f, 1e-38f, 0.f};
    for (int rep = 0; rep < 2000; ++rep) { auto v = weird; ch.process(v.data(), v.size(), p, kFxCount); lim.process(v.data(), v.size(), m); for (float s : v) CHECK(std::isfinite(s)); if (failures > 5) return; }
    // longue plage de silence après un signal : aucune valeur dénormalisée ne reste dans les états
    auto v = sine(440, 0.5, 4800); ch.process(v.data(), v.size(), p, kFxCount);
    std::vector<float> sil(480000, 0.f); for (std::size_t i = 0; i < sil.size(); i += 144) ch.process(sil.data() + i, std::min<std::size_t>(144, sil.size() - i), p, kFxCount);
    CHECK(std::fabs(ch.comp().grDb()) < 1e-6f);
    // coût processeur : 10 s d'audio, 1 source, trois effets + limiteur, blocs de 144 (informatif, sous Linux)
    FxChain c; c.init(SR); Limiter l(SR); std::mt19937 rng(4); std::uniform_real_distribution<float> d(-0.3f, 0.3f);
    std::vector<float> big(480000); for (auto& s : big) s = d(rng);
    const auto t0 = std::chrono::steady_clock::now();
    blocks(big, [&](float* x, std::size_t n) { c.process(x, n, p, kFxCount); l.process(x, n, m); });
    const double sec = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    std::printf("coût : 10 s d'audio traités en %.0f ms (%.1f %% d'un cœur, mesuré sous Linux)\n", sec * 1000, sec / 10.0 * 100);
    CHECK(sec < 2.0);       // très large marge : si on dépasse, un effet est devenu lourd
}

int main() {
    testZeroLatency(); testGate(); testEq(); testComp(); testLimiter(); testChain(); testRobustness();
    if (failures) { std::printf("%d échec(s)\n", failures); return 1; }
    std::printf("Tous les tests d'effets passent.\n");
    return 0;
}
