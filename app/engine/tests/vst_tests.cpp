// Tests de l'hébergement VST3 (core/vst3host.hpp, core/vstrack.hpp) avec de VRAIS plugins VST3 compilés depuis le SDK de Steinberg.
// Variables d'environnement : SORIQ_VST_DIR = dossier des plugins d'exemple (again-sample-accurate.vst3, mda-vst3.vst3 …) ; SORIQ_EVIL_DIR = faux plugins (crash, hang, nofactory, junk).
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include "vst_probe_posix.hpp"
#include "../core/api.hpp"
using namespace soriq;
using namespace soriq::vst;

static int failures = 0;
#define CHECK(c) do{ if(!(c)){ std::printf("ÉCHEC ligne %d : %s\n",__LINE__,#c); ++failures; } }while(0)
static std::string VST, EVIL;
static std::string tmpDir() { static int n = 0; std::string d = "/tmp/soriq-vst-test-" + std::to_string(getpid()) + "-" + std::to_string(n++) + "/"; fs::create_directories(d); return d; }

static std::vector<float> sine(size_t n, float amp = 0.5f, float w = 0.1f) { std::vector<float> v(n); for (size_t i = 0; i < n; ++i) v[i] = amp * std::sin((float)i * w); return v; }
static float peak(const std::vector<float>& v) { float p = 0; for (float x : v) p = std::max(p, std::fabs(x)); return p; }
static bool has(const std::string& s, const std::string& t) { return s.find(t) != std::string::npos; }
static bool exists(const std::string& p) { std::error_code ec; return fs::exists(pathFromUtf8(p), ec); }

// ─────────────────────────── l'hôte : un plugin réel ───────────────────────────
static void testHostModule() {
    std::string err;
    CHECK(Module::load(VST + "/inexistant.vst3", err) == nullptr && has(err, "introuvable"));
    CHECK(Module::load(EVIL + "/junk.vst3", err) == nullptr && !err.empty());              // un fichier texte
    err.clear(); CHECK(Module::load(EVIL + "/nofactory.vst3", err) == nullptr && has(err, "GetPluginFactory"));
    auto m = Module::load(VST + "/again-sample-accurate.vst3", err); CHECK(m != nullptr);
    if (!m) return;
    const auto fx = m->effects(); CHECK(fx.size() == 2); if (fx.size() == 2) { CHECK(fx[0].name == "AGain Sample Accurate"); CHECK(has(fx[0].sub, "Fx")); CHECK(!fx[0].vendor.empty()); }
    auto mda = Module::load(VST + "/mda-vst3.vst3", err); CHECK(mda != nullptr);
    if (mda) { const auto f2 = mda->effects(); CHECK(f2.size() >= 20); bool amb = false; for (auto& c : f2) if (c.name == "mda Ambience") amb = true; CHECK(amb); }
    CHECK(selectEffect({}, 0, "") == 0);
    CHECK(selectEffect(fx, 7, "") == 0);                     // index hors limites : le premier
    CHECK(selectEffect(fx, 0, "Advanced Tutorial") == 1);    // le nom prime sur l'index
    CHECK(selectEffect(fx, 1, "Nom absent") == 1);           // nom inconnu : l'index
}

