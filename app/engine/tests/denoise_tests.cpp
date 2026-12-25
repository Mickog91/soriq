// Tests de l'anti-bruit de voix (RNNoise) du chemin stream.
// g++ -std=c++17 -O2 -Wall -Wextra -DTRAINING=0 -o denoise_tests tests/denoise_tests.cpp third_party/rnnoise/{celt_lpc,denoise,kiss_fft,pitch,rnn,rnn_data}.c  (voir build_engine.sh pour les .c compilés à part)
// Limite assumée : la « voix » de test est une voix de synthèse (flite) : elle prouve que le branchement est juste et que le bruit tombe,
// pas que la voix de Mike garde son timbre. Ça, seule son oreille peut le dire.
#include <chrono>
#include <cstdio>
#include <fstream>
#include <random>
#include "../core/denoise.hpp"
#include "../core/wav.hpp"
using namespace soriq;

static int failures = 0;
#define CHECK(c) do{ if(!(c)){ std::printf("ÉCHEC ligne %d : %s\n",__LINE__,#c); ++failures; } }while(0)
static const int N = VoiceDenoiser::kLatency;

static std::vector<float> loadSpeech() {
    std::ifstream f("tests/data/speech-flite.wav", std::ios::binary); std::vector<std::uint8_t> b((std::istreambuf_iterator<char>(f)), {});
    WavResult w = loadWavMono48k(b.data(), b.size()); return w.ok ? w.mono : std::vector<float>{};
}
static double rms(const std::vector<float>& v, size_t a, size_t b) { double s = 0; for (size_t i = a; i < b; ++i) s += (double)v[i] * v[i]; return std::sqrt(s / std::max<size_t>(1, b - a)); }
static double db(double x) { return 20 * std::log10(std::max(x, 1e-9)); }
static std::vector<float> run(const std::vector<float>& in, bool on, float amount, const std::vector<size_t>& blocks, VoiceDenoiser& d) {
    std::vector<float> out = in; size_t pos = 0, k = 0;
    while (pos < out.size()) { size_t n = std::min(blocks[k++ % blocks.size()], out.size() - pos); d.process(out.data() + pos, n, on, amount); pos += n; }
    return out;
}
static std::vector<float> run(const std::vector<float>& in, bool on, float amount = 1.f) { VoiceDenoiser d; d.init(); return run(in, on, amount, {144}, d); }
static std::vector<float> noise(size_t n, double rmsDb, unsigned seed) {
    std::mt19937 g(seed); std::normal_distribution<float> nd(0.f, 1.f); std::vector<float> v(n); const double a = std::pow(10.0, rmsDb / 20);
    for (size_t i = 0; i < n; ++i) v[i] = (float)(a * nd(g));
    return v;
}

