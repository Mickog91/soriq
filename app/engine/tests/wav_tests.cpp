// Tests du lecteur WAV et du rééchantillonnage.  g++ -std=c++17 -O2 -Wall -Wextra -o wav_tests tests/wav_tests.cpp && ./wav_tests
#include <cstdio>
#include <functional>
#include "../core/wav.hpp"
using namespace soriq;

static int failures = 0;
#define CHECK(c) do{ if(!(c)){ std::printf("ÉCHEC ligne %d : %s\n",__LINE__,#c); ++failures; } }while(0)
#define NEAR(a,b,tol) do{ const double _a=(a), _b=(b); if(!(std::fabs(_a-_b) <= (tol))){ std::printf("ÉCHEC ligne %d : %s = %.5f, attendu %.5f ± %.5f\n",__LINE__,#a,_a,_b,(double)(tol)); ++failures; } }while(0)

using Bytes = std::vector<std::uint8_t>;
static void put32(Bytes& b, std::uint32_t v) { for (int i = 0; i < 4; ++i) b.push_back((v >> (8 * i)) & 255); }
static void put16(Bytes& b, std::uint16_t v) { b.push_back(v & 255); b.push_back(v >> 8); }
static void putTag(Bytes& b, const char* t) { for (int i = 0; i < 4; ++i) b.push_back((std::uint8_t)t[i]); }

// Fabrique un WAV : `body` écrit les octets du bloc data. extensible = en-tête WAVE_FORMAT_EXTENSIBLE.
static Bytes makeWav(int tag, int bits, int ch, int rate, const Bytes& samples, bool extensible = false, bool listBefore = false, bool oddChunk = false) {
    Bytes fmt;
    put16(fmt, extensible ? 0xFFFE : tag); put16(fmt, ch); put32(fmt, rate); put32(fmt, rate * ch * bits / 8); put16(fmt, ch * bits / 8); put16(fmt, bits);
    if (extensible) { put16(fmt, 22); put16(fmt, bits); put32(fmt, 0); put16(fmt, tag); for (int i = 0; i < 14; ++i) fmt.push_back(0); }
    Bytes b; putTag(b, "RIFF"); put32(b, 0); putTag(b, "WAVE");
    if (listBefore) { putTag(b, "LIST"); put32(b, oddChunk ? 5 : 4); for (int i = 0; i < (oddChunk ? 5 : 4); ++i) b.push_back('x'); if (oddChunk) b.push_back(0); }   // un bloc impair est suivi d'un octet de remplissage
    putTag(b, "fmt "); put32(b, (std::uint32_t)fmt.size()); b.insert(b.end(), fmt.begin(), fmt.end());
    putTag(b, "data"); put32(b, (std::uint32_t)samples.size()); b.insert(b.end(), samples.begin(), samples.end());
    const std::uint32_t total = (std::uint32_t)b.size() - 8; for (int i = 0; i < 4; ++i) b[4 + i] = (total >> (8 * i)) & 255;
    return b;
}
static Bytes pcm16(const std::vector<int>& v) { Bytes b; for (int s : v) put16(b, (std::uint16_t)(std::int16_t)s); return b; }

// lecture sûre : un fichier refusé donne 0 au lieu de faire planter le test
static double at(const WavResult& r, std::size_t i) { return i < r.mono.size() ? r.mono[i] : 0.0; }