static void testHostInstance() {
    std::string err; auto m = Module::load(VST + "/again-sample-accurate.vst3", err); CHECK(m != nullptr); if (!m) return;
    auto in = Instance::create(m, 0, 48000, "", err); CHECK(in != nullptr); if (!in) { std::printf("  %s\n", err.c_str()); return; }
    CHECK(in->inChannels() == 1 && in->outChannels() == 1);   // le plugin accepte le mono
    CHECK(in->latencySamples() == 0);
    CHECK(in->params().size() == 1 && in->params()[0].title == "Gain");   // « Bypass » (réglage de contournement) est caché : le rack a le sien
    const uint32_t gain = in->params()[0].id;
    // valeurs de départ envoyées avant le premier bloc : sans cela ce plugin sortirait du silence
    auto b = sine(480); auto v = b; in->process(v.data(), 480);
    CHECK(std::fabs(peak(v) - 0.5f) < 1e-3f);
    in->setParam(gain, 0.5); v = b; in->process(v.data(), 480); CHECK(std::fabs(peak(v) - 0.25f) < 1e-3f);
    in->setParam(gain, 5.0); double g; CHECK(in->getParam(gain, g) && g == 1.0);          // borné à 0..1
    in->setParam(gain, -2.0); CHECK(in->getParam(gain, g) && g == 0.0);
    CHECK(!in->setParam(9999, 0.5)); CHECK(!in->getParam(9999, g));
    in->setParam(gain, 0.25); v = b; in->process(v.data(), 480); CHECK(std::fabs(peak(v) - 0.125f) < 1e-3f);
    CHECK(!in->paramText(gain, 0.25).empty());
    // gros bloc : découpé en morceaux, mêmes valeurs partout
    auto big = sine(10000); auto bv = big; in->process(bv.data(), 10000);
    float maxDiff = 0; for (size_t i = 0; i < big.size(); ++i) maxDiff = std::max(maxDiff, std::fabs(bv[i] - big[i] * 0.25f)); CHECK(maxDiff < 1e-3f);
    in->process(v.data(), 0);                                  // bloc vide : sans effet
    // état : sauvegardé, restauré dans une AUTRE instance → même réglage sans rien toucher
    const std::string st = in->saveState(); CHECK(st.size() > 12 && st.compare(0, 4, "KVS1") == 0);
    auto in2 = Instance::create(m, 0, 48000, st, err); CHECK(in2 != nullptr);
    if (in2) { v = b; in2->process(v.data(), 480); CHECK(std::fabs(peak(v) - 0.125f) < 1e-3f); double g2; CHECK(in2->getParam(gain, g2) && std::fabs(g2 - 0.25) < 1e-6); }
    CHECK(!in->restoreState("")); CHECK(!in->restoreState("KVS1")); CHECK(!in->restoreState("XXXX\0\0\0\0\0\0\0\0")); CHECK(!in->restoreState(std::string("KVS1\xff\xff\xff\xff\0\0\0\0", 12)));   // états abîmés refusés sans planter
    // un état abîmé à la création : le plugin démarre quand même (réglages d'usine)
    auto in3 = Instance::create(m, 0, 48000, "pas un état", err); CHECK(in3 != nullptr);
    // du son abîmé en entrée (NaN, énorme) ne sort jamais du moteur : toujours fini et borné
    { auto bad = sine(480); bad[10] = std::nanf(""); bad[20] = 1e30f; bad[30] = -1e30f; in->setParam(gain, 1.0); in->process(bad.data(), 480);
      bool fin = true; for (float x : bad) if (!std::isfinite(x) || std::fabs(x) > 16.5f) fin = false; CHECK(fin); }
    // un plugin stéréo (mda) : le mono est dupliqué en entrée, les deux sorties sont moyennées
    auto mda = Module::load(VST + "/mda-vst3.vst3", err); CHECK(mda != nullptr);
    if (mda) {
        const auto fx = mda->effects(); const int idx = selectEffect(fx, 0, "mda Ambience");
        auto am = Instance::create(mda, idx, 48000, "", err); CHECK(am != nullptr);
        if (am) { CHECK(am->inChannels() == 2 || am->inChannels() == 1); auto s = sine(48000); am->process(s.data(), 48000); bool fin = true; for (float x : s) if (!std::isfinite(x)) fin = false; CHECK(fin); CHECK(peak(s) > 0.001f); CHECK(!am->params().empty()); }
        // « SpecMeter » laisse passer le son : stéréo (2 sorties) ramené en mono = même niveau qu'au départ (moyenne, pas somme)
        { auto sm = Instance::create(mda, selectEffect(fx, 0, "mda SpecMeter"), 48000, "", err); CHECK(sm != nullptr);
          if (sm) { CHECK(sm->outChannels() == 2); auto s2 = sine(4800); sm->process(s2.data(), 4800); CHECK(std::fabs(peak(s2) - 0.5f) < 0.03f); } }
        // sur plusieurs effets du même fichier : aucun ne plante, tous donnent un son fini
        int ok = 0, tried = 0;
        for (size_t i = 0; i < fx.size() && i < 12; ++i) { auto e = Instance::create(mda, (int)i, 48000, "", err); ++tried; if (!e) continue; auto s = sine(960); e->process(s.data(), 960); bool fin = true; for (float x : s) if (!std::isfinite(x)) fin = false; if (fin) ++ok; }
        CHECK(ok == tried);
    }
}

