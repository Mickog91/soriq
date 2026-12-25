// Tests du changeur de voix (core/voicechange.hpp).
// g++ -std=c++17 -O2 -Wall -Wextra -I third_party/signalsmith/stretch/include -I third_party/signalsmith/linear/include -o /tmp/voicechange_tests tests/voicechange_tests.cpp
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <random>
#include <algorithm>
#include <vector>
#include "../core/voicechange.hpp"
using namespace soriq;

#include <new>
static long gAllocs = 0; static bool gCount = false;
void* operator new(std::size_t n) { if (gCount) ++gAllocs; void* p = std::malloc(n ? n : 1); if (!p) throw std::bad_alloc(); return p; }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
static int failures = 0;
#define CHECK(c) do{ if(!(c)){ std::printf("ÉCHEC ligne %d : %s\n",__LINE__,#c); ++failures; } }while(0)
static const float SR = 48000.f;
static const double kPiD = 3.14159265358979323846;

static std::vector<float> readWav(const char* path) {
    FILE* f = std::fopen(path, "rb"); std::vector<uint8_t> b; uint8_t t[4096]; std::size_t n;
    if (!f) return {};
    while ((n = std::fread(t, 1, sizeof t, f)) > 0) b.insert(b.end(), t, t + n);
    std::fclose(f);
    for (std::size_t i = 12; i + 8 <= b.size();) {
        uint32_t sz; std::memcpy(&sz, &b[i + 4], 4);
        if (!std::memcmp(&b[i], "data", 4)) { std::vector<float> o(sz / 2); for (std::size_t k = 0; k < o.size(); ++k) { int16_t v; std::memcpy(&v, &b[i + 8 + 2 * k], 2); o[k] = v / 32768.f; } return o; }
        i += 8 + sz + (sz & 1);
    }
    return {};
}
// f0 médiane par autocorrélation (fenêtres de 40 ms, 50..400 Hz, trames voisées seulement)
static double medianF0(const std::vector<float>& x, std::size_t from, std::size_t to) {
    std::vector<double> r; const int W = 1920;
    for (std::size_t s = from; s + W + 1000 < to; s += 480) {
        double e = 0; for (int i = 0; i < W; ++i) e += x[s + i] * x[s + i];
        if (std::sqrt(e / W) < 0.02) continue;
        double best = 0; int bl = 0;
        for (int l = 120; l <= 960; ++l) { double c = 0, e2 = 0; for (int i = 0; i < W; ++i) { c += x[s + i] * x[s + i + l]; e2 += x[s + i + l] * x[s + i + l]; } const double nc = c / std::sqrt(e * e2 + 1e-12); if (nc > best) { best = nc; bl = l; } }
        if (best > 0.6) r.push_back(48000.0 / bl);
    }
    if (r.empty()) return 0;
    std::sort(r.begin(), r.end());
    return r[r.size() / 2];
}
static double rms(const std::vector<float>& v, std::size_t a, std::size_t b) { double s = 0; for (std::size_t i = a; i < b; ++i) s += (double)v[i] * v[i]; return std::sqrt(s / (b - a)); }
template <class F> static void blocks(std::vector<float>& v, F&& f, std::size_t bs = 144) { for (std::size_t i = 0; i < v.size(); i += bs) f(v.data() + i, std::min(bs, v.size() - i)); }

static void testOffIsTransparent() {
    VoiceChanger vc; vc.init(SR);
    std::mt19937 rng(1); std::uniform_real_distribution<float> d(-0.3f, 0.3f); std::vector<float> in(48000); for (auto& s : in) s = d(rng);
    auto v = in; blocks(v, [&](float* x, std::size_t n) { vc.process(x, n, false, 6.f, 3.f); });
    CHECK(v == in);                                          // coupé : identique au bit près, donc aucun retard
    CHECK(!vc.running());
    VoiceChanger raw; auto w = in; blocks(w, [&](float* x, std::size_t n) { raw.process(x, n, true, 6.f, 3.f); }); CHECK(w == in);   // jamais initialisé : passe tel quel
    CHECK(vc.latencySamples() == 2400);                      // 50 ms
}

