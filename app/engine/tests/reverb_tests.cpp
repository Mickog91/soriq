// Tests de la réverbération (core/fx.hpp, classe Reverb).
// g++ -std=c++17 -O2 -Wall -Wextra -o /tmp/reverb_tests tests/reverb_tests.cpp && /tmp/reverb_tests
// Promesse produit : la voix directe n'est JAMAIS retardée (latence 0) ; la réverb ajoute seulement l'écho, sans clic à l'allumage / extinction.
#include <chrono>
#include <cstdio>
#include <random>
#include <vector>
#include "../core/fx.hpp"
using namespace soriq;

static int failures = 0;
#define CHECK(c) do{ if(!(c)){ std::printf("ÉCHEC ligne %d : %s\n",__LINE__,#c); ++failures; } }while(0)
static const float SR = 48000.f;
static double rmsOf(const std::vector<float>& v, std::size_t a, std::size_t b) { double s = 0; for (std::size_t i = a; i < b; ++i) s += (double)v[i] * v[i]; return std::sqrt(s / (b - a)); }
#define NEAR_(a,b,tol) do{ const double _a=(a), _b=(b); if(!(std::fabs(_a-_b) <= (tol))){ std::printf("ÉCHEC ligne %d : %s = %.4f, attendu %.4f\n",__LINE__,#a,_a,_b); ++failures; } }while(0)
static double db(double x) { return 20 * std::log10(std::max(x, 1e-12)); }
template <class F> static void blocks(std::vector<float>& v, F&& f, std::size_t bs = 144) { for (std::size_t i = 0; i < v.size(); i += bs) f(v.data() + i, std::min(bs, v.size() - i)); }
static std::vector<float> noise(std::size_t n, float amp, unsigned seed = 3) { std::mt19937 r(seed); std::uniform_real_distribution<float> d(-amp, amp); std::vector<float> v(n); for (auto& s : v) s = d(r); return v; }
static std::vector<float> run(std::vector<float> v, const ReverbParams& p, bool wanted, std::size_t bs = 144) { Reverb r; r.init(SR); blocks(v, [&](float* x, std::size_t n) { r.process(x, n, p, wanted); }, bs); return v; }

static void testZeroLatency() {
    ReverbParams p; p.mixPct = 100.f;
    std::vector<float> imp(48000, 0.f); imp[10000] = 0.5f;
    auto o = run(imp, p, true);
    for (std::size_t i = 0; i < 10000; ++i) CHECK(o[i] == 0.f);                         // pas d'écho AVANT le son
    CHECK(o[10000] == 0.5f);                                                            // la voix directe sort au même échantillon, intacte
    for (std::size_t i = 10001; i < 10000 + 1100; ++i) CHECK(o[i] == 0.f);              // premier écho > 1100 échantillons (≈ 23 ms) plus tard
    double e = 0; for (std::size_t i = 11200; i < 20000; ++i) e += std::fabs(o[i]); CHECK(e > 0.05);   // et l'écho existe bien
    // coupée ou mix 0 : identique au bit près
    auto in = noise(48000, 0.1f);
    CHECK(run(in, p, false) == in);
    ReverbParams z; z.mixPct = 0.f; CHECK(run(in, z, true) == in);
    // taille de bloc sans effet sur le résultat
    CHECK(run(in, p, true, 144) == run(in, p, true, 4800));
    CHECK(run(in, p, true, 144) == run(in, p, true, 1));
}