// ─────────────────────────── le rack ───────────────────────────
static RackOptions opts(const std::string& dir, bool probe = false) {
    RackOptions o; o.dir = dir; o.defaultDirs = {VST};
    if (probe) o.prober = [](const std::string& p, int mode, int eff, const std::string& nm, std::string& out) { return vstProbePosix(p, mode, eff, nm, out); };
    return o;
}
static std::string firstPath(Rack& r, const std::string& stem) {
    const std::string j = r.pluginsJson(true); const std::string key = "\"path\":\""; size_t at = 0;
    while ((at = j.find(key, at)) != std::string::npos) { at += key.size(); const size_t e = j.find('"', at); const std::string p = j.substr(at, e - at); if (p.find("/" + stem + ".vst3") != std::string::npos) return p; }
    return "";
}
static std::string jfield(const std::string& j, const std::string& key) {   // valeur brute (sans guillemets) du premier « key": » trouvé
    const size_t at = j.find("\"" + key + "\":"); if (at == std::string::npos) return "?";
    size_t s = at + key.size() + 3; if (j[s] == '"') { ++s; return j.substr(s, j.find('"', s) - s); }
    return j.substr(s, j.find_first_of(",}]", s) - s);
}

static void testRackBasics() {
    const std::string dir = tmpDir(); Rack r(opts(dir)); r.startThread();
    CHECK(has(r.pluginsJson(true), "again-sample-accurate")); CHECK(has(r.pluginsJson(false), "mda-vst3"));
    const std::string gp = firstPath(r, "again-sample-accurate"); CHECK(!gp.empty());
    std::string st = r.stateJson(); CHECK(has(st, "\"max\":4")); CHECK(has(st, "\"state\":\"empty\""));
    // rien n'est chargé : l'audio passe tel quel, sans verrou
    auto b = sine(480); auto v = b; r.process(0, v.data(), 480); CHECK(v == b);
    // un chemin qui n'est pas dans la liste est refusé
    CHECK(!r.load(0, "/etc/passwd", 0, "").empty()); CHECK(!r.load(0, VST + "/../../etc/hostname", 0, "").empty()); CHECK(!r.load(9, gp, 0, "").empty()); CHECK(!r.load(-1, gp, 0, "").empty());
    CHECK(r.load(0, gp, 0, "").empty());
    CHECK(r.waitState(0, "ok")); st = r.stateJson(); CHECK(has(st, "\"name\":\"AGain Sample Accurate\"")); CHECK(has(st, "\"vendor\":\"Steinberg")); CHECK(has(st, "\"on\":true"));
    CHECK(r.slotActive(0, 0)); CHECK(!r.slotActive(0, 1));                                   // stream : oui ; casque : non (par défaut)
    std::string e; std::string pj = r.paramsJson(0, e); CHECK(e.empty()); CHECK(has(pj, "\"title\":\"Gain\"")); const std::string gid = jfield(pj, "id");
    CHECK(r.setParam(0, (unsigned)std::atoi(gid.c_str()), 0.5).empty());
    v = b; r.process(0, v.data(), 480); CHECK(std::fabs(peak(v) - 0.25f) < 1e-3f);          // stream : plugin appliqué
    v = b; r.process(1, v.data(), 480); CHECK(v == b);                                         // casque : intact, sans plugin
    pj = r.paramsJson(0, e); CHECK(has(pj, "\"v\":0.500"));
    CHECK(!r.setParam(0, 777777, 0.5).empty()); CHECK(!r.setParam(1, (unsigned)std::atoi(gid.c_str()), 0.5).empty());   // réglage inconnu / emplacement vide
    pj = r.paramsJson(1, e); CHECK(pj.empty() && !e.empty());
    // couper / rallumer
    CHECK(r.setOn(0, 0).empty()); r.drain(); for (int i = 0; i < 100 && r.slotActive(0, 0); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(10));
    CHECK(!r.slotActive(0, 0)); v = b; r.process(0, v.data(), 480); CHECK(v == b);
    CHECK(r.setOn(0, 2).empty()); for (int i = 0; i < 100 && !r.slotActive(0, 0); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(10));
    CHECK(r.slotActive(0, 0)); v = b; r.process(0, v.data(), 480); CHECK(std::fabs(peak(v) - 0.25f) < 1e-3f);
    // casque aussi : 2e instance avec le MÊME état
    CHECK(r.setHead(0, 1).empty()); for (int i = 0; i < 300 && !r.slotActive(0, 1); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(10));
    CHECK(r.slotActive(0, 1)); st = r.stateJson(); CHECK(has(st, "\"head\":true") && has(st, "\"head_ready\":true"));
    v = b; r.process(1, v.data(), 480); CHECK(std::fabs(peak(v) - 0.25f) < 1e-3f);
    CHECK(r.setParam(0, (unsigned)std::atoi(gid.c_str()), 0.2).empty());                      // un réglage change les deux instances
    v = b; r.process(0, v.data(), 480); const float ps = peak(v); v = b; r.process(1, v.data(), 480); CHECK(std::fabs(peak(v) - ps) < 1e-4f && std::fabs(ps - 0.1f) < 1e-3f);
    CHECK(r.setHead(0, 0).empty()); for (int i = 0; i < 300 && r.slotActive(0, 1); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(10)); CHECK(!r.slotActive(0, 1));
    // l'éditeur n'existe pas dans ce serveur
    CHECK(has(r.editor(0, true), "pas disponible"));
    // dossiers
    CHECK(!r.folder("/n/existe/pas", true).empty()); const std::string extra = tmpDir(); CHECK(r.folder(extra, true).empty()); CHECK(!r.folder(extra, true).empty()); CHECK(has(r.stateJson(), "\"user\":true"));
    CHECK(!r.folder(VST, true).empty());                                                       // déjà un dossier habituel
    CHECK(!r.folder(VST, false).empty()); CHECK(r.folder(extra, false).empty()); CHECK(!has(r.stateJson(), "\"user\":true"));
    // retirer
    CHECK(r.clear(0).empty()); CHECK(r.waitState(0, "empty")); for (int i = 0; i < 100 && r.slotActive(0, 0); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(10));
    CHECK(!r.slotActive(0, 0)); v = b; r.process(0, v.data(), 480); CHECK(v == b);
    r.shutdown();
}