static void testPitchOnSpeech() {
    auto speech = readWav("tests/data/speech-flite.wav");
    CHECK(speech.size() > 100000);
    const double f0 = medianF0(speech, 0, speech.size());
    std::printf("  voix de test : f0 médiane %.1f Hz\n", f0);
    struct Preset { const char* name; float p, f; } presets[] = {{"femme (+6 / +3)", 6.f, 3.f}, {"homme grave (-4 / -1,5)", -4.f, -1.5f}, {"homme très grave (-8 / -3)", -8.f, -3.f}, {"neutre (0 / 0)", 0.f, 0.f}};
    for (const auto& pr : presets) {
        VoiceChanger vc; vc.init(SR);
        auto v = speech; v.resize(speech.size() + 6000, 0.f);
        blocks(v, [&](float* x, std::size_t n) { vc.process(x, n, true, pr.p, pr.f); });
        const std::size_t L = (std::size_t)vc.latencySamples();
        std::vector<float> o(v.begin() + L, v.begin() + L + speech.size());
        const double fo = medianF0(o, 24000, o.size()), expect = std::pow(2.0, pr.p / 12.0);
        const double lvl = 20 * std::log10(rms(o, 24000, o.size()) / rms(speech, 24000, speech.size()));
        std::printf("  %-28s f0 %.1f Hz (rapport %.3f, attendu %.3f), niveau %+.1f dB\n", pr.name, fo, fo / f0, expect, lvl);
        CHECK(std::fabs(fo / f0 - expect) < 0.04 * expect);  // hauteur à ±4 % (≈ 0,7 demi-ton)
        CHECK(lvl > -4.0 && lvl < 2.0);                      // niveau de voix conservé
    }
}

static void testSwitching() {
    // allumé puis coupé : fondu de 20 ms, le son retombe sur la voix directe SANS retard, plus aucun calcul ensuite
    auto speech = readWav("tests/data/speech-flite.wav");
    VoiceChanger vc; vc.init(SR);
    auto v = speech; std::vector<float> ref = speech;
    const std::size_t offAt = 96000;
    blocks(v, [&](float* x, std::size_t n) { const std::size_t pos = (std::size_t)(x - v.data()); vc.process(x, n, pos < offAt, 6.f, 3.f); });
    CHECK(!vc.running());
    for (std::size_t i = offAt + 1500; i < v.size(); ++i) { if (v[i] != ref[i]) { CHECK(false); break; } }       // après le fondu : voix d'origine exacte, au même instant
    // pas de claquement : le plus grand saut d'un échantillon à l'autre reste du même ordre que la voix elle-même
    double maxJump = 0, maxRef = 0; for (std::size_t i = 1; i < v.size(); ++i) { maxJump = std::max(maxJump, (double)std::fabs(v[i] - v[i - 1])); maxRef = std::max(maxRef, (double)std::fabs(ref[i] - ref[i - 1])); }
    std::printf("  plus grand saut entre deux échantillons : %.3f (voix d'origine : %.3f)\n", maxJump, maxRef);
    CHECK(maxJump < maxRef * 2.5 + 0.05);
    // rallumé : repart proprement (pas de vieux son), le début reste la voix directe le temps de la latence
    VoiceChanger v2; v2.init(SR); auto s2 = speech; s2.resize(48000);
    blocks(s2, [&](float* x, std::size_t n) { v2.process(x, n, true, -8.f, -3.f); });
    for (std::size_t i = 0; i < 1000; ++i) { CHECK(std::isfinite(s2[i])); if (!std::isfinite(s2[i])) break; }
    auto s3 = speech; s3.resize(48000);
    blocks(s3, [&](float* x, std::size_t n) { v2.process(x, n, false, -8.f, -3.f); });          // coupé
    auto s4 = speech; s4.resize(48000);
    blocks(s4, [&](float* x, std::size_t n) { v2.process(x, n, true, -8.f, -3.f); });           // rallumé
    bool same = true; for (std::size_t i = 0; i < 2000; ++i) if (std::fabs(s4[i] - speech[i]) > 1e-6f) same = false;
    CHECK(same);                                                                               // les 2000 premiers échantillons = voix directe (pas de queue de l'ancienne session)
}

