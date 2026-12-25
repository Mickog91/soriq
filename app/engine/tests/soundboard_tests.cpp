// Tests du soundboard.  g++ -std=c++17 -O2 -Wall -Wextra -o soundboard_tests tests/soundboard_tests.cpp && ./soundboard_tests
#include <cstdio>
#include <cstdlib>
#include <random>
#include "../core/soundboard.hpp"
using namespace soriq;

static int failures = 0;
#define CHECK(c) do{ if(!(c)){ std::printf("ÉCHEC ligne %d : %s\n",__LINE__,#c); ++failures; } }while(0)
#define NEAR(a,b,tol) do{ const double _a=(a), _b=(b); if(!(std::fabs(_a-_b) <= (tol))){ std::printf("ÉCHEC ligne %d : %s = %.5f, attendu %.5f ± %.5f\n",__LINE__,#a,_a,_b,(double)(tol)); ++failures; } }while(0)

static std::vector<float> constant(float v, std::size_t n) { return std::vector<float>(n, v); }
static std::vector<float> sine(double hz, std::size_t n, double amp = 0.5) { std::vector<float> v(n); for (std::size_t i = 0; i < n; ++i) v[i] = (float)(amp * std::sin(2 * 3.14159265358979 * hz * i / 48000)); return v; }

// Un soundboard prêt à l'emploi, envois à 0 dB et réglés (le lissage de 5 ms a fini de converger).
struct Rig {
    Soundboard sb; SoundboardPath head, stream;
    Rig() { sb.sends.headDb = 0.f; sb.sends.streamDb = 0.f; }
    void start() { head = sb.makePath(); stream = sb.makePath(); settle(); }
    void settle() { std::vector<float> o(4800, 0.f); sb.renderStrip(head, true, o.data(), 4800); sb.renderStrip(stream, false, o.data(), 4800); }
    std::vector<float> run(bool isHead, std::size_t total, std::size_t block = 144) {
        std::vector<float> out(total, 0.f);
        for (std::size_t i = 0; i < total; i += block) sb.renderStrip(isHead ? head : stream, isHead, out.data() + i, std::min(block, total - i));
        return out;
    }
};
static double peakOf(const std::vector<float>& v, std::size_t a, std::size_t b) { double p = 0; for (std::size_t i = a; i < b && i < v.size(); ++i) p = std::max(p, (double)std::fabs(v[i])); return p; }
static double maxStep(const std::vector<float>& v, std::size_t a, std::size_t b) { double m = 0; for (std::size_t i = std::max<std::size_t>(a, 1); i < b && i < v.size(); ++i) m = std::max(m, (double)std::fabs(v[i] - v[i - 1])); return m; }

static void testBasics() {
    Rig r; CHECK(r.sb.add("vide", {}) == -1);
    CHECK(r.sb.add("a", constant(0.5f, 48000)) == 0 && r.sb.size() == 1);
    r.start();
    auto silent = r.run(true, 1440); CHECK(peakOf(silent, 0, 1440) == 0.0);                        // rien tant qu'on n'a pas lancé
    CHECK(!r.sb.pad(0).playing());
    r.sb.play(0);
    auto o = r.run(true, 4800);
    CHECK(o[0] > 0.f && o[0] < 0.1f);                                                             // démarre dès le tout premier échantillon du bloc suivant, en fondu de 1 ms
    NEAR(o[48], 0.5, 0.01); NEAR(o[2000], 0.5, 1e-4);
    CHECK(r.sb.pad(0).playing());
    r.sb.play(99); r.sb.stop(99);                                                                 // numéro inconnu : ignoré
    // 64 pads au maximum
    Rig big; for (int i = 0; i < 64; ++i) CHECK(big.sb.add("p", constant(0.1f, 10)) == i); CHECK(big.sb.add("trop", constant(0.1f, 10)) == -1);
}

static void testEndAndTail() {
    Rig r; r.sb.add("court", constant(0.8f, 1000)); r.start();
    r.sb.play(0); auto o = r.run(true, 4800);
    CHECK(peakOf(o, 1000, 4800) == 0.0);                                                          // plus rien après la fin
    CHECK(!r.sb.pad(0).playing());
    CHECK(std::fabs(o[999]) < 0.05f);                                                             // fin adoucie (2 ms), pas de coupure sèche
    NEAR(o[500], 0.8, 1e-4);
    CHECK(maxStep(o, 0, 4800) < 0.1);
    r.sb.play(0); auto o2 = r.run(true, 4800); NEAR(o2[500], 0.8, 1e-4);                           // on peut le rejouer
}