static void testLevelAndControls() {
    auto in = noise(96000, 0.1f);                                // ≈ -25 dBFS rms
    auto wetRms = [&](float mix, float size, float damp) {
        ReverbParams p; p.mixPct = mix; p.sizePct = size; p.dampPct = damp;
        auto o = run(in, p, true); std::vector<float> w(o.size()); for (std::size_t i = 0; i < o.size(); ++i) w[i] = o[i] - in[i];
        return rmsOf(w, 48000, 96000);
    };
    const double dry = rmsOf(in, 48000, 96000);
    const double w25 = wetRms(25, 50, 50), w50 = wetRms(50, 50, 50), w100 = wetRms(100, 50, 50);
    std::printf("  niveau d'écho / voix : mix 25 = %.1f dB, 50 = %.1f dB, 100 = %.1f dB (taille 50, aigus 50)\n", db(w25 / dry), db(w50 / dry), db(w100 / dry));
    CHECK(w25 < w50 && w50 < w100);
    CHECK(std::fabs(db(w50 / w25) - 6.0) < 0.5 && std::fabs(db(w100 / w50) - 6.0) < 0.5);   // réglage linéaire : ×2 = +6 dB
    CHECK(db(w100 / dry) > -6.0 && db(w100 / dry) < 6.0);                                    // plage utile : à fond ≈ aussi fort que la voix
    CHECK(db(w25 / dry) < -6.0 && db(w25 / dry) > -24.0);                                    // réglage par défaut : discret mais présent
    // une grande salle s'éteint plus lentement qu'une petite
    auto tail = [&](float size) { ReverbParams p; p.mixPct = 100.f; p.sizePct = size; std::vector<float> imp(96000, 0.f); imp[0] = 0.5f; auto o = run(imp, p, true); return std::pair<double, double>(rmsOf(o, 24000, 36000), rmsOf(o, 72000, 84000)); };
    const auto small = tail(0), large = tail(100);
    std::printf("  queue après 0,5 s / 1,5 s : petite salle %.1f / %.1f dB, grande salle %.1f / %.1f dB\n", db(small.first), db(small.second), db(large.first), db(large.second));
    CHECK(large.second > small.second * 3.0);
    CHECK(large.second < large.first);                                                      // elle décroît bien
    // adoucissement des aigus : plus de « damp » = moins d'aigus dans la queue
    auto hf = [&](float damp) { ReverbParams p; p.mixPct = 100.f; p.dampPct = damp; auto burst = noise(4800, 0.3f); burst.resize(96000, 0.f); auto o = run(burst, p, true);
        double d = 0, s = 0; for (std::size_t i = 24000; i < 72000; ++i) { const double dd = o[i] - o[i - 1]; d += dd * dd; s += (double)o[i] * o[i]; } return std::sqrt(d / std::max(s, 1e-18)); };
    std::printf("  rapport aigus/total de la queue : damp 0 = %.2f, damp 100 = %.2f\n", hf(0), hf(100));
    CHECK(hf(100) < hf(0) * 0.8);
}

static void testPredelay() {
    ReverbParams p; p.mixPct = 100.f; p.predelayMs = 100.f;
    std::vector<float> imp(48000, 0.f); imp[10000] = 0.5f;
    auto o = run(imp, p, true);
    CHECK(o[10000] == 0.5f);                                                            // la voix directe n'attend pas
    for (std::size_t i = 10001; i < 10000 + 4800 + 1100; ++i) CHECK(o[i] == 0.f);        // pas d'écho avant 100 ms + le premier retard de la salle
    double e = 0; for (std::size_t i = 10000 + 4800 + 1100; i < 25000; ++i) e += std::fabs(o[i]); CHECK(e > 0.05);
    ReverbParams q; q.mixPct = 100.f; q.predelayMs = 0.f; auto o0 = run(imp, q, true); double first = 0; for (std::size_t i = 10001; i < 20000; ++i) if (o0[i] != 0.f) { first = (double)(i - 10000); break; }
    std::printf("  premier écho : %.0f échantillons sans pré-délai, ≥ %d avec 100 ms\n", first, 4800 + 1100); CHECK(first > 1100 && first < 1300);
    // glissement : bouger le curseur en cours de route ne fait pas de saut (les valeurs restent bornées et finies, pas d'explosion)
    auto in = noise(96000, 0.2f); ReverbParams m; m.mixPct = 100.f; Reverb r; r.init(SR); std::vector<float> v = in; double pk = 0;
    for (std::size_t i = 0; i < v.size(); i += 144) { m.predelayMs = (i / 9600) % 2 ? 0.f : 180.f; r.process(v.data() + i, std::min<std::size_t>(144, v.size() - i), m, true); }
    for (float s : v) { CHECK(std::isfinite(s)); pk = std::max(pk, (double)std::fabs(s)); } CHECK(pk < 5.0);
    { std::vector<float> tone(96000); for (std::size_t i = 0; i < tone.size(); ++i) tone[i] = 0.3f * std::sin(2 * kPi * 230.0 * i / 48000.0);
      Reverb r2; r2.init(SR); ReverbParams q2; q2.mixPct = 100.f; q2.sizePct = 20.f; auto t = tone; double mj = 0;
      for (std::size_t i = 0; i < t.size(); i += 144) { q2.predelayMs = i < 48000 ? 0.f : 190.f; r2.process(t.data() + i, std::min<std::size_t>(144, t.size() - i), q2, true); }
      for (std::size_t i = 48000; i < 60000; ++i) mj = std::max(mj, (double)std::fabs((t[i] - tone[i]) - (t[i - 1] - tone[i - 1])));
      double base = 0; for (std::size_t i = 30000; i < 40000; ++i) base = std::max(base, (double)std::fabs((t[i] - tone[i]) - (t[i - 1] - tone[i - 1])));
      std::printf("  glissement du pré-délai : plus grand saut %.4f (en régime stable : %.4f)\n", mj, base); CHECK(mj < base * 2.0 + 0.001); }
    // valeurs absurdes : bornées à 200 ms
    ReverbParams b; b.mixPct = 100.f; b.predelayMs = 1e9f; auto ob = run(imp, b, true); for (float s : ob) CHECK(std::isfinite(s));
    ReverbParams c2; c2.mixPct = 100.f; c2.predelayMs = 200.f; auto oc = run(imp, c2, true); CHECK(ob == oc);                        // 1e9 ms = 200 ms (borné)
    ReverbParams ng; ng.mixPct = 100.f; ng.predelayMs = -50.f; ReverbParams z0; z0.mixPct = 100.f; CHECK(run(imp, ng, true) == run(imp, z0, true));  // négatif = 0
}