static double brightness(const std::vector<float>& v, std::size_t a, std::size_t b) { double d = 0, e = 0; for (std::size_t i = a + 1; i < b; ++i) { const double dd = v[i] - v[i - 1]; d += dd * dd; e += (double)v[i] * v[i]; } return std::sqrt(d / std::max(e, 1e-12)); }
static std::vector<float> runVoice(std::vector<float> v, float p, float f) { VoiceChanger vc; vc.init(SR); blocks(v, [&](float* x, std::size_t n) { vc.process(x, n, true, p, f); }); return v; }

static void testFormantAndBounds() {
    auto speech = readWav("tests/data/speech-flite.wav"); speech.resize(speech.size() + 6000, 0.f);
    // le timbre (formants) se règle SÉPARÉMENT de la hauteur : à hauteur égale, +4 = plus clair, -4 = plus sombre
    const double bUp = brightness(runVoice(speech, 0.f, 4.f), 24000, 96000), bMid = brightness(runVoice(speech, 0.f, 0.f), 24000, 96000), bDn = brightness(runVoice(speech, 0.f, -4.f), 24000, 96000);
    std::printf("  clarté du timbre à hauteur égale : formants -4 = %.3f, 0 = %.3f, +4 = %.3f\n", bDn, bMid, bUp);
    CHECK(bUp > bMid * 1.1 && bDn < bMid * 0.9);
    const double fA = medianF0(runVoice(speech, 0.f, 4.f), 24000, 96000), fB = medianF0(runVoice(speech, 0.f, -4.f), 24000, 96000);
    CHECK(std::fabs(fA / fB - 1.0) < 0.04);                                                    // et la hauteur, elle, ne bouge pas avec le timbre
    // valeurs absurdes = bornes (12 / 6), résultat identique au bit près
    CHECK(runVoice(speech, 999.f, -999.f) == runVoice(speech, 12.f, -6.f));
    CHECK(runVoice(speech, -999.f, 999.f) == runVoice(speech, -12.f, 6.f));
}

static void testCrossfadeAndIdleCost() {
    // une note continue : l'allumage et l'extinction ne doivent pas faire de saut (fondu de 20 ms)
    std::vector<float> tone(192000); for (std::size_t i = 0; i < tone.size(); ++i) tone[i] = 0.3f * std::sin(2 * kPiD * 230.0 * i / 48000.0);
    VoiceChanger vc; vc.init(SR); auto v = tone;
    blocks(v, [&](float* x, std::size_t n) { const std::size_t pos = (std::size_t)(x - v.data()); vc.process(x, n, pos >= 48000 && pos < 144000, 0.f, 0.f); });
    double maxJump = 0; for (std::size_t i = 1; i < v.size(); ++i) maxJump = std::max(maxJump, (double)std::fabs(v[i] - v[i - 1]));
    std::printf("  note continue : plus grand saut entre deux échantillons = %.4f (la note seule : %.4f)\n", maxJump, 2 * kPiD * 230.0 / 48000.0 * 0.3);
    CHECK(maxJump < 0.03);
    // coupé et au repos = aucun calcul
    std::vector<float> a(480000, 0.1f), b = a;
    VoiceChanger on; on.init(SR); auto t0 = std::chrono::steady_clock::now(); blocks(a, [&](float* x, std::size_t n) { on.process(x, n, true, 6.f, 3.f); });
    const double msOn = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    VoiceChanger off; off.init(SR); auto t1 = std::chrono::steady_clock::now(); blocks(b, [&](float* x, std::size_t n) { off.process(x, n, false, 6.f, 3.f); });
    const double msOff = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t1).count();
    std::printf("  10 s de son : allumé %.1f ms, coupé %.1f ms\n", msOn, msOff); CHECK(msOff < msOn * 0.1);
}

static void testNoAllocationInAudioThread() {
    // règle du fil audio : pas d'allocation (le système peut se bloquer un instant dessus) une fois le changeur initialisé
    auto speech = readWav("tests/data/speech-flite.wav"); VoiceChanger vc; vc.init(SR);
    auto warm = speech; warm.resize(24000); blocks(warm, [&](float* x, std::size_t n) { vc.process(x, n, true, 6.f, 3.f); });
    gAllocs = 0; gCount = true;
    auto v = speech;                                                   // (la copie ci-dessus est comptée à part : on remet le compteur après)
    gAllocs = 0;
    blocks(v, [&](float* x, std::size_t n) { vc.process(x, n, true, 6.f, 3.f); });
    blocks(v, [&](float* x, std::size_t n) { vc.process(x, n, true, -8.f, -3.f); });          // changement de réglage en cours de route
    blocks(v, [&](float* x, std::size_t n) { vc.process(x, n, false, -8.f, -3.f); });         // extinction
    blocks(v, [&](float* x, std::size_t n) { vc.process(x, n, true, 6.f, 3.f); });            // rallumage (reset)
    gCount = false;
    std::printf("  allocations dans process() : %ld\n", gAllocs);
    CHECK(gAllocs == 0);
}