static void testStop() {
    Rig r; r.sb.add("long", constant(0.5f, 96000)); r.start();
    r.sb.play(0); r.run(true, 4800);
    r.sb.stop(0); auto o = r.run(true, 4800);
    CHECK(maxStep(o, 0, 4800) < 0.01);                                                            // fondu progressif, pas de saut
    CHECK(peakOf(o, 288, 4800) == 0.0);                                                           // éteint après 5 ms (240 images) + un bloc
    CHECK(!r.sb.pad(0).playing());
    // arrêt de tout
    Rig s; s.sb.add("a", constant(0.3f, 96000)); s.sb.add("b", constant(0.3f, 96000)); s.start();
    s.sb.play(0); s.sb.play(1); s.run(true, 4800); s.sb.stopAll(); auto q = s.run(true, 4800); CHECK(peakOf(q, 288, 4800) == 0.0);
    // « lancer puis arrêter » dans le même bloc : seule la dernière commande compte, le pad ne démarre pas
    Rig t; t.sb.add("a", constant(0.5f, 9600)); t.start(); t.sb.play(0); t.sb.stop(0); CHECK(peakOf(t.run(true, 4800), 0, 4800) == 0.0);
    // « arrêter puis lancer » dans le même bloc : il joue
    Rig u; u.sb.add("a", constant(0.5f, 96000)); u.start(); u.sb.play(0); u.run(true, 480); u.sb.stop(0); u.sb.play(0); auto w = u.run(true, 9600); NEAR(w[9000], 0.5, 1e-3);
}

static void testRestart() {
    Rig r; r.sb.add("sin", sine(440, 96000)); r.start();
    r.sb.play(0); r.run(true, 4801);
    r.sb.play(0);                                                                                  // relancer en cours de lecture
    auto o = r.run(true, 9600);
    CHECK(maxStep(o, 0, 9600) < 0.06);                                                             // la pente maximale d'un sinus de 440 Hz à 0,5 est 0,03 : aucun saut
    CHECK(peakOf(o, 288, 9600) > 0.45);                                                            // il repart bien
    CHECK(peakOf(o, 215, 250) < 0.1);                                                              // creux au moment du redémarrage
    CHECK(std::fabs(o[9000] - 0.5 * std::sin(2 * 3.14159265358979 * 440 * (9000 - 240) / 48000)) < 0.05);   // repart du DÉBUT du son (décalé du fondu)
}

static void testLoop() {
    Rig r; r.sb.add("boucle", sine(1000, 480)); r.sb.pad(0).loop = true; r.start();
    r.sb.play(0); auto o = r.run(true, 48000);
    CHECK(r.sb.pad(0).playing()); CHECK(peakOf(o, 40000, 48000) > 0.45);
    CHECK(maxStep(o, 100, 48000) < 0.14);                                                          // raccord de la boucle sans saut (480 images = 10 périodes exactes)
    r.sb.pad(0).loop = false; auto q = r.run(true, 4800);
    CHECK(!r.sb.pad(0).playing()); CHECK(peakOf(q, 960, 4800) == 0.0);                             // à la fin du tour en cours, il s'arrête
}

static void testGainsAndSends() {
    Rig r; r.sb.add("a", constant(0.5f, 96000)); r.start();
    r.sb.pad(0).gainDb = -6.f; r.sb.play(0); auto o = r.run(true, 14400);
    NEAR(o[14000], 0.5 * std::pow(10.0, -6.0 / 20), 0.002);                                       // gain du pad
    // casque -20 dB, stream 0 dB : indépendants
    Rig s; s.sb.add("a", constant(0.5f, 96000)); s.start(); s.sb.sends.headDb = -20.f; s.sb.sends.streamDb = 0.f; s.settle(); s.sb.play(0);
    auto h = s.run(true, 9600), st = s.run(false, 9600);
    NEAR(h[9000], 0.05, 0.002); NEAR(st[9000], 0.5, 0.002);
    // muet casque : le casque se tait, le stream continue
    s.sb.sends.headMute = true; auto h2 = s.run(true, 9600), st2 = s.run(false, 9600);
    CHECK(peakOf(h2, 2400, 9600) < 1e-3);                                                        // muet : -60 dB ou mieux après 50 ms NEAR(st2[9000], 0.5, 0.002);
    // destination du pad : pas dans le casque, mais le stream l'a ; le pad avance quand même (même durée dans les deux chemins)
    Rig d; d.sb.add("a", constant(0.5f, 24000)); d.start(); d.sb.pad(0).toHead = false; d.sb.play(0);
    auto dh = d.run(true, 4800), ds = d.run(false, 4800);
    CHECK(peakOf(dh, 480, 4800) == 0.0); NEAR(ds[3000], 0.5, 0.002);
    auto dh2 = d.run(true, 24000), ds2 = d.run(false, 24000);
    CHECK(!d.sb.pad(0).playing());                                                                 // les deux chemins ont fini ensemble
    (void)dh2; (void)ds2;
    // couper la destination en cours de route : fondu de 5 ms, puis la remettre : le son est de nouveau là, au bon endroit
    Rig e; e.sb.add("sin", sine(300, 96000)); e.start(); e.sb.play(0); e.run(true, 4800);
    e.sb.pad(0).toHead = false; auto m = e.run(true, 2400); CHECK(maxStep(m, 0, 2400) < 0.05); CHECK(peakOf(m, 288, 2400) == 0.0);
    e.sb.pad(0).toHead = true; auto b = e.run(true, 2400); CHECK(peakOf(b, 288, 2400) > 0.4); CHECK(maxStep(b, 0, 2400) < 0.05);
}