static void setE(EchoParams& q, float t, float fb, float mix, float damp) { q.timeMs = t; q.feedbackPct = fb; q.mixPct = mix; q.dampPct = damp; }

static void testEcho() {
    EchoParams p; p.timeMs = 350.f; p.feedbackPct = 50.f; p.mixPct = 100.f; p.dampPct = 0.f;
    auto runE = [&](std::vector<float> v, const EchoParams& q, bool wanted, std::size_t bs = 144) { Echo e; e.init(SR); blocks(v, [&](float* x, std::size_t n) { e.process(x, n, q, wanted); }, bs); return v; };
    std::vector<float> imp(96000, 0.f); imp[10000] = 0.5f;
    auto o = runE(imp, p, true);
    for (std::size_t i = 0; i < 10000; ++i) CHECK(o[i] == 0.f);
    CHECK(o[10000] == 0.5f);                                                                // voix directe : au même échantillon, intacte
    for (std::size_t i = 10001; i < 10000 + 16800; ++i) CHECK(o[i] == 0.f);                  // silence jusqu'à la première répétition
    NEAR_(o[10000 + 16800], 0.5, 0.02);                                                    // 1re répétition pile à 350 ms, même niveau (mix 100 %)
    const double r1 = std::fabs(o[10000 + 16800]), r2 = std::fabs(o[10000 + 2 * 16800]);
    std::printf("  répétitions : 1re %.3f, 2e %.3f (retour 50 %%)\n", r1, r2);
    CHECK(r2 > 0.1 && r2 < r1);                                                             // la 2e est plus faible
    EchoParams nofb; setE(nofb, 350.f, 0.f, 100.f, 0.f); auto o2 = runE(imp, nofb, true); CHECK(std::fabs(o2[10000 + 2 * 16800]) < 1e-6);   // retour 0 % : une seule répétition
    // coupé / mix 0 : identique au bit près ; indépendant de la taille des blocs
    auto in = noise(96000, 0.1f);
    { EchoParams h; setE(h, 350.f, 0.f, 50.f, 0.f); auto oh = runE(imp, h, true), o1 = runE(imp, p, true);
      NEAR_(oh[10000 + 16800], 0.25, 0.01); NEAR_(o1[10000 + 16800], 0.5, 0.01); }          // mix 50 % : répétition moitié moins forte
    CHECK(runE(in, p, false) == in);
    EchoParams z; setE(z, 350.f, 50.f, 0.f, 0.f); CHECK(runE(in, z, true) == in);
    CHECK(runE(in, p, true, 144) == runE(in, p, true, 4800)); CHECK(runE(in, p, true, 144) == runE(in, p, true, 1));
    // les aigus s'éteignent à chaque répétition quand « damp » est haut
    auto burst = noise(2400, 0.4f); burst.resize(96000, 0.f);
    auto hf = [&](float damp) { EchoParams q; setE(q, 350.f, 70.f, 100.f, damp); auto v = runE(burst, q, true); double d = 0, s = 0; for (std::size_t i = 16800 * 3; i < 16800 * 3 + 2400; ++i) { const double dd = v[i] - v[i - 1]; d += dd * dd; s += (double)v[i] * v[i]; } return std::sqrt(d / std::max(s, 1e-18)); };
    std::printf("  aigus de la 3e répétition : damp 0 = %.2f, damp 100 = %.2f\n", hf(0), hf(100)); CHECK(hf(100) < hf(0) * 0.7);
    // stabilité : retour maximal (90 %), aigus ouverts, son pleine échelle 10 s : sortie bornée
    EchoParams mx; mx.feedbackPct = 100.f; mx.mixPct = 100.f; mx.dampPct = 0.f; mx.timeMs = 20.f;
    std::vector<float> loud(480000); for (std::size_t i = 0; i < loud.size(); ++i) loud[i] = (i / 24) % 2 ? 1.f : -1.f; auto ol = runE(loud, mx, true);
    double pk = 0; for (float s : ol) { CHECK(std::isfinite(s)); pk = std::max(pk, (double)std::fabs(s)); } std::printf("  retour maximal, pleine échelle : crête %.1f\n", pk); CHECK(pk < 25.0);
    // changer le délai en cours de route : glisse sans saut (note continue, du délai 200 ms à 600 ms)
    std::vector<float> tone(96000); for (std::size_t i = 0; i < tone.size(); ++i) tone[i] = 0.3f * std::sin(2 * kPi * 230.0 * i / 48000.0);
    { Echo e; e.init(SR); EchoParams q; q.mixPct = 100.f; q.feedbackPct = 0.f; q.dampPct = 0.f; auto t = tone;
      for (std::size_t i = 0; i < t.size(); i += 144) { q.timeMs = i < 48000 ? 200.f : 610.f; e.process(t.data() + i, std::min<std::size_t>(144, t.size() - i), q, true); }
      double mj = 0; for (std::size_t i = 20000; i < t.size(); ++i) mj = std::max(mj, (double)std::fabs((t[i] - tone[i]) - (t[i - 1] - tone[i - 1])));
      std::printf("  glissement du délai : plus grand saut de l'écho %.4f\n", mj); CHECK(mj < 0.15); }
    // extinction en rampe de 5 ms, puis plus aucun calcul ; rallumé sur du silence : aucune vieille répétition
    { Echo e; e.init(SR); auto a = noise(48000, 0.2f); blocks(a, [&](float* x, std::size_t n) { e.process(x, n, p, true); }); CHECK(e.active());
      auto b = noise(4800, 0.2f, 9), c = b; blocks(c, [&](float* x, std::size_t n) { e.process(x, n, p, false); });
      for (std::size_t i = 600; i < c.size(); ++i) { if (c[i] != b[i]) { CHECK(false); break; } }
      CHECK(!e.active());
      std::vector<float> sil(48000, 0.f); blocks(sil, [&](float* x, std::size_t n) { e.process(x, n, p, true); }); for (float s : sil) CHECK(s == 0.f); }
    // valeurs absurdes bornées ; jamais initialisé : passe tel quel
    EchoParams bad; bad.timeMs = -5.f; bad.feedbackPct = 1e9f; bad.mixPct = 1e9f; bad.dampPct = -1e9f; for (float s : runE(in, bad, true)) CHECK(std::isfinite(s));
    Echo raw; auto w = in; blocks(w, [&](float* x, std::size_t n) { raw.process(x, n, p, true); }); CHECK(w == in);
    // coût
    auto big = noise(480000, 0.1f); auto t0 = std::chrono::steady_clock::now(); runE(big, p, true); const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    auto t1 = std::chrono::steady_clock::now(); runE(big, p, false); const double ms0 = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t1).count();
    std::printf("  coût de l'écho : %.1f ms pour 10 s (coupé : %.1f ms)\n", ms, ms0); CHECK(ms < 300 && ms0 < ms * 0.3);
}