static void testBlockSizeIndependence() {
    // le casque travaille avec de très petits blocs (quelques ms), le stream avec de plus gros : le résultat ne doit pas en dépendre
    auto speech = readWav("tests/data/speech-flite.wav"); speech.resize(48000);
    auto run = [&](std::size_t bs) { auto v = speech; VoiceChanger vc; vc.init(SR); blocks(v, [&](float* x, std::size_t n) { vc.process(x, n, true, -8.f, -3.f); }, bs); return v; };
    auto a = run(4800), b = run(48), c = run(1), d = run(144);
    double mb = 0, mc = 0, md = 0; for (std::size_t i = 0; i < a.size(); ++i) { mb = std::max(mb, (double)std::fabs(a[i] - b[i])); mc = std::max(mc, (double)std::fabs(a[i] - c[i])); md = std::max(md, (double)std::fabs(a[i] - d[i])); }
    std::printf("  écart max selon la taille des blocs : 48 -> %.2e, 1 -> %.2e, 144 -> %.2e\n", mb, mc, md);
    CHECK(mb < 1e-4 && mc < 1e-4 && md < 1e-4);
    double e = 0; for (std::size_t i = 24000; i < 48000; ++i) e += std::fabs(b[i]); CHECK(e > 1.0);                // et il y a bien du son
}

static void testRobustness() {
    VoiceChanger vc; vc.init(SR);
    std::vector<float> loud(240000); for (std::size_t i = 0; i < loud.size(); ++i) loud[i] = (i / 24) % 2 ? 1.f : -1.f;
    blocks(loud, [&](float* x, std::size_t n) { vc.process(x, n, true, 12.f, 6.f); });
    for (float s : loud) CHECK(std::isfinite(s));
    std::vector<float> sil(240000, 0.f); blocks(sil, [&](float* x, std::size_t n) { vc.process(x, n, true, -12.f, -6.f); });
    double pk = 0; for (std::size_t i = 100000; i < sil.size(); ++i) pk = std::max(pk, (double)std::fabs(sil[i])); CHECK(pk < 1e-3);   // le silence reste silence (pas de souffle)
    std::vector<float> a(100, 0.5f); vc.process(a.data(), 100, true, 999.f, -999.f); for (float s : a) CHECK(std::isfinite(s));      // réglages absurdes : bornés
    for (std::size_t bs : {1u, 7u, 480u, 4800u, 9999u}) { VoiceChanger q; q.init(SR); std::vector<float> z(60000, 0.1f); blocks(z, [&](float* x, std::size_t n) { q.process(x, n, true, 3.f, 0.f); }, bs); for (float s : z) CHECK(std::isfinite(s)); }
    // coût
    auto sp = readWav("tests/data/speech-flite.wav"); VoiceChanger c; c.init(SR);
    auto t0 = std::chrono::steady_clock::now(); blocks(sp, [&](float* x, std::size_t n) { c.process(x, n, true, 6.f, 3.f); });
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count(), sec = sp.size() / 48000.0;
    std::printf("  coût : %.1f ms de calcul pour %.1f s de voix (%.2f %% d'un cœur)\n", ms, sec, ms / (sec * 10.0)); CHECK(ms < sec * 1000 * 0.1);
}

int main() {
    std::printf("Changeur de voix : transparence coupé, hauteur mesurée, fondus, robustesse\n");
    testOffIsTransparent(); testPitchOnSpeech(); testFormantAndBounds(); testSwitching(); testCrossfadeAndIdleCost(); testNoAllocationInAudioThread(); testBlockSizeIndependence(); testRobustness();
    if (failures) { std::printf("%d ÉCHEC(S)\n", failures); return 1; }
    std::printf("Tous les tests du changeur de voix passent.\n"); return 0;
}