static void testPolyphonyAndMeter() {
    Rig r; r.sb.add("a", constant(0.2f, 48000)); r.sb.add("b", constant(0.3f, 48000)); r.start();
    r.sb.play(0); r.sb.play(1); auto o = r.run(true, 9600);
    NEAR(o[9000], 0.5, 1e-3);                                                                      // les pads s'additionnent
    CHECK(r.sb.peak() > 0.45);
    r.sb.stopAll(); r.run(true, 14400); r.run(false, 14400); CHECK(r.sb.peak() < 0.001);                // la jauge redescend quand le son s'arrête
    // sans aucun pad : rien ne casse
    Rig n; n.start(); std::vector<float> x(100, 0.25f); n.sb.renderStrip(n.head, true, x.data(), 100); CHECK(x[50] == 0.25f);
}

// Les deux chemins tournent avec des tailles de bloc différentes (casque 144, stream 128) : le même son, la même durée.
static void testClocks() {
    Rig r; r.sb.add("a", sine(500, 24000)); r.start(); r.sb.play(0);
    auto h = r.run(true, 30000, 144), s = r.run(false, 30000, 128);
    std::size_t endH = 0, endS = 0; for (std::size_t i = 0; i < 30000; ++i) { if (std::fabs(h[i]) > 1e-4f) endH = i; if (std::fabs(s[i]) > 1e-4f) endS = i; }
    CHECK(std::llabs((long long)endH - (long long)endS) < 150);
    NEAR((double)endH, 24000.0, 200.0);
}

// Charge brutale : commandes, gains et tailles de blocs au hasard pendant 5 minutes simulées. Ni NaN, ni explosion.
static void testFuzz() {
    Rig r; for (int i = 0; i < 8; ++i) r.sb.add("p", sine(100 + 70 * i, 3000 + 5000 * i, 0.9)); r.start();
    std::mt19937 rng(11); std::size_t total = 0; bool ok = true;
    while (total < 48000 * 300) {
        const int block = 1 + (int)(rng() % 500); std::vector<float> o(block, 0.f); const bool head = rng() & 1;
        if (rng() % 7 == 0) { const std::size_t id = rng() % 8; const int act = rng() % 6;
            if (act == 0) r.sb.play(id); else if (act == 1) r.sb.stop(id); else if (act == 2) r.sb.pad(id).loop = !r.sb.pad(id).loop.load();
            else if (act == 3) r.sb.pad(id).toHead = !r.sb.pad(id).toHead.load(); else if (act == 4) r.sb.pad(id).gainDb = (float)((int)(rng() % 140) - 90); else r.sb.stopAll(); }
        if (rng() % 50 == 0) r.sb.sends.headDb = (float)((int)(rng() % 100) - 90);
        r.sb.renderStrip(head ? r.head : r.stream, head, o.data(), block);
        for (float v : o) if (!std::isfinite(v) || std::fabs(v) > 100.f) ok = false;   // borne : 8 pads à +12 dB (×4) sur un envoi à +9 dB (×2,8)
        total += block;
    }
    CHECK(ok);
}

int main() {
    testBasics(); testEndAndTail(); testStop(); testRestart(); testLoop(); testGainsAndSends(); testPolyphonyAndMeter(); testClocks(); testFuzz();
    if (failures) { std::printf("%d échec(s)\n", failures); return 1; }
    std::printf("Tous les tests du soundboard passent.\n");
    return 0;
}