static void testRackPersistence() {
    const std::string dir = tmpDir(); std::string mp, gid;
    {
        Rack r(opts(dir)); r.startThread(); const std::string gp = firstPath(r, "again-sample-accurate"); mp = firstPath(r, "mda-vst3");
        CHECK(r.load(2, gp, 0, "").empty()); CHECK(r.waitState(2, "ok"));
        std::string e; gid = jfield(r.paramsJson(2, e), "id"); CHECK(r.setParam(2, (unsigned)std::atoi(gid.c_str()), 0.3).empty());
        CHECK(r.load(1, mp, 0, "mda Ambience").empty()); CHECK(r.waitState(1, "ok"));
        CHECK(r.setOn(1, 0).empty()); CHECK(r.setHead(2, 1).empty());
        r.shutdown();
    }
    CHECK(exists(dir + "soriq-vst.txt")); CHECK(exists(dir + "soriq-vst-2.bin")); CHECK(!exists(dir + "soriq-vst-loading.txt"));
    {   // nouveau lancement : les emplacements reviennent, avec leurs réglages, sans rien faire
        Rack r(opts(dir)); r.startThread(); r.loadConfig();
        CHECK(r.waitState(2, "ok")); CHECK(r.waitState(1, "ok"));
        std::string st = r.stateJson(); CHECK(has(st, "\"name\":\"mda Ambience\""));
        std::string e; const std::string pj = r.paramsJson(2, e); CHECK(has(pj, "\"v\":0.300"));                // le gain réglé est revenu
        for (int i = 0; i < 300 && !r.slotActive(2, 1); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(10));
        CHECK(r.slotActive(2, 0) && r.slotActive(2, 1));                                                          // « casque aussi » est revenu
        CHECK(!r.slotActive(1, 0));                                                                              // l'emplacement coupé reste coupé
        auto b = sine(480); auto v = b; r.process(0, v.data(), 480); CHECK(std::fabs(peak(v) - 0.15f) < 1e-3f);
        r.shutdown();
    }
    // fichier de réglages abîmé : ignoré ligne par ligne, jamais bloquant
    writeFileAtomic(dir + "soriq-vst.txt", "SORIQ-VST 1\nslot\t99\t1\t0\t/x\t\t0\nslot\t0\tz\t0\t/x\t\t0\nn'importe quoi\nslot\t0\t1\t0\t%2Fn%2Fexiste%2Fpas%2Fx.vst3\t\t0\ndir\t\n");
    { Rack r(opts(dir)); r.startThread(); r.loadConfig(); CHECK(r.waitState(0, "error")); CHECK(r.slotError(0).size() > 3); r.shutdown(); }
    writeFileAtomic(dir + "soriq-vst.txt", std::string("SORIQ-VST 1\n") + std::string(10, '\0') + "\xff\xfe\n");
    { Rack r(opts(dir)); r.startThread(); r.loadConfig(); CHECK(has(r.stateJson(), "\"state\":\"empty\"")); r.shutdown(); }
}

