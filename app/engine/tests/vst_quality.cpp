// Mesures de QUALITÉ du son à travers l'hôte VST3 de Soriq (core/vst3host.hpp), avec de vrais plugins VST3 compilés depuis le SDK de Steinberg.
// Question posée : « charger un plugin sur le micro change-t-il la qualité de la voix ? ». Pour chaque effet :
//   latence annoncée et mesurée · gain · écart de forme d'onde (test de nullité, gain et retard compensés) · distorsion + bruit (sinus 1 kHz) ·
//   réponse en fréquence · bruit ajouté sur du silence · décalage continu · même résultat quelle que soit la taille des blocs · coût CPU par bloc de 3 ms.
// Lancer : SORIQ_VST_DIR=/tmp/vst3sdk_src/build/VST3/Release /tmp/vst_quality [--all]     (voir tests/build_vst_tests.sh pour compiler)
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include "../core/vst3host.hpp"
using namespace soriq::vst;

static constexpr double SR = 48000.0, PI = 3.14159265358979323846;
using Buf = std::vector<float>;

static double rms(const Buf& v, size_t a = 0, size_t b = (size_t)-1) { b = std::min(b, v.size()); double s = 0; for (size_t i = a; i < b; ++i) s += (double)v[i] * v[i]; return b > a ? std::sqrt(s / (double)(b - a)) : 0.0; }
static double db(double x) { return 20.0 * std::log10(std::max(x, 1e-12)); }
static double peakOf(const Buf& v) { double p = 0; for (float x : v) p = std::max(p, (double)std::fabs(x)); return p; }

// Voix synthétique : trains d'impulsions glottiques (≈120 Hz, léger vibrato) passés dans trois formants (voyelle « a »), syllabes d'environ 0,35 s, plancher de bruit à −70 dBFS.
static Buf voice(double seconds) {
    const size_t n = (size_t)(seconds * SR); Buf out(n); std::mt19937 rng(7); std::normal_distribution<float> nd(0.f, 1.f);
    struct Bq { double b0, b1, b2, a1, a2, z1 = 0, z2 = 0; double run(double x) { const double y = b0 * x + z1; z1 = b1 * x - a1 * y + z2; z2 = b2 * x - a2 * y; return y; } };
    auto res = [](double f, double bw) { const double r = std::exp(-PI * bw / SR), th = 2 * PI * f / SR; Bq q; q.a1 = -2 * r * std::cos(th); q.a2 = r * r; q.b0 = 1 - r; q.b1 = 0; q.b2 = 0; return q; };
    Bq f1 = res(800, 90), f2 = res(1200, 110), f3 = res(2800, 170); double phase = 0;
    for (size_t i = 0; i < n; ++i) {
        const double t = (double)i / SR, f0 = 120.0 * (1.0 + 0.01 * std::sin(2 * PI * 5.0 * t));
        phase += f0 / SR; double pulse = 0; if (phase >= 1.0) { phase -= 1.0; pulse = 1.0; }
        const double src = pulse * 20.0 + 0.02 * nd(rng);
        const double env = std::pow(std::max(0.0, std::sin(PI * std::fmod(t, 0.35) / 0.28)), 1.5) * (std::fmod(t, 0.35) < 0.28 ? 1.0 : 0.0);
        const double v = (f1.run(src) + 0.6 * f2.run(src) + 0.3 * f3.run(src)) * env;
        out[i] = (float)v;
    }
    const double r = rms(out); for (float& x : out) x = (float)(x * (0.1 / r) + 3e-4 * nd(rng));      // ≈ −20 dBFS RMS + bruit de fond ≈ −70 dBFS
    return out;
}
static Buf sine(double hz, double amp, double seconds) { const size_t n = (size_t)(seconds * SR); Buf v(n); for (size_t i = 0; i < n; ++i) v[i] = (float)(amp * std::sin(2 * PI * hz * (double)i / SR)); return v; }