static void testFormats() {
    { auto r = parseWav(makeWav(1, 16, 1, 48000, pcm16({0, 16384, -16384, 32767, -32768})).data(), 0); CHECK(!r.ok); }       // taille nulle
    Bytes w16 = makeWav(1, 16, 1, 48000, pcm16({0, 16384, -16384, -32768}));
    auto r = parseWav(w16.data(), w16.size()); CHECK(r.ok && r.mono.size() == 4 && r.sampleRate == 48000 && r.channels == 1 && r.bits == 16);
    NEAR(at(r, 1), 0.5, 1e-6); NEAR(at(r, 2), -0.5, 1e-6); NEAR(at(r, 3), -1.0, 1e-6);
    { Bytes b8 = makeWav(1, 8, 1, 48000, {128, 255, 0}); auto q = parseWav(b8.data(), b8.size()); CHECK(q.ok); NEAR(at(q, 0), 0.0, 1e-6); NEAR(at(q, 1), 127.0 / 128, 1e-6); NEAR(at(q, 2), -1.0, 1e-6); }
    { Bytes s; for (int v : {0x400000, -0x400000, 0x7FFFFF}) { s.push_back(v & 255); s.push_back((v >> 8) & 255); s.push_back((v >> 16) & 255); }
      Bytes b24 = makeWav(1, 24, 1, 48000, s); auto q = parseWav(b24.data(), b24.size()); CHECK(q.ok); NEAR(at(q, 0), 0.5, 1e-6); NEAR(at(q, 1), -0.5, 1e-6); NEAR(at(q, 2), 1.0, 1e-5); }
    { Bytes s; put32(s, 0x40000000u); put32(s, 0xC0000000u); Bytes b32 = makeWav(1, 32, 1, 48000, s); auto q = parseWav(b32.data(), b32.size()); CHECK(q.ok); NEAR(at(q, 0), 0.5, 1e-6); NEAR(at(q, 1), -0.5, 1e-6); }
    { Bytes s; float f[3] = {0.25f, -0.75f, 1.5f}; for (float x : f) { std::uint32_t u; std::memcpy(&u, &x, 4); put32(s, u); }
      Bytes bf = makeWav(3, 32, 1, 48000, s); auto q = parseWav(bf.data(), bf.size()); CHECK(q.ok && q.isFloat); NEAR(at(q, 1), -0.75, 1e-7); NEAR(at(q, 2), 1.5, 1e-7); }
    { Bytes s; double f[2] = {0.125, -0.5}; for (double x : f) { std::uint64_t u; std::memcpy(&u, &x, 8); put32(s, (std::uint32_t)u); put32(s, (std::uint32_t)(u >> 32)); }
      Bytes bd = makeWav(3, 64, 1, 48000, s); auto q = parseWav(bd.data(), bd.size()); CHECK(q.ok); NEAR(at(q, 0), 0.125, 1e-7); NEAR(at(q, 1), -0.5, 1e-7); }
    // stéréo : moyenne des deux canaux
    { Bytes b = makeWav(1, 16, 2, 48000, pcm16({16384, -16384, 32767, 0})); auto q = parseWav(b.data(), b.size()); CHECK(q.ok && q.mono.size() == 2 && q.channels == 2); NEAR(at(q, 0), 0.0, 1e-6); NEAR(at(q, 1), 0.49998, 1e-4); }
    // en-tête « extensible », bloc LIST avant les données, bloc de taille impaire (remplissage d'un octet)
    { Bytes b = makeWav(1, 16, 1, 44100, pcm16({1000, 2000}), true, true, true); auto q = parseWav(b.data(), b.size()); CHECK(q.ok && q.mono.size() == 2 && q.sampleRate == 44100); NEAR(at(q, 1), 2000 / 32768.0, 1e-6); }
    // taille annoncée plus grande que le fichier (fichier coupé / flux) : on lit ce qui existe
    { Bytes b = makeWav(1, 16, 1, 48000, pcm16({100, 200, 300})); for (int i = 0; i < 4; ++i) b[b.size() - 6 - 4 + i] = 0xFF; auto q = parseWav(b.data(), b.size()); CHECK(q.ok && q.mono.size() == 3); }
    // nombre d'octets non multiple d'une image : l'image incomplète est ignorée
    { Bytes b = makeWav(1, 16, 1, 48000, {1, 0, 2, 0, 3}); auto q = parseWav(b.data(), b.size()); CHECK(q.ok && q.mono.size() == 2); }
    // valeurs flottantes folles (NaN) : ramenées à zéro
    { Bytes s; put32(s, 0x7FC00000u); put32(s, 0x3F000000u); Bytes b = makeWav(3, 32, 1, 48000, s); auto q = parseWav(b.data(), b.size()); CHECK(q.ok && at(q, 0) == 0.f); NEAR(at(q, 1), 0.5, 1e-7); }
}