static void testRackCrashMarker() {
    const std::string dir = tmpDir(); std::string gp;
    { Rack r(opts(dir)); r.startThread(); gp = firstPath(r, "again-sample-accurate"); CHECK(r.load(0, gp, 0, "").empty()); CHECK(r.waitState(0, "ok")); r.shutdown(); }
    // le moteur a planté PENDANT le chargement : le repère est resté
    writeFileAtomic(dir + "soriq-vst-loading.txt", "0\t" + gp + "\n");
    {
        Rack r(opts(dir)); r.startThread(); r.loadConfig();
        CHECK(!exists(dir + "soriq-vst-loading.txt"));                                                    // le repère est consommé une fois
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        CHECK(r.slotState(0) == "error"); CHECK(!r.slotActive(0, 0)); std::string st = r.stateJson(); CHECK(has(st, "\"crashed\":true")); CHECK(has(st, "a fait planter le moteur"));
        CHECK(has(st, "\"notice\":\"Le plugin")); CHECK(r.stateJson().find("\"path\":\"" + gp + "\"") != std::string::npos);
        CHECK(r.retry(0).empty()); CHECK(r.waitState(0, "ok")); CHECK(r.slotActive(0, 0)); CHECK(has(r.stateJson(), "\"crashed\":false")); CHECK(has(r.stateJson(), "\"notice\":\"\""));
        r.shutdown();
    }
    // le repère d'un plugin qui n'est plus dans les réglages : avis seulement ; « dismiss » l'efface
    writeFileAtomic(dir + "soriq-vst-loading.txt", "3\t/x/Autre.vst3\n");
    { Rack r(opts(dir)); r.startThread(); r.loadConfig(); CHECK(has(r.stateJson(), "Autre")); r.dismiss(); CHECK(has(r.stateJson(), "\"notice\":\"\"")); r.shutdown(); }
}

static void testRackProbe() {
    const std::string dir = tmpDir();
    Rack r(opts(dir, true)); r.startThread();
    const std::string gp = firstPath(r, "again-sample-accurate"), mp = firstPath(r, "mda-vst3");
    CHECK(r.load(0, gp, 0, "").empty()); CHECK(r.waitState(0, "ok"));                                      // examen puis chargement
    // les effets d'un fichier, examinés à part
    std::string e; const std::string cj = r.classesJson(mp, e); CHECK(e.empty()); CHECK(has(cj, "\"name\":\"mda Ambience\"")); CHECK(has(cj, "\"name\":\"mda Vocoder\"") || has(cj, "mda"));
    CHECK(r.load(3, mp, 0, "mda Combo").empty()); CHECK(r.waitState(3, "ok")); CHECK(has(r.stateJson(), "\"name\":\"mda Combo\""));
    // les faux plugins : l'examen les attrape, le moteur reste debout
    const std::string ex = tmpDir(); CHECK(r.folder(EVIL, true).empty());
    const std::string crash = firstPath(r, "crash"), hang = firstPath(r, "hang"), nof = firstPath(r, "nofactory"), junk = firstPath(r, "junk");
    CHECK(!crash.empty() && !hang.empty() && !nof.empty() && !junk.empty());
    CHECK(r.load(1, crash, 0, "").empty()); CHECK(r.waitState(1, "error")); CHECK(has(r.slotError(1), "plante")); CHECK(!r.slotActive(1, 0));
    CHECK(r.load(1, nof, 0, "").empty()); CHECK(r.waitState(1, "error")); CHECK(has(r.slotError(1), "GetPluginFactory"));
    CHECK(r.load(1, junk, 0, "").empty()); CHECK(r.waitState(1, "error"));
    CHECK(!exists(dir + "soriq-vst-loading.txt"));                                                         // le plantage a eu lieu dans le processus d'examen : pas de repère laissé
    // les emplacements voisins n'ont rien senti
    CHECK(r.slotState(0) == "ok" && r.slotActive(0, 0)); CHECK(r.slotState(3) == "ok");
    std::string cj2 = r.classesJson(crash, e); CHECK(cj2.empty() && !e.empty());
    r.shutdown();
}
static void testRackProbeHang() {   // plus lent : le délai d'examen est raccourci pour ce test
    const std::string dir = tmpDir(); RackOptions o = opts(dir); o.prober = [](const std::string& p, int m, int ef, const std::string& n, std::string& out) { return vstProbePosix(p, m, ef, n, out, 1500); };
    Rack r(o); r.startThread(); CHECK(r.folder(EVIL, true).empty());
    const std::string hang = firstPath(r, "hang"); CHECK(r.load(2, hang, 0, "").empty()); CHECK(r.waitState(2, "error", 8000)); CHECK(has(r.slotError(2), "ne répond pas"));
    r.shutdown();
}