static Buf run(Instance& in, Buf x, int block) { for (size_t i = 0; i < x.size(); i += (size_t)block) in.process(x.data() + i, (int)std::min<size_t>((size_t)block, x.size() - i)); return x; }
static double amplitudeAt(const Buf& v, double hz, size_t a, size_t b) {       // amplitude de la composante à hz (moindres carrés)
    double sc = 0, ss = 0; for (size_t i = a; i < b; ++i) { const double w = 2 * PI * hz * (double)i / SR; sc += v[i] * std::cos(w); ss += v[i] * std::sin(w); }
    const double k = 2.0 / (double)(b - a); return std::hypot(sc, ss) * k;
}
static double thdn(const Buf& v, double hz, size_t a, size_t b) {                  // (tout sauf le fondamental) / fondamental, en dB
    double sc = 0, ss = 0; for (size_t i = a; i < b; ++i) { const double w = 2 * PI * hz * (double)i / SR; sc += v[i] * std::cos(w); ss += v[i] * std::sin(w); }
    const double k = 2.0 / (double)(b - a), A = sc * k, B = ss * k; double e = 0;
    for (size_t i = a; i < b; ++i) { const double w = 2 * PI * hz * (double)i / SR, d = v[i] - A * std::cos(w) - B * std::sin(w); e += d * d; }
    return db(std::sqrt(e / (double)(b - a)) / (std::hypot(A, B) / std::sqrt(2.0)));
}
static int measuredLatency(Instance& in) {                                             // impulsion → position du maximum de la sortie
    Buf x(4800, 0.f); x[100] = 0.8f; Buf y = run(in, x, 144); int at = 0; float p = 0; for (size_t i = 0; i < y.size(); ++i) if (std::fabs(y[i]) > p) { p = std::fabs(y[i]); at = (int)i; } return at - 100;
}
struct Row { std::string name; int latRep = 0, latMeas = 0; double gainDb = 0, nullDb = 0, thdDb = 0, noiseDb = -200, dc = 0, chunkDiff = 0, cpuAvgUs = 0, cpuMaxUs = 0, resp[6] = {0}; bool finite = true; };
static const double kHz[6] = {100, 500, 1000, 3000, 8000, 15000};

static Row measure(const std::shared_ptr<Module>& m, int idx, const std::string& name, const Buf& vox) {
    Row r; r.name = name; std::string err;
    auto mk = [&] { return Instance::create(m, idx, SR, "", err); };
    auto in = mk(); if (!in) { r.name += " (non chargé)"; return r; }
    r.latRep = in->latencySamples();
    { auto t = mk(); r.latMeas = measuredLatency(*t); }
    // voix
    auto y = run(*(mk()), vox, 144); const int L = r.latMeas > 0 ? r.latMeas : 0; const size_t a = (size_t)(0.5 * SR), b = vox.size() - (size_t)L - 8;
    for (float v : y) if (!std::isfinite(v)) r.finite = false;
    r.gainDb = db(rms(y, a + (size_t)L, b + (size_t)L)) - db(rms(vox, a, b));
    { double num = 0, den = 0; for (size_t i = a; i < b; ++i) { num += (double)vox[i] * y[i + (size_t)L]; den += (double)vox[i] * vox[i]; } const double g = num / std::max(den, 1e-30);   // meilleur gain scalaire
      double e = 0, s = 0; for (size_t i = a; i < b; ++i) { const double d = y[i + (size_t)L] - g * vox[i]; e += d * d; s += (double)y[i + (size_t)L] * y[i + (size_t)L]; } r.nullDb = 10.0 * std::log10(std::max(e, 1e-30) / std::max(s, 1e-30)); }
    { double s = 0; for (size_t i = a; i < y.size(); ++i) s += y[i]; r.dc = s / (double)(y.size() - a); }
    // distorsion + bruit à 1 kHz (−12 dBFS)
    { auto s = sine(1000, 0.25, 2.0); auto o = run(*(mk()), s, 144); r.thdDb = thdn(o, 1000, (size_t)(0.6 * SR), (size_t)(1.9 * SR)); }
    // réponse en fréquence (−20 dBFS)
    for (int k = 0; k < 6; ++k) { auto s = sine(kHz[k], 0.1, 1.5); auto o = run(*(mk()), s, 144); r.resp[k] = db(amplitudeAt(o, kHz[k], (size_t)(0.6 * SR), (size_t)(1.4 * SR))) - db(0.1); }
    // bruit ajouté sur du silence numérique
    { Buf z((size_t)(2 * SR), 0.f); auto o = run(*(mk()), z, 144); r.noiseDb = db(rms(o, (size_t)SR)); }
    // mêmes résultats quelle que soit la taille des blocs
    { auto y2 = run(*(mk()), vox, 480), y3 = run(*(mk()), vox, 4800); double d = 0; for (size_t i = 0; i < y.size(); ++i) d = std::max({d, (double)std::fabs(y[i] - y2[i]), (double)std::fabs(y[i] - y3[i])}); r.chunkDiff = d; }
    // coût CPU : blocs de 3 ms (144 images)
    { auto t = mk(); Buf blk(144); for (int w = 0; w < 200; ++w) { for (int i = 0; i < 144; ++i) blk[(size_t)i] = vox[(size_t)((w * 144 + i) % (int)vox.size())]; t->process(blk.data(), 144); }
      double sum = 0, mx = 0; const int N = 3000;
      for (int w = 0; w < N; ++w) { for (int i = 0; i < 144; ++i) blk[(size_t)i] = vox[(size_t)((w * 144 + i) % (int)vox.size())];
        const auto t0 = std::chrono::steady_clock::now(); t->process(blk.data(), 144); const double us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count(); sum += us; mx = std::max(mx, us); }
      r.cpuAvgUs = sum / N; r.cpuMaxUs = mx; }
    return r;
}