static void testRejects() {
    auto bad = [](const Bytes& b) { return !parseWav(b.data(), b.size()).ok; };
    CHECK(bad({}));
    CHECK(bad({'R', 'I', 'F', 'F'}));
    { Bytes b = makeWav(1, 16, 1, 48000, pcm16({1, 2})); b[0] = 'X'; CHECK(bad(b)); }                          // pas RIFF
    { Bytes b = makeWav(1, 16, 1, 48000, pcm16({1, 2})); b[8] = 'X'; CHECK(bad(b)); }                          // pas WAVE
    CHECK(bad(makeWav(1, 16, 0, 48000, pcm16({1, 2}))));                                                         // 0 canal
    CHECK(bad(makeWav(1, 16, 9, 48000, pcm16(std::vector<int>(18, 1)))));                                        // 9 canaux
    CHECK(bad(makeWav(1, 16, 1, 100, pcm16({1, 2}))));                                                           // 100 Hz
    CHECK(bad(makeWav(1, 16, 1, 999999, pcm16({1, 2}))));
    CHECK(bad(makeWav(85, 16, 1, 48000, pcm16({1, 2}))));                                                        // MP3 dans un WAV : refusé
    CHECK(bad(makeWav(1, 12, 1, 48000, pcm16({1, 2}))));                                                         // 12 bits
    CHECK(bad(makeWav(3, 16, 1, 48000, pcm16({1, 2}))));                                                         // flottant 16 bits
    CHECK(bad(makeWav(1, 16, 1, 48000, {})));                                                                    // aucun échantillon
    { Bytes b = makeWav(1, 16, 1, 48000, pcm16({1, 2})); b.resize(30); CHECK(bad(b)); }                         // coupé dans le bloc fmt
    { Bytes b; putTag(b, "RIFF"); put32(b, 4); putTag(b, "WAVE"); CHECK(bad(b)); }                               // rien du tout
    { Bytes b = makeWav(1, 16, 1, 48000, pcm16({1, 2})); b[20] = 1; b[32] = 6; CHECK(bad(b)); }                  // bloc fmt incohérent (align 6)
    // trop long : 5 minutes + 1 image, annoncé sans fabriquer 28 Mo de fichier : on triche sur la taille du bloc data
    { Bytes b = makeWav(1, 8, 1, 8000, Bytes(8000 * 301, 128)); auto q = parseWav(b.data(), b.size()); CHECK(!q.ok); }
    // messages lisibles
    { Bytes b = makeWav(85, 16, 1, 48000, pcm16({1, 2})); auto q = parseWav(b.data(), b.size()); CHECK(q.error.find("MP3") != std::string::npos); }
    // jamais de plantage sur des octets au hasard : 20 000 fichiers mutés
    { Bytes base = makeWav(1, 16, 2, 44100, pcm16({1, 2, 3, 4, 5, 6, 7, 8})); unsigned seed = 7;
      for (int k = 0; k < 20000; ++k) { Bytes m = base; for (int t = 0; t < 1 + (int)(seed % 4); ++t) { seed = seed * 1103515245u + 12345u; m[(seed >> 8) % m.size()] = (std::uint8_t)(seed >> 16); }
        seed = seed * 1103515245u + 12345u; if (seed % 5 == 0) m.resize((seed >> 8) % m.size());
        auto q = parseWav(m.data(), m.size()); if (q.ok) for (float v : q.mono) if (!std::isfinite(v)) { CHECK(false); break; } } }
}

static std::vector<float> sine(double hz, int rate, std::size_t n, double amp = 0.5) { std::vector<float> v(n); for (std::size_t i = 0; i < n; ++i) v[i] = (float)(amp * std::sin(2 * 3.14159265358979 * hz * i / rate)); return v; }
static double rms(const std::vector<float>& v, std::size_t a, std::size_t b) { double s = 0; for (std::size_t i = a; i < b; ++i) s += (double)v[i] * v[i]; return std::sqrt(s / (b - a)); }