// Le fil audio tourne pendant que le fil principal charge, remplace, coupe, retire : aucun plantage, aucun son corrompu (à passer sous ASAN / TSAN).
static void testRackStress() {
    const std::string dir = tmpDir(); Rack r(opts(dir)); r.startThread();
    const std::string gp = firstPath(r, "again-sample-accurate"), mp = firstPath(r, "mda-vst3");
    std::atomic<bool> stop{false}; std::atomic<long> blocks{0}; std::atomic<bool> bad{false};
    auto audio = [&](int path) { std::vector<float> b(144); while (!stop) { for (size_t i = 0; i < b.size(); ++i) b[i] = 0.3f * std::sin((float)i * 0.2f); r.process(path, b.data(), 144); for (float x : b) if (!std::isfinite(x) || std::fabs(x) > 20.f) bad = true; ++blocks; std::this_thread::sleep_for(std::chrono::microseconds(200)); } };
    std::thread a0(audio, 0), a1(audio, 1);
    for (int round = 0; round < 12; ++round) {
        const int s = round % 4;
        CHECK(r.load(s, round % 2 ? gp : mp, 0, round % 2 ? "" : "mda Combo").empty());
        if (round % 3 == 0) r.setHead(s, 1);
        std::this_thread::sleep_for(std::chrono::milliseconds(60));
        r.setOn(s, 2); r.setOn(s, 2);
        std::string e; const std::string pj = r.paramsJson(s, e); (void)pj;
        const std::string id = jfield(pj, "id"); if (!id.empty() && id != "?") r.setParam(s, (unsigned)std::atoi(id.c_str()), (round % 5) / 4.0);
        if (round % 4 == 3) r.clear(s);
    }
    for (int s = 0; s < 4; ++s) r.clear(s);
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    stop = true; a0.join(); a1.join();
    CHECK(!bad.load()); CHECK(blocks.load() > 100);
    r.shutdown();
}

// Le plugin remplacé pendant que process() tourne : try_lock fait passer le bloc tel quel, jamais de blocage du fil audio.
static void testAudioNeverBlocks() {
    const std::string dir = tmpDir(); Rack r(opts(dir)); r.startThread(); const std::string mp = firstPath(r, "mda-vst3");
    CHECK(r.load(0, mp, 0, "mda Ambience").empty()); CHECK(r.waitState(0, "ok"));
    std::atomic<bool> stop{false}; std::atomic<long long> worstNs{0};
    std::thread a([&] { std::vector<float> b(144, 0.1f); while (!stop) { const auto t0 = std::chrono::steady_clock::now(); r.process(0, b.data(), 144); const long long ns = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - t0).count(); long long w = worstNs.load(); while (ns > w && !worstNs.compare_exchange_weak(w, ns)) {} std::this_thread::sleep_for(std::chrono::microseconds(500)); } });
    for (int i = 0; i < 6; ++i) { r.load(0, mp, 0, i % 2 ? "mda Combo" : "mda Ambience"); r.waitState(0, "loading", 200); r.waitState(0, "ok"); }
    stop = true; a.join();
    std::printf("  pire durée d'un bloc audio pendant les remplacements : %.2f ms\n", (double)worstNs.load() / 1e6);
    CHECK(worstNs.load() < 50 * 1000 * 1000LL);   // jamais bloqué par un chargement (qui dure bien plus de 50 ms)
    r.shutdown();
}