static void testWhoHearsWhat() {
    // règle produit : le stream entend tout ce qui est allumé ; le casque n'entend écho/réverb que si « m'entendre avec écho et réverb », la voix changée que si « m'entendre avec ma voix changée »
    for (int bits = 0; bits < 32; ++bits) {
        FxParams p; const bool voice = bits & 1, echo = bits & 2, rev = bits & 4, monFx = bits & 8, monVoice = bits & 16;
        p.voice.on = voice; p.echo.on = echo; p.rev.on = rev; p.monitorFx = monFx; p.monitorVoice = monVoice;
        CHECK(streamHearsVoice(p) == voice);
        CHECK(headHearsVoice(p) == (voice && monVoice));
        CHECK(headHearsEcho(p) == (echo && monFx));
        CHECK(headHearsReverb(p) == (rev && monFx));
    }
    FxParams d; CHECK(!d.monitorFx.load() && !d.monitorVoice.load() && !headHearsVoice(d) && !headHearsEcho(d) && !headHearsReverb(d));   // rien dans le casque par défaut
    MasterParams m; CHECK(m.loadHeadPct.load() == 0.f && m.loadStreamPct.load() == 0.f && m.loadProcessPct.load() == 0.f);
}

static void testSwitching() {
    ReverbParams p; p.mixPct = 100.f; p.sizePct = 80.f;
    auto in = noise(96000, 0.2f);
    Reverb r; r.init(SR);
    std::vector<float> v = in;
    // allumée pendant 1 s, coupée à la seconde 1, rallumée à la seconde 1,5 sur silence
    for (std::size_t i = 0; i < 48000; i += 144) r.process(v.data() + i, std::min<std::size_t>(144, 48000 - i), p, true);
    CHECK(r.active());
    std::vector<float> w(in.begin() + 48000, in.end());
    for (std::size_t i = 0; i < w.size(); i += 144) r.process(w.data() + i, std::min<std::size_t>(144, w.size() - i), p, false);
    // l'écho est fondu en 5 ms (240 échantillons) : ensuite la sortie est la voix directe seule
    for (std::size_t i = 300; i < w.size(); ++i) { if (w[i] != in[48000 + i]) { CHECK(false); break; } }
    CHECK(!r.active());
    // pas de coupure sèche : l'écho décroît en rampe sur ~5 ms (fenêtres de 1 ms), il ne disparaît pas d'un seul échantillon
    { Reverb q; q.init(SR); auto a = noise(48000, 0.2f); blocks(a, [&](float* x, std::size_t n) { q.process(x, n, p, true); });
      auto b = noise(2400, 0.2f, 9), c = b; blocks(c, [&](float* x, std::size_t n) { q.process(x, n, p, false); });
      std::vector<float> wet(b.size()); for (std::size_t i = 0; i < b.size(); ++i) wet[i] = c[i] - b[i];
      double win[7]; for (int k = 0; k < 7; ++k) win[k] = rmsOf(wet, k * 48, k * 48 + 48);
      std::printf("  extinction, écho par fenêtre de 1 ms : %.3f %.3f %.3f %.3f %.3f %.3f %.3f\n", win[0], win[1], win[2], win[3], win[4], win[5], win[6]);
      CHECK(win[0] > 0.0); CHECK(win[1] < win[0] * 1.3 && win[2] < win[1] * 1.3 && win[3] < win[2] * 1.3);     // descente régulière
      CHECK(win[1] > win[0] * 0.4 && win[2] > win[0] * 0.15);                                                   // pas coupé net dès le début
      CHECK(win[6] == 0.0); }
    // rallumée sur du silence : aucune vieille queue qui ressort
    std::vector<float> sil(9600, 0.f); blocks(sil, [&](float* x, std::size_t n) { r.process(x, n, p, true); });
    for (float s : sil) CHECK(s == 0.f);
}