static void testResample() {
    // 44,1 kHz -> 48 kHz : même durée, même niveau, même fréquence
    auto in = sine(1000, 44100, 44100);
    auto out = resampleMono(in, 44100, 48000);
    CHECK(out.size() == 48000);
    NEAR(rms(out, 4000, 44000), 0.5 / std::sqrt(2.0), 0.003);
    std::size_t crossings = 0; for (std::size_t i = 4001; i < 44000; ++i) if (out[i - 1] < 0 && out[i] >= 0) ++crossings;
    NEAR((double)crossings, 1000.0 * 40000 / 48000, 1.5);                                   // 1 kHz : ≈ 833 passages en 40 000 images
    // erreur par rapport au vrai sinus de 1 kHz à 48 kHz
    { double e = 0; for (std::size_t i = 4000; i < 44000; ++i) e = std::max(e, (double)std::fabs(out[i] - 0.5 * std::sin(2 * 3.14159265358979 * 1000 * i / 48000))); CHECK(e < 0.002); }
    // 96 kHz -> 48 kHz : un son à 30 kHz (inaudible, n'existe plus à 48 kHz) doit être éliminé, pas replié à 18 kHz
    auto hi = sine(30000, 96000, 96000); auto hiOut = resampleMono(hi, 96000, 48000);
    CHECK(hiOut.size() == 48000); CHECK(rms(hiOut, 4000, 44000) < 0.5 / std::sqrt(2.0) * 0.003);   // au moins -50 dB
    // ... et un 5 kHz audible traverse intact
    auto mid = sine(5000, 96000, 96000); auto midOut = resampleMono(mid, 96000, 48000); NEAR(rms(midOut, 4000, 44000), 0.5 / std::sqrt(2.0), 0.003);
    // 8 kHz -> 48 kHz (×6)
    auto lo = sine(500, 8000, 8000); auto loOut = resampleMono(lo, 8000, 48000); CHECK(loOut.size() == 48000); NEAR(rms(loOut, 4000, 44000), 0.5 / std::sqrt(2.0), 0.004);
    // continu (DC) : niveau inchangé
    std::vector<float> dc(10000, 0.3f); auto dcOut = resampleMono(dc, 44100, 48000); NEAR(dcOut[5000], 0.3, 1e-4);
    // cas limites
    CHECK(resampleMono({}, 44100, 48000).empty());
    CHECK(resampleMono(dc, 48000, 48000) == dc);
    auto tiny = resampleMono({0.5f}, 44100, 48000); CHECK(tiny.size() == 1);
    CHECK(resampleMono(std::vector<float>(3, 1.f), 0, 48000).empty());
    // pas de NaN
    for (float v : out) if (!std::isfinite(v)) { CHECK(false); break; }
}

static void testLoad() {
    // WAV 44,1 kHz stéréo de 1 s, chargé tout du long : mono, 48 kHz, 1 s
    std::vector<int> st; for (int i = 0; i < 44100; ++i) { int v = (int)(16000 * std::sin(2 * 3.14159265358979 * 440 * i / 44100)); st.push_back(v); st.push_back(v); }
    Bytes b = makeWav(1, 16, 2, 44100, pcm16(st)); auto r = loadWavMono48k(b.data(), b.size());
    CHECK(r.ok && r.mono.size() == 48000 && r.sampleRate == 44100);
    NEAR(rms(r.mono, 4000, 44000), 16000.0 / 32768 / std::sqrt(2.0), 0.003);
    // fichier à 48 kHz : passe tel quel
    Bytes c = makeWav(1, 16, 1, 48000, pcm16({1000, 2000, 3000})); auto r2 = loadWavMono48k(c.data(), c.size()); CHECK(r2.ok && r2.mono.size() == 3);
    // erreurs transmises
    Bytes junk = {1, 2, 3}; auto r3 = loadWavMono48k(junk.data(), junk.size()); CHECK(!r3.ok && !r3.error.empty());
}

int main() {
    testFormats(); testRejects(); testResample(); testLoad();
    if (failures) { std::printf("%d échec(s)\n", failures); return 1; }
    std::printf("Tous les tests WAV passent.\n");
    return 0;
}