// L'API : validation de TOUTES les requêtes avant d'appeler le rack, sur le vrai rack.
static std::string call(api::Directory& dir, const std::string& method, const std::string& path, const std::string& query, int* status = nullptr) {
    std::vector<api::Source> srcs; http::Request r; r.ok = true; r.method = method; r.path = path; r.query = settings::parseQuery(query); r.headers["x-soriq-token"] = "tok";
    api::Response rs = api::handle(r, srcs, "tok", 0, 0, nullptr, nullptr, nullptr, &dir, nullptr);
    if (status) *status = rs.status;
    return rs.body;
}
static void testApiVst() {
    const std::string dir = tmpDir(); Rack r(opts(dir)); r.startThread(); api::Directory d; int st = 0;
    CHECK(has(call(d, "GET", "/v1/vst", "", &st), "non disponibles") && st == 404);        // pas de rack branché
    d.vst = &r;
    std::string j = call(d, "GET", "/v1/vst", "", &st); CHECK(st == 200 && has(j, "\"slots\":["));
    CHECK(has(call(d, "GET", "/v1/state", "", &st), "\"vst\":{\"max\":4"));
    j = call(d, "GET", "/v1/vst/plugins", "", &st); CHECK(st == 200 && has(j, "again-sample-accurate"));
    call(d, "GET", "/v1/vst/plugins", "rescan=maybe", &st); CHECK(st == 400); call(d, "POST", "/v1/vst/plugins", "", &st); CHECK(st == 405);
    const std::string gp = firstPath(r, "again-sample-accurate");
    // validations : rien ne doit changer sur une requête invalide
    call(d, "POST", "/v1/vst/slots/9", "clear=1", &st); CHECK(st == 404); call(d, "POST", "/v1/vst/slots/x", "clear=1", &st); CHECK(st == 404); call(d, "POST", "/v1/vst/slots/1.5", "clear=1", &st); CHECK(st == 404);
    call(d, "POST", "/v1/vst/slots/0", "", &st); CHECK(st == 400);
    call(d, "POST", "/v1/vst/slots/0", "on=peut-etre", &st); CHECK(st == 400); call(d, "POST", "/v1/vst/slots/0", "head=2", &st); CHECK(st == 400);
    call(d, "POST", "/v1/vst/slots/0", "path=" + settings::enc(gp) + "&clear=1", &st); CHECK(st == 400);                       // deux actions : refusé
    call(d, "POST", "/v1/vst/slots/0", "path=" + settings::enc(gp) + "&effect=-1", &st); CHECK(st == 400);
    call(d, "POST", "/v1/vst/slots/0", "path=" + settings::enc(gp) + "&effect=abc", &st); CHECK(st == 400);
    call(d, "POST", "/v1/vst/slots/0", "path=" + settings::enc(std::string("a\x01b")), &st); CHECK(st == 400);
    call(d, "POST", "/v1/vst/slots/0", "path=" + settings::enc(std::string(600, 'a')), &st); CHECK(st == 400);
    call(d, "POST", "/v1/vst/slots/0", "path=" + settings::enc(std::string("/etc/passwd")), &st); CHECK(st == 400);               // pas dans la liste
    call(d, "GET", "/v1/vst/slots/0", "", &st); CHECK(st == 405);
    call(d, "POST", "/v1/vst/slots/0", "clear=0", &st); CHECK(st == 400);
    CHECK(has(r.stateJson(), "\"state\":\"empty\""));
    call(d, "POST", "/v1/vst/slots/0", "path=" + settings::enc(gp) + "&on=1&head=0", &st); CHECK(st == 200); CHECK(r.waitState(0, "ok"));
    j = call(d, "GET", "/v1/vst/slots/0/params", "", &st); CHECK(st == 200 && has(j, "\"title\":\"Gain\""));
    const std::string gid = jfield(j, "id");
    call(d, "POST", "/v1/vst/slots/0/param", "id=" + gid + "&v=0.4", &st); CHECK(st == 200);
    call(d, "POST", "/v1/vst/slots/0/param", "id=" + gid + "&v=nan", &st); CHECK(st == 400); call(d, "POST", "/v1/vst/slots/0/param", "id=-1&v=0.4", &st); CHECK(st == 400); call(d, "POST", "/v1/vst/slots/0/param", "id=1.5&v=0.4", &st); CHECK(st == 400);
    call(d, "POST", "/v1/vst/slots/0/param", "v=0.4", &st); CHECK(st == 400); call(d, "POST", "/v1/vst/slots/0/param", "id=" + gid, &st); CHECK(st == 400); call(d, "POST", "/v1/vst/slots/0/param", "id=424242&v=0.4", &st); CHECK(st == 400);
    call(d, "POST", "/v1/vst/slots/0/param", "id=" + gid + "&v=7", &st); CHECK(st == 200); j = call(d, "GET", "/v1/vst/slots/0/params", ""); CHECK(has(j, "\"v\":1.000"));       // borné
    call(d, "POST", "/v1/vst/slots/0/editor", "open=1", &st); CHECK(st == 400); call(d, "POST", "/v1/vst/slots/0/editor", "open=2", &st); CHECK(st == 400); call(d, "POST", "/v1/vst/slots/0/editor", "", &st); CHECK(st == 400);
    call(d, "GET", "/v1/vst/slots/0/inconnu", "", &st); CHECK(st == 404); call(d, "GET", "/v1/vst/slots/0/param", "", &st); CHECK(st == 405);
    call(d, "POST", "/v1/vst/folders", "", &st); CHECK(st == 400); call(d, "POST", "/v1/vst/folders", "add=/a&remove=/b", &st); CHECK(st == 400); call(d, "POST", "/v1/vst/folders", "add=%2Fn%2Fexiste%2Fpas", &st); CHECK(st == 400);
    call(d, "POST", "/v1/vst/slots/0", "on=toggle", &st); CHECK(st == 200); CHECK(has(r.stateJson(), "\"on\":false"));
    call(d, "POST", "/v1/vst/slots/0", "clear=1", &st); CHECK(st == 200); CHECK(r.waitState(0, "empty"));
    call(d, "GET", "/v1/vst/classes", "", &st); CHECK(st == 400); call(d, "GET", "/v1/vst/classes", "path=%2Fetc%2Fpasswd", &st); CHECK(st == 400);
    j = call(d, "GET", "/v1/vst/classes", "path=" + settings::enc(firstPath(r, "mda-vst3")), &st); CHECK(st == 200 && has(j, "mda Ambience"));
    call(d, "POST", "/v1/vst/dismiss", "", &st); CHECK(st == 200);
    // le jeton est exigé comme partout
    { std::vector<api::Source> srcs; http::Request q; q.ok = true; q.method = "GET"; q.path = "/v1/vst"; api::Response rs = api::handle(q, srcs, "tok", 0, 0, nullptr, nullptr, nullptr, &d, nullptr); CHECK(rs.status == 401); }
    r.shutdown();
}