static void testRobustness() {
    ReverbParams p; p.mixPct = 100.f; p.sizePct = 100.f; p.dampPct = 0.f;
    std::vector<float> loud(480000, 0.f); for (std::size_t i = 0; i < loud.size(); ++i) loud[i] = (i / 24) % 2 ? 1.f : -1.f;    // onde carrée pleine échelle pendant 10 s
    auto o = run(loud, p, true);
    double pk = 0; bool ok = true; for (float s : o) { if (!std::isfinite(s)) ok = false; pk = std::max(pk, (double)std::fabs(s)); }
    std::printf("  onde pleine échelle, réglages extrêmes : crête de sortie %.2f (le limiteur de sortie fait le reste)\n", pk);
    CHECK(ok); CHECK(pk < 20.0);
    ReverbParams bad; bad.mixPct = 500.f; bad.sizePct = -40.f; bad.dampPct = 1e9f;     // valeurs absurdes : bornées, pas de plantage
    auto in = noise(48000, 0.1f); auto o2 = run(in, bad, true); for (float s : o2) CHECK(std::isfinite(s));
    // jamais initialisée : le son passe tel quel
    Reverb raw; auto z = in; blocks(z, [&](float* x, std::size_t n) { raw.process(x, n, p, true); }); CHECK(z == in);
    // très petit signal : pas de nombres dénormalisés qui ralentiraient
    std::vector<float> tiny(48000, 1e-30f); auto t0 = std::chrono::steady_clock::now(); auto ot = run(tiny, p, true); const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    (void)ot; std::printf("  1 s de signal minuscule : %.1f ms\n", ms); CHECK(ms < 200);
    // coût : 10 s de son, mixé en blocs de 3 ms
    auto tenS = noise(480000, 0.1f); auto t1 = std::chrono::steady_clock::now(); auto oo = run(tenS, p, true); const double ms2 = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t1).count();
    (void)oo; std::printf("  coût : %.1f ms de calcul pour 10 s de son (%.2f %% d'un cœur)\n", ms2, ms2 / 100.0); CHECK(ms2 < 500);
    // coupée : plus aucun calcul (moteur au repos = processeur au repos)
    auto t2 = std::chrono::steady_clock::now(); auto off = run(tenS, p, false); const double ms3 = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t2).count();
    (void)off; std::printf("  coupée : %.1f ms pour 10 s de son\n", ms3); CHECK(ms3 < ms2 * 0.3);
}