int main(int argc, char** argv) {
    const char* d = std::getenv("SORIQ_VST_DIR"); if (!d) { std::printf("SORIQ_VST_DIR manquant\n"); return 2; }
    const bool all = argc > 1 && std::strcmp(argv[1], "--all") == 0;
    const Buf vox = voice(4.0);
    std::printf("Voix synthétique : %.1f dBFS RMS, crête %.1f dBFS, 48 kHz, blocs de 144 images (3 ms)\n\n", db(rms(vox)), db(peakOf(vox)));
    std::vector<Row> rows; std::string err;
    auto addAll = [&](const std::string& file, const std::vector<std::string>& only) {
        auto m = Module::load(std::string(d) + "/" + file, err); if (!m) { std::printf("illisible : %s (%s)\n", file.c_str(), err.c_str()); return; }
        const auto fx = m->effects();
        for (size_t i = 0; i < fx.size(); ++i) { bool keep = all || only.empty(); for (const auto& o : only) if (fx[i].name == o) keep = true; if (keep) rows.push_back(measure(m, (int)i, fx[i].name, vox)); }
    };
    addAll("again-sample-accurate.vst3", {});
    addAll("mda-vst3.vst3", {"mda SpecMeter", "mda DeEsser", "mda Dynamics", "mda Limiter", "mda Loudness", "mda MultiBand", "mda Transient", "mda Dither", "mda Image", "mda Combo", "mda Ambience"});
    std::printf("%-18s %5s %5s %7s %8s %8s %8s %7s | %6s %6s %6s %6s %6s %6s | %6s %6s\n", "effet", "lat.", "mes.", "gain", "nullité", "THD+N", "silence", "DC", "100Hz", "500Hz", "1kHz", "3kHz", "8kHz", "15kHz", "CPU µs", "max µs");
    std::printf("%-18s %5s %5s %7s %8s %8s %8s %7s | %6s %6s %6s %6s %6s %6s | %6s %6s\n", "", "(éch)", "(éch)", "(dB)", "(dB)", "(dB)", "(dBFS)", "", "(dB)", "(dB)", "(dB)", "(dB)", "(dB)", "(dB)", "moy.", "");
    int bad = 0;
    for (const Row& r : rows) {
        std::printf("%-18s %5d %5d %+7.2f %8.1f %8.1f %8.1f %7.0e | %+6.2f %+6.2f %+6.2f %+6.2f %+6.2f %+6.2f | %6.1f %6.1f%s%s\n", r.name.c_str(), r.latRep, r.latMeas, r.gainDb, r.nullDb, r.thdDb, r.noiseDb, r.dc,
                    r.resp[0], r.resp[1], r.resp[2], r.resp[3], r.resp[4], r.resp[5], r.cpuAvgUs, r.cpuMaxUs, r.finite ? "" : "  NON FINI", r.chunkDiff > 1e-4 ? "  BLOCS≠" : "");
        if (!r.finite || r.cpuMaxUs > 1500) ++bad;
    }
    std::printf("\nChunk (144 / 480 / 4800 images) : écart maximal par effet : "); double mx = 0; for (const Row& r : rows) mx = std::max(mx, r.chunkDiff); std::printf("%.2e\n", mx);
    return bad ? 1 : 0;
}