int main(int argc, char** argv) {
    int code = 0; if (vstProbeMainIfRequested(argc, argv, &code)) return code;
    const char* v = std::getenv("SORIQ_VST_DIR"); const char* e = std::getenv("SORIQ_EVIL_DIR");
    if (!v || !e) { std::printf("SORIQ_VST_DIR et SORIQ_EVIL_DIR sont requis (voir build_vst_tests.sh)\n"); return 2; }
    VST = v; EVIL = e;
    std::printf("hôte : module\n"); testHostModule();
    std::printf("hôte : instance\n"); testHostInstance();
    std::printf("rack : bases\n"); testRackBasics();
    std::printf("rack : sauvegarde\n"); testRackPersistence();
    std::printf("rack : repère de plantage\n"); testRackCrashMarker();
    std::printf("rack : examen à part (faux plugins qui plantent)\n"); testRackProbe();
    std::printf("rack : examen à part (faux plugin qui se fige)\n"); testRackProbeHang();
    std::printf("rack : fil audio pendant les remplacements\n"); testRackStress();
    std::printf("rack : le fil audio n'est jamais bloqué\n"); testAudioNeverBlocks();
    std::printf("API\n"); testApiVst();
    if (failures) { std::printf("%d échec(s)\n", failures); return 1; }
    std::printf("Tous les tests VST3 passent.\n"); return 0;
}