static void testChainIntegration() {
    // casque et stream ont chacun leur propre réverb (états séparés) : ce qu'un chemin entend ne dépend pas de l'autre
    FxParams fp; fp.rev.on = true; fp.rev.mixPct = 100.f;
    FxChain head, stream; head.init(SR); stream.init(SR);
    auto in = noise(48000, 0.1f); auto h = in, s = in;
    blocks(h, [&](float* x, std::size_t n) { head.process(x, n, fp, kFxCount); head.ambience(x, n, fp, false, true); });
    blocks(s, [&](float* x, std::size_t n) { stream.process(x, n, fp, kFxCount); stream.ambience(x, n, fp, false, false); });
    CHECK(s == in);                                         // ce chemin n'a pas demandé la réverb : signal inchangé
    CHECK(h != in);                                         // ce chemin l'a demandée : écho ajouté
    // la voix directe du casque (premiers échantillons, avant le premier écho) est intacte : latence 0
    bool same = true; for (std::size_t i = 0; i < 1000; ++i) if (h[i] != in[i]) same = false; CHECK(same);
    // le repère « Écoute » et le décompte des effets entendus ne changent pas avec la réverb
    CHECK(kFxCount == 3); fp.rev.on = true; fp.echo.on = true; fp.voice.on = true; CHECK(heardCount(fp, 144) == kFxCount);
}

int main() {
    std::printf("Réverb : latence nulle, réglages, extinction sans clic, robustesse\n");
    testZeroLatency(); testLevelAndControls(); testPredelay(); testEcho(); testWhoHearsWhat(); testSwitching(); testRobustness(); testChainIntegration();
    if (failures) { std::printf("%d ÉCHEC(S)\n", failures); return 1; }
    std::printf("Tous les tests de la réverb passent.\n"); return 0;
}