int main() {
    const std::vector<float> speech = loadSpeech();
    CHECK(speech.size() > 48000 * 5);
    const size_t L = speech.size();

    // 1) retard constant et exact, anti-bruit coupé : sortie = entrée retardée de 480, bit à bit
    { auto out = run(speech, false);
      bool exact = true; for (size_t i = 0; i < L; ++i) { const float want = i < (size_t)N ? 0.f : speech[i - N]; if (out[i] != want) { exact = false; break; } }
      CHECK(exact); }
    // 2) même résultat quel que soit le découpage en blocs (le moteur reçoit des blocs de tailles variables)
    { VoiceDenoiser a, b, c; a.init(); b.init(); c.init();
      auto o1 = run(speech, true, 1.f, {144}, a), o2 = run(speech, true, 1.f, {1, 7, 480, 1000, 33, 480, 479}, b), o3 = run(speech, true, 1.f, {10000}, c);
      CHECK(o1 == o2); CHECK(o1 == o3); }
    // 3) alignement : le son nettoyé et le son d'origine retardé coïncident (sinon, mélange partiel = filtre en peigne)
    { auto wet = run(speech, true), dry = run(speech, false); double num = 0, e1 = 0, e2 = 0, bestC = -2; int bestLag = 0;
      for (int lag = -3; lag <= 3; ++lag) { num = e1 = e2 = 0; for (size_t i = 5000; i + 5000 < L; ++i) { num += (double)wet[i + lag] * dry[i]; e1 += (double)wet[i + lag] * wet[i + lag]; e2 += (double)dry[i] * dry[i]; }
        const double c = num / std::sqrt(e1 * e2); if (c > bestC) { bestC = c; bestLag = lag; } }
      std::printf("  alignement nettoyé / d'origine : décalage %d échantillon(s), ressemblance %.3f\n", bestLag, bestC);
      CHECK(std::abs(bestLag) <= 1); CHECK(bestC > 0.9); }
    // 4) bruit des pauses : trois sortes de bruit, voix à −22 dBFS entre des silences de 1,5 s
    //    (le ronflement 100 Hz sur un souffle est le cas le plus dur pour RNNoise : seuil plus bas)
    std::vector<float> clean(48000, 0.f);
    for (int rep = 0; rep < 3; ++rep) { for (float v : speech) clean.push_back(v * 0.5f); clean.insert(clean.end(), 72000, 0.f); }
    struct Kind { const char* name; int type; double minGain; };
    for (const Kind k : {Kind{"rose (pièce, ventilateur)", 1, 15.0}, Kind{"blanc (souffle)", 0, 6.0}, Kind{"ronflement 100 Hz + souffle", 2, 5.0}})
      for (int lvl : {-55, -45}) {
        std::mt19937 g(5); std::normal_distribution<float> nd(0.f, 1.f); const double amp = std::pow(10.0, lvl / 20.0); float lp = 0.f;
        std::vector<float> noisy(clean.size());
        for (size_t i = 0; i < clean.size(); ++i) { float n = nd(g); if (k.type == 1) { lp = 0.97f * lp + 0.2f * n; n = lp * 2.2f; } if (k.type == 2) n = 0.6f * n + 1.2f * std::sin(2 * 3.14159265f * 100 * i / 48000.f); noisy[i] = clean[i] + (float)(amp * n); }
        auto out = run(noisy, true);
        double pin = 0, pout = 0, sin_ = 0, sout = 0; long np = 0, ns = 0;
        for (size_t a = N + 48000; a + 480 <= clean.size(); a += 480) {           // a : position dans la sortie ; la voix propre correspondante est N plus tôt
            const size_t c0 = a - N; bool pause = true, speak = false;
            for (size_t i = 0; i < 480; i += 40) { if (std::fabs(clean[c0 + i]) > 1e-4f) pause = false; if (std::fabs(clean[c0 + i]) > 1e-2f) speak = true; }
            if (pause) for (size_t i = (c0 > 19200 ? c0 - 19200 : 0); i < c0; i += 200) if (std::fabs(clean[i]) > 1e-4f) { pause = false; break; }   // 0,4 s de queue de voix exclues
            const double ri = rms(noisy, c0, c0 + 480), ro = rms(out, a, a + 480);
            if (pause) { pin += ri * ri; pout += ro * ro; ++np; } else if (speak && rms(clean, c0, c0 + 480) > 0.02) { sin_ += ri * ri; sout += ro * ro; ++ns; }
        }
        const double gain = db(std::sqrt(pin / np)) - db(std::sqrt(pout / np)), keep = db(std::sqrt(sout / ns)) - db(std::sqrt(sin_ / ns));
        std::printf("  %-28s %d dBFS : pauses -%.1f dB, voix %+.1f dB (%ld pauses, %ld trames de voix)\n", k.name, lvl, gain, keep, np, ns);
        CHECK(np > 100 && ns > 100); CHECK(gain > k.minGain); CHECK(keep > -4.0);
      }
    // 5) voix propre, sans bruit : pas d'abîmage grave
    { auto out = run(speech, true); double so = 0, si = 0; for (size_t i = N; i < L; ++i) { so += (double)out[i] * out[i]; si += (double)speech[i - N] * speech[i - N]; }
      const double d = db(std::sqrt(so / si)); std::printf("  voix propre : %.1f dB\n", d); CHECK(d > -4.0); }
    // 6) force 50 % = moyenne exacte entre sortie brute et nettoyée (le réseau voit la même entrée quelle que soit la force)
    { auto full = run(speech, true, 1.f), half = run(speech, true, 0.5f), dry = run(speech, false); double worst = 0;
      for (size_t i = 4000; i < L; ++i) worst = std::max(worst, (double)std::fabs(half[i] - 0.5f * (full[i] + dry[i])));
      CHECK(worst < 1e-5); }
    // 7) activer / couper en pleine parole : pas de clic (marche entre deux échantillons voisins pas plus grande que dans le son d'origine)
    { std::vector<float> in = speech; VoiceDenoiser d; d.init(); std::vector<float> out = in; size_t pos = 0; bool on = false;
      while (pos < out.size()) { const size_t n = std::min<size_t>(18000, out.size() - pos); d.process(out.data() + pos, n, on, 1.f); pos += n; on = !on; }
      auto wetOnly = run(in, true), dryOnly = run(in, false);
      auto maxStep = [](const std::vector<float>& v) { double m = 0; for (size_t i = 1; i < v.size(); ++i) m = std::max(m, (double)std::fabs(v[i] - v[i - 1])); return m; };
      const double stepOut = maxStep(out), ref = std::max(maxStep(wetOnly), maxStep(dryOnly));
      std::printf("  bascule en parole : plus grosse marche %.4f (références : brut %.4f, nettoyé %.4f)\n", stepOut, maxStep(dryOnly), maxStep(wetOnly));
      CHECK(stepOut <= ref * 1.05);
      for (float v : out) { if (!std::isfinite(v) || std::fabs(v) > 2.f) { CHECK(false); break; } } }
    // 7b) le fondu dure bien ~5 ms (bruit seul : la différence brut / nettoyé est grande, donc visible) et la reprise est immédiate après une coupure courte
    { const size_t T = 48000 * 2, len = T + 48000; std::vector<float> pink(len); { std::mt19937 g(3); std::normal_distribution<float> nd(0.f, 1.f); float lp = 0.f; for (auto& v : pink) { lp = 0.97f * lp + 0.2f * nd(g); v = lp * 2.2f * 0.006f; } }
      VoiceDenoiser d; d.init(); std::vector<float> tog = pink; d.process(tog.data(), 48000, true, 1.f); d.process(tog.data() + 48000, 19200, false, 1.f);   // 0,4 s coupé
      const size_t t0 = 48000 + 19200; d.process(tog.data() + t0, len - t0, true, 1.f);
      auto always = run(pink, true), dry = run(pink, false);
      double early = 0, plateau = 0; for (size_t i = 0; i < 12; ++i) { early += std::fabs(tog[t0 + i] - dry[t0 + i]); plateau += std::fabs(tog[t0 + 300 + i] - dry[t0 + 300 + i]); }
      std::printf("  reprise après coupure : écart au son brut %.5f au début, %.5f après 6 ms\n", early, plateau);
      CHECK(plateau > 0 && early < 0.2 * plateau);                                      // fondu progressif, pas de saut
      double eTog = 0, eAlw = 0; for (size_t i = t0 + 2000; i < t0 + 2480; ++i) { eTog += (double)tog[i] * tog[i]; eAlw += (double)always[i] * always[i]; }
      CHECK(eTog < 1.5 * eAlw); }                                                       // 40 ms après la reprise, le bruit est déjà aussi bas que si l'anti-bruit n'avait jamais été coupé
    // 8) longue pause puis reprise : rien d'aberrant (le réseau est recalé en douceur)
    { std::vector<float> in(48000 * 5, 0.f); auto s = noise(48000, -30, 5); in.insert(in.end(), s.begin(), s.end());
      VoiceDenoiser d; d.init(); std::vector<float> out = in; d.process(out.data(), 48000 * 5, false, 1.f); d.process(out.data() + 48000 * 5, 48000, true, 1.f);
      bool fine = true; for (float v : out) if (!std::isfinite(v) || std::fabs(v) > 2.f) fine = false; CHECK(fine); }
    // 9) pas initialisé : le son passe tel quel, sans retard
    { VoiceDenoiser d; std::vector<float> v = {0.1f, -0.2f, 0.3f}; auto w = v; d.process(w.data(), w.size(), true, 1.f); CHECK(w == v); CHECK(!d.ready()); }
    // 10) coût : une trame de 10 ms
#if !defined(__SANITIZE_ADDRESS__) && !defined(__SANITIZE_UNDEFINED__)
    { VoiceDenoiser d; d.init(); std::vector<float> in = speech; const auto t0 = std::chrono::steady_clock::now(); d.process(in.data(), in.size(), true, 1.f);
      const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count(); const double perFrame = ms / (L / 480.0);
      std::printf("  coût : %.3f ms par trame de 10 ms (%.1f %% d'un cœur)\n", perFrame, perFrame * 10); CHECK(perFrame < 2.0); }
#endif
    if (failures) { std::printf("%d échec(s)\n", failures); return 1; }
    std::printf("Tous les tests de l'anti-bruit passent.\n"); return 0;
}
