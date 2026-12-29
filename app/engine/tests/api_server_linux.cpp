// Serveur de test (Linux) : met le VRAI code de core/api.hpp derrière un socket, avec 2 sources factices.
// Sert uniquement à tester les clients (plugins de deck) ici, sans Windows. Même découpage que le moteur : on lit
// la requête, api::handle() décide, on répond. Usage : api_server_linux PORT JETON [FICHIER_REGLAGES]
// Contient aussi un soundboard de 3 pads (« Applaudissements » 1,0 s, « Klaxon » 0,3 s, « Jingle long » 6 s) et un fil qui fait avancer
// les pads comme le ferait le fil audio du moteur (480 images toutes les 10 ms), pour que l'état « en lecture » soit réel.
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <atomic>
#include <cmath>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <mutex>
#include <memory>
#include <thread>
#include <chrono>
#include "../core/api.hpp"
#include "../core/update.hpp"
#include "../core/ui_page.hpp"
#include "../core/png.hpp"
#include "../core/settings.hpp"
#include "../core/autoadd.hpp"
#include "../core/ducker.hpp"
#include "../core/profiles.hpp"
#include "vst_probe_posix.hpp"   // VST3 : vrais plugins du SDK de Steinberg, examinés dans un processus à part (variable SORIQ_VST_DIR ; SORIQ_VST_CFG = dossier des réglages, avec / final)
#include <map>
#include <set>
#include <fstream>
#include <sstream>
using namespace soriq;

int main(int argc, char** argv) {
    { int code = 0; if (vstProbeMainIfRequested(argc, argv, &code)) return code; }
    if (argc < 3) { std::fprintf(stderr, "usage: %s PORT JETON\n", argv[0]); return 2; }
    const int port = std::atoi(argv[1]); const std::string token = argv[2];
    std::signal(SIGPIPE, SIG_IGN);
    static StripSends s0, s1; static FxParams fx0, fx1; static MasterParams master; s1.headDb = -26.f; s1.streamDb = 0.f;
    static Soundboard sb(48000.f);
    auto tone = [](double hz, double sec) { std::vector<float> v((size_t)(sec * 48000)); for (size_t i = 0; i < v.size(); ++i) v[i] = 0.3f * (float)std::sin(2 * 3.14159265358979 * hz * (double)i / 48000.0); return v; };
    sb.add("Applaudissements", tone(300, 1.0)); sb.add("Klaxon", tone(880, 0.3)); sb.add("Jingle long", tone(523, 6.0));
    static SoundboardPath pH = sb.makePath(), pS = sb.makePath();
    std::thread([] { std::vector<float> mix(480); for (;;) { std::fill(mix.begin(), mix.end(), 0.f); sb.renderStrip(pH, true, mix.data(), mix.size()); std::fill(mix.begin(), mix.end(), 0.f); sb.renderStrip(pS, false, mix.data(), mix.size()); std::this_thread::sleep_for(std::chrono::milliseconds(10)); } }).detach();
    static const api::UiPage ui{soriq::ui::kHtml, soriq::ui::kCsp, soriq::ui::kHtmlEn, soriq::ui::kCspEn};
    std::vector<api::Source> srcs;
    static std::atomic<double> micLevel{0.003};   // réglable pendant le test : GET /test/level?v=0.02 (uniquement dans ce serveur de test)
    srcs.push_back({"Microphone (fifine SC3)", &s0, [] { return 0.01; }, &fx0, [] { return micLevel.load(); }});
    srcs.push_back({"Bip de test 444 Hz", &s1, [] { return 0.1; }, &fx1});
    srcs.push_back({"Soundboard", &sb.sends, [] { return sb.peak(); }, nullptr});
    srcs[1].kind = "test";   // comme le moteur Windows : le bip est une source « test »
    // Sources ajoutables à chaud (faux annuaire) : 2 périphériques et 3 applications factices. Même contrat que le moteur Windows :
    // l'ajout met la source À LA FIN de la liste, le retrait la marque « retirée », son numéro n'est jamais réutilisé.
    static std::mutex srcMx; static std::deque<StripSends> addSends; static std::deque<std::atomic<bool>> addGone; static std::deque<TrackEqParams> addTeq; static std::deque<std::atomic<bool>> addOff;   // addOff : piste d'application gardée en historique (programme fermé)
    struct Added { std::string kind, key; size_t id; };
    static std::vector<Added> added;
    // Logos factices : un disque coloré 32×32 par application (Discord n'en a pas : la page doit afficher la pastille avec la lettre).
    auto fakeIcon = [](const std::string& key) -> std::string {
        if (key == "5252") return "";
        const uint8_t r = key == "4242" ? 30 : 220, g = key == "4242" ? 215 : 40, bl = key == "4242" ? 96 : 60;
        std::vector<uint8_t> px(32 * 32 * 4, 0);
        for (int y = 0; y < 32; ++y) for (int x = 0; x < 32; ++x) { const double dx = x - 15.5, dy = y - 15.5; if (dx * dx + dy * dy <= 15.0 * 15.0) { uint8_t* p = &px[(size_t)(y * 32 + x) * 4]; p[0] = r; p[1] = g; p[2] = bl; p[3] = 255; } }
        return img::pngDataUri(px.data(), 32, 32);
    };
    static api::Directory dir;
    dir.windowMaximize = [] { return true; };
    static std::atomic<int> restartCount{0}; static std::atomic<long long> downUntilMs{0};
    auto nowMs = [] { return (long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); };
    dir.restartEngine = [nowMs] { ++restartCount; downUntilMs = nowMs() + 1500; };   // simule un moteur qui disparaît 1,5 s puis revient
    // redémarrage léger de l'audio factice : « en cours » pendant 700 ms, puis fini ; /test/audio_fail?v=1 fait échouer le prochain (le vrai moteur se relance alors entièrement)
    static std::atomic<long long> audioUntilMs{0}; static std::atomic<int> audioCount{0}, audioFail{0}, audioFailed{0};
    dir.restartAudio = [nowMs] { if (audioUntilMs.load() == 0) audioUntilMs = nowMs() + 700; };
    dir.audioRestartStatus = [nowMs] {
        long long u = audioUntilMs.load(); const bool running = u != 0 && nowMs() < u;
        if (u != 0 && !running) { audioUntilMs = 0; if (audioFail.load()) { audioFail = 0; audioFailed = 1; ++restartCount; downUntilMs = nowMs() + 1500; } else { ++audioCount; audioFailed = 0; } }
        return std::string("{\"state\":\"") + (running ? "running" : audioFailed.load() ? "failed" : audioCount.load() ? "done" : "idle") + "\",\"count\":" + std::to_string(audioCount.load()) + ",\"last_ms\":700,\"message\":\"" + (audioFailed.load() && !running ? "Windows a refusé de rouvrir un flux audio (0x8889000A)" : "") + "\"}";
    };
    // réglages de démarrage factices (Réglages > Audio, Démarrage) ; /test/quits donne le nombre de demandes « Quitter »
    static std::atomic<int> quitCount{0}; static std::mutex cfgMx;
    static std::atomic<int> cableMode{std::getenv("SORIQ_FAKE_NOCABLE") ? 0 : 2};   // nombre de câbles virtuels « installés » ; /test/cables?n= le change (test de l'encart « pas de câble »)
    static std::map<std::string, std::string> cfg = {{"micro", "Microphone (Fifine SC3)"}, {"casque", "Haut-parleurs (Realtek Audio)"}, {"stream", cableMode.load() ? "CABLE Input (VB-Audio Virtual Cable)" : "24G2W1G4 (NVIDIA High Definition Audio)"}, {"stream2", std::getenv("SORIQ_FAKE_OBS") ? "CABLE-B Input (VB-Audio Cable B)" : ""}, {"stream3", std::getenv("SORIQ_FAKE_VOD") ? "CABLE-C Input (VB-Audio Cable C)" : ""}, {"port", "17900"}, {"auto_open", "1"}, {"autostart", "0"}, {"assistant_fait", std::getenv("SORIQ_FAKE_FIRST_RUN") ? "0" : "1"}, {"notes_vues", std::getenv("SORIQ_FAKE_SEEN") ? std::getenv("SORIQ_FAKE_SEEN") : "0.70"}, {"maj_vue", ""}, {"verif_maj", "1"}};
    static const std::vector<std::string> fakeCaps = {"Microphone (Fifine SC3)", "Micro Câble virtuel A (Virtual Cable)", "Entrée ligne (Realtek Audio)"};
    static const std::vector<std::string> fakeRens = {"Haut-parleurs (Realtek Audio)", "24G2W1G4 (NVIDIA High Definition Audio)", "CABLE Input (VB-Audio Virtual Cable)", "CABLE-B Input (VB-Audio Cable B)", "Casque (Fifine SC3)", "CABLE-C Input (VB-Audio Cable C)"};
    if (std::getenv("SORIQ_FAKE_APP")) {
        static hotkeys::Store hot;                 // raccourcis : comme sous Windows, F12 simulé « déjà pris par un autre programme »
        hot.registrar = [](std::vector<hotkeys::Binding>& l) { for (auto& b : l) b.ok = b.vk != 123; };
        dir.hot = &hot;
        dir.quitEngine = [] { ++quitCount; };
        // mise à jour factice : téléchargement lent d'un faux installeur ; SORIQ_FAKE_UPDATE=bad donne un fichier qui ne correspond pas
        static std::unique_ptr<soriq::update::Updater> updater;
        {
            soriq::update::Env ue; ue.current = "0.70"; ue.graceMs = 1500;
            ue.fetch = [](const std::string& url, uint64_t, std::string& out, const std::function<bool(uint64_t, uint64_t)>& progress) {
                const std::string setup = "MZ" + std::string(1000, 'x'); const char* mode = std::getenv("SORIQ_FAKE_UPDATE");
                if (url.find("SHA256SUMS") != std::string::npos) { out = soriq::update::sha256(setup) + "  Soriq-Setup-0.71.exe\n"; return true; }
                for (int i = 1; i <= 20; ++i) { std::this_thread::sleep_for(std::chrono::milliseconds(150)); if (!progress(static_cast<uint64_t>(i) * 5, 100)) return false; }
                out = mode && std::string(mode) == "bad" ? setup + "!" : setup; return true; };
            ue.install = [](const std::string& n, const std::string&) { std::printf("installeur lance : %s\n", n.c_str()); std::fflush(stdout); const char* mode = std::getenv("SORIQ_FAKE_UPDATE"); return !(mode && std::string(mode) == "blocked"); };
            ue.quit = [] { ++quitCount; };
            updater.reset(new soriq::update::Updater(std::move(ue)));
            dir.update = [](const http::Request& r) { return updater->handle(r); };
        }
        dir.appConfig = [] {
            std::lock_guard<std::mutex> g(cfgMx);
            auto list = [](const std::vector<std::string>& v) { std::string j = "["; for (size_t i = 0; i < v.size(); ++i) j += (i ? ",\"" : "\"") + http::jsonEscape(v[i]) + "\""; return j + "]"; };
            return "{\"micro\":\"" + http::jsonEscape(cfg["micro"]) + "\",\"casque\":\"" + http::jsonEscape(cfg["casque"]) + "\",\"stream\":\"" + http::jsonEscape(cfg["stream"]) + "\",\"stream2\":\"" + http::jsonEscape(cfg["stream2"]) + "\",\"stream3\":\"" + http::jsonEscape(cfg["stream3"]) + "\",\"port\":" + cfg["port"] + ",\"auto_open\":" + (cfg["auto_open"] == "1" ? "true" : "false") +
                   ",\"autostart\":" + (cfg["autostart"] == "1" ? "true" : "false") + ",\"maj_auto\":true,\"assistant_fait\":" + (cfg["assistant_fait"] == "1" ? "true" : "false") + ",\"ini_path\":\"C:\\\\Users\\\\toi\\\\AppData\\\\Local\\\\Programs\\\\Soriq\\\\soriq.ini\",\"capture\":" + list(fakeCaps) + ",\"render\":" + list([&] { std::vector<std::string> v; int k = 0; for (const auto& n : fakeRens) { if (n.rfind("CABLE", 0) == 0 && ++k > cableMode.load()) continue; v.push_back(n); } return v; }()) + ",\"notes_vues\":\"" + cfg["notes_vues"] + "\",\"maj_vue\":\"" + cfg["maj_vue"] + "\",\"verif_maj\":" + (cfg["verif_maj"] == "0" ? "false" : "true") + ",\"version\":\"0.70\"}";
        };
        dir.appConfigSet = [](const std::map<std::string, std::string>& q) -> std::string {
            std::lock_guard<std::mutex> g(cfgMx);
            for (const char* k : {"micro", "casque", "stream"}) { auto it = q.find(k); if (it == q.end()) continue;
                const auto& L = std::string(k) == "micro" ? fakeCaps : fakeRens; bool ok = false; for (const auto& n : L) if (n == it->second) ok = true;
                if (!ok) return std::string("Périphérique introuvable : ") + it->second; }
            { auto it = q.find("stream2"); if (it != q.end() && !it->second.empty()) { bool ok = false; for (const auto& n : fakeRens) if (n == it->second) ok = true; if (!ok) return "Sortie OBS : introuvable."; if (it->second == cfg["stream"] || it->second == cfg["casque"]) return "Sortie OBS : choisis un autre périphérique que le stream et le casque (un 2e câble virtuel)."; } }
            { auto it = q.find("port"); if (it != q.end()) { int p = std::atoi(it->second.c_str()); if (p < 1024 || p > 65535) return "Port : un nombre entre 1024 et 65535."; } }
            for (const char* k : {"micro", "casque", "stream", "stream2", "stream3", "port", "auto_open", "autostart", "assistant_fait", "notes_vues", "maj_vue", "verif_maj"}) { auto it = q.find(k); if (it != q.end()) cfg[k] = it->second; }
            return std::string();
        };
    }
    if (!std::getenv("SORIQ_FAKE_NOPADDIR")) { char tmpl[] = "/tmp/soriq-sons-XXXXXX"; if (mkdtemp(tmpl)) dir.padsDir = tmpl; }   // dossier des sons ajoutés depuis la page (un dossier neuf à chaque lancement)
    dir.micName = "Microphone (Fifine SC3)"; dir.headName = "Haut-parleurs (Realtek Audio)"; dir.streamName = "CABLE Input (VB-Audio Virtual Cable)";
    // Débranchements simulés : SORIQ_FAKE_LOST_FILE = fichier relu à chaque état, une ligne « role|nom|bloqué(0/1) » par périphérique perdu.
    if (const char* lf = std::getenv("SORIQ_FAKE_LOST_FILE")) {
        static const std::string path = lf;
        dir.lostDevices = [] { std::vector<api::LostDevice> v; std::ifstream in(path); std::string line;
            while (std::getline(in, line)) { const size_t a = line.find('|'), b = line.rfind('|'); if (a == std::string::npos || b <= a) continue; v.push_back({line.substr(0, a), line.substr(a + 1, b - a - 1), line.substr(b + 1) == "1"}); }
            return v; };
        srcs[0].lost = [] { std::ifstream in(path); std::string line; while (std::getline(in, line)) if (line.rfind("mic|", 0) == 0) return true; return false; };
    }
    if (std::getenv("SORIQ_FAKE_OBS")) { dir.obsName = "CABLE-B Input (VB-Audio Cable B)"; master.obsOn = true; }
    else if (std::getenv("SORIQ_FAKE_OBS_ERR")) dir.obsError = "périphérique introuvable ou ambigu : vérifie le nom dans Réglages";
    // Activité factice des applications, réglable pendant le test (/test/active?key=4242&v=0|1, /test/proc?key=4242&alive=0|1) : sert à tester l'ajout automatique.
    static std::map<std::string, bool> playing = {{"4242", true}, {"5252", true}, {"6262", false}, {"7272", false}};
    static std::set<std::string> deadProc;
    auto isAdded = [](const std::string& kind, const std::string& key) { for (const Added& d : added) if (d.kind == kind && d.key == key && !addGone[d.id - 3]) return true; return false; };
    dir.devices = [isAdded] { return std::vector<api::Candidate>{{"dev-line", "Entrée ligne (Realtek)", isAdded("device", "dev-line"), true}, {"dev-cable", "CABLE Output (VB-Audio)", isAdded("device", "dev-cable"), true}}; };
    dir.apps = [isAdded, fakeIcon] {
        std::vector<api::Candidate> v;
        std::vector<std::pair<std::string, std::string>> fakeApps{{"4242", "Spotify.exe"}, {"5252", "Discord.exe"}, {"6262", "DeadByDaylight.exe"}, {"7272", "OBS64.exe"}};
        if (std::getenv("SORIQ_FAKE_SIBLING")) fakeApps.push_back({"5253", "Discord.exe"});   // un 2e processus Discord (autre racine) : celui qui joue la voix des potes
        for (const auto& a : fakeApps)
            { api::Candidate c; c.key = a.first; c.name = a.second; c.added = isAdded("app", a.first); c.active = playing[a.first] && !deadProc.count(a.first); c.icon = fakeIcon(a.first); v.push_back(c); }
        return v; };
    static settings::Store store; const char* settingsFile = argc > 3 ? argv[3] : nullptr;
    dir.add = [isAdded, fakeIcon, &srcs, &token, settingsFile](const std::string& kind, const std::string& key, const std::string& name) -> std::string {
        if (isAdded(kind, key)) return "cette source est déjà ajoutée";
        std::string label = name;
        if (label.empty()) { for (const api::Candidate& c : kind == "app" ? dir.apps() : dir.devices()) if (c.key == key) label = c.name; }
        if (label.empty()) return kind == "app" ? "application introuvable (est-elle lancée ?)" : "périphérique introuvable";
        if (key == "6262" && kind == "app") return "cette application n'a pas de session audio active";   // pour tester le message d'erreur du moteur
        if (kind == "app") {                                                // une piste en historique pour ce programme : on sauvegarde ses réglages puis on la retire, la nouvelle les retrouve
            for (const Added& d : added) { const api::Source& o = srcs[d.id]; if (d.kind == "app" && !addGone[d.id - 3] && addOff[d.id - 3].load() && api::lowerAscii(o.origName.empty() ? o.name : o.origName) == api::lowerAscii(label)) { if (settingsFile) store.capture(srcs, &master, &sb); addGone[d.id - 3].store(true); } }
        }
        addSends.emplace_back(); addGone.emplace_back(false); addTeq.emplace_back(); addOff.emplace_back(false);
        api::Source src; src.name = label; src.sends = &addSends.back(); src.kind = kind; src.removable = true; src.key = key; src.teq = &addTeq.back();
        const size_t slot = addGone.size() - 1; std::atomic<bool>* gone = &addGone.back(); std::atomic<bool>* off = &addOff.back();
        src.offline = [off] { return off->load(); };
        src.peak = [slot] { return 0.05 + 0.04 * std::sin((double)slot); };
        src.level = [slot] { return 0.03 * (1.0 + std::sin((double)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count() / 400.0 + (double)slot)); };
        src.removed = [gone] { return gone->load(); };
        if (kind == "app") { src.hasIcon = !fakeIcon(key).empty(); src.icon = [fakeIcon, key] { return fakeIcon(key); }; }
        if (kind == "app") { const size_t myId = srcs.size(); src.other = [myId] {         // muette alors qu'un autre processus du même programme joue : « clé|nom » (comme le moteur Windows)
            std::string own; for (const Added& d : added) if (d.id == myId) own = d.key;
            const std::vector<api::Candidate> apps = dir.apps(); std::string ownName; bool ownActive = false;
            for (const api::Candidate& c : apps) if (c.key == own) { ownName = c.name; ownActive = c.active; }
            if (ownName.empty() || ownActive) return std::string();
            for (const api::Candidate& c : apps) if (!c.added && c.active && api::lowerAscii(c.name) == api::lowerAscii(ownName)) return c.key + "|" + c.name;
            return std::string(); }; }
        if (kind == "app" && isMusicApp(label)) { src.sends->duck = true; src.sends->toVod = false; }
        srcs.push_back(src); added.push_back({kind, key, srcs.size() - 1});
        if (settingsFile) store.applyTo(srcs.size() - 1, srcs, token, &master, &sb);                 // retrouve les réglages de cette source, comme le moteur
        return "";
    };
    static vst::Rack* vstRack = nullptr;   // jamais détruit : le fil audio factice tourne jusqu'à la fin du processus
    if (const char* vd = std::getenv("SORIQ_VST_DIR")) {
        vst::RackOptions vo; vo.sampleRate = 48000; vo.defaultDirs = {vd}; if (const char* vc = std::getenv("SORIQ_VST_CFG")) vo.dir = vc;
        vo.prober = [](const std::string& p, int mode, int eff, const std::string& nm, std::string& out) { return vstProbePosix(p, mode, eff, nm, out); };
        vstRack = new vst::Rack(vo); vstRack->startThread(); vstRack->loadConfig(); dir.vst = vstRack;
        // un fil audio factice, comme dans le moteur : le micro de test passe par le rack toutes les 3 ms (le son lui-même n'est pas conservé)
        std::thread([] { std::vector<float> b(144, 0.1f); for (;;) { vstRack->process(0, b.data(), 144); std::fill(b.begin(), b.end(), 0.1f); std::this_thread::sleep_for(std::chrono::milliseconds(3)); } }).detach();
    }
    static api::AutoAdd autoAdd; dir.autoAdd = &autoAdd; static autoadd::Policy policy;
    // Piste d'un programme fermé : une vraie carte (silencieuse), comme dans le moteur Windows. Appelé avec srcMx pris (ou avant le démarrage des fils).
    static auto addOffline = [&srcs, settingsFile, &token](const std::string& exe) -> bool {
        for (const Added& d : added) { const api::Source& o = srcs[d.id]; if (d.kind == "app" && !addGone[d.id - 3] && api::lowerAscii(o.origName.empty() ? o.name : o.origName) == api::lowerAscii(exe)) return false; }
        addSends.emplace_back(); addGone.emplace_back(false); addTeq.emplace_back(); addOff.emplace_back(true);
        api::Source src; src.name = exe; src.sends = &addSends.back(); src.kind = "app"; src.removable = true; src.teq = &addTeq.back();
        const size_t slot = addGone.size() - 1; std::atomic<bool>* gone = &addGone.back(); std::atomic<bool>* off = &addOff.back();
        src.peak = [] { return 0.0; }; src.level = [] { return 0.0; }; src.removed = [gone] { return gone->load(); }; src.offline = [off] { return off->load(); };
        src.icon = [] { return std::string(); }; (void)slot;
        if (isMusicApp(exe)) { src.sends->duck = true; src.sends->toVod = false; }
        srcs.push_back(src); added.push_back({"app", "", srcs.size() - 1});
        if (settingsFile) store.applyTo(srcs.size() - 1, srcs, token, &master, &sb);
        return true;
    };
    dir.retarget = [fakeIcon, isAdded, &srcs](size_t id, const std::string& key) -> std::string {          // « Basculer » : la source capte un autre processus du même programme, ses réglages restent
        for (Added& d : added) if (d.id == id && d.kind == "app" && !addGone[d.id - 3]) {
            if (d.key == key) return "";
            bool known = false; for (const api::Candidate& c : dir.apps()) if (c.key == key) known = true;
            if (!known) return "cette application n'existe plus : elle s'est fermée";
            if (isAdded("app", key)) return "ce processus est déjà capté par une autre source";
            d.key = key; srcs[id].key = key; srcs[id].hasIcon = !fakeIcon(key).empty(); srcs[id].icon = [fakeIcon, key] { return fakeIcon(key); };
            return "";
        }
        return "source inconnue"; };
    dir.remove = [](size_t id) -> std::string { if (id < 3 || id - 3 >= addGone.size()) return "source inconnue"; addGone[id - 3].store(true); return ""; };
    if (std::getenv("SORIQ_FAKE_VOD")) { dir.vodName = "CABLE-C Input (VB-Audio Cable C)"; master.vodOn = true; }
    static profiles::Book book; static std::string profilesPath = settingsFile ? std::string(settingsFile) + ".profils" : std::string();
    if (!profilesPath.empty()) { std::ifstream in(profilesPath, std::ios::binary); std::stringstream ss; ss << in.rdbuf(); book.load(ss.str()); }
    book.write = [](const std::string& t) { if (profilesPath.empty()) return true; std::ofstream out(profilesPath, std::ios::binary | std::ios::trunc); out << t; return static_cast<bool>(out); };
    dir.profiles = [&srcs, &token](const http::Request& r) { return book.handle(r, srcs, token, &master, &sb, store, dir.hot); };
    if (settingsFile) {                                          // même enchaînement que le moteur Windows : lire, réappliquer, rajouter les périphériques, puis sauvegarder en continu
        std::ifstream in(settingsFile, std::ios::binary); std::stringstream ss; ss << in.rdbuf(); store = settings::Store::parse(ss.str());
        store.beginWaiting(); dir.waitingApps = [] { return store.waitingNames(); }; dir.forgetWaiting = [](const std::string& x) { return store.forgetByName(x); };
        store.applyMaster(srcs, token, &master); store.applyPads(srcs, token, &sb); store.applyAuto(autoAdd);
        for (size_t i = 0; i < srcs.size(); ++i) store.applyTo(i, srcs, token, &master, &sb);
        for (const settings::Entry* e : store.devicesToRestore()) { const std::string dk = e->devKey; dir.add("device", dk, ""); }
        for (const std::string& exe : store.waitingNames()) if (addOffline(exe)) store.resolve(exe);   // les pistes de la veille réapparaissent, programme ouvert ou non
        std::thread([settingsFile, &srcs] {
            std::string last = store.text();
            for (;;) {
                std::this_thread::sleep_for(std::chrono::milliseconds(200));
                std::lock_guard<std::mutex> g(srcMx); store.capture(srcs, &master, &sb); store.captureAuto(autoAdd);
                const std::string t = store.text(); if (t == last) continue;
                { std::ofstream o(std::string(settingsFile) + ".tmp", std::ios::binary | std::ios::trunc); o << t; }
                std::rename((std::string(settingsFile) + ".tmp").c_str(), settingsFile); last = t;
            }
        }).detach();
    }
    std::thread([&srcs, &token, settingsFile, fakeIconOf = fakeIcon] {                       // même politique que le moteur Windows, mais un « passage » toutes les 100 ms
        for (;;) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            std::lock_guard<std::mutex> g(srcMx);
            {                                                                // pistes en historique : programme fermé ou mort = silencieuse ; programme de retour = rebranchée toute seule
                const std::vector<api::Candidate> apps = dir.apps();
                for (Added& d : added) {
                    if (d.kind != "app" || addGone[d.id - 3]) continue;
                    api::Source& o = srcs[d.id]; const std::string exe = api::lowerAscii(o.origName.empty() ? o.name : o.origName);
                    if (!d.key.empty() && !deadProc.count(d.key)) { addOff[d.id - 3] = false; continue; }
                    addOff[d.id - 3] = true;
                    for (const api::Candidate& c : apps) if (c.key != "6262" && !deadProc.count(c.key) && !c.added && api::lowerAscii(c.name) == exe) { d.key = c.key; o.key = c.key; o.hasIcon = !fakeIconOf(c.key).empty(); o.icon = [fakeIconOf, k = c.key] { return fakeIconOf(k); }; addOff[d.id - 3] = false; break; }
                }
            }
            std::vector<autoadd::AliveApp> alive;
            for (const Added& d : added) if (d.kind == "app" && !addGone[d.id - 3]) { const api::Source& sr = srcs[d.id]; { const std::string ex = api::lowerAscii(sr.origName.empty() ? sr.name : sr.origName); if (addOff[d.id - 3].load()) alive.push_back({"hors-ligne:" + ex, ex, true}); else alive.push_back({d.key, ex, !deadProc.count(d.key)}); } }
            for (const autoadd::Action& a : policy.poll(autoAdd, dir.apps(), alive)) {
                if (!a.replaceKey.empty()) for (const Added& d : added) if (d.kind == "app" && d.key == a.replaceKey && !addGone[d.id - 3]) dir.remove(d.id);
                const std::string e = dir.add("app", a.key, ""); if (e.empty()) policy.added(); else policy.failed(a.key);
            }
        }
    }).detach();
    // Diagnostic des lecteurs, comme celui que le moteur Windows fournit pour chaque source (valeurs fixes de test)
    for (size_t i = 0; i < srcs.size() && i < 2; ++i)
        srcs[i].drift = [i] { return std::string(i == 0 ? "{\"head\":{\"catchups\":2242,\"dropped_ms\":60500.0,\"underruns\":0,\"left_min_ms\":0.4,\"left_max_ms\":33.1,\"ppm\":-120.0},\"stream\":{\"catchups\":0,\"dropped_ms\":0.0,\"underruns\":0,\"left_min_ms\":8.0,\"left_max_ms\":12.5,\"ppm\":35.0}}"
                                                       : "{\"head\":{\"catchups\":0,\"dropped_ms\":0.0,\"underruns\":0,\"left_min_ms\":0.0,\"left_max_ms\":10.0,\"ppm\":0.0},\"stream\":{\"catchups\":1,\"dropped_ms\":27.0,\"underruns\":2,\"left_min_ms\":7.0,\"left_max_ms\":40.0,\"ppm\":-300.0}}"); };
    if (const char* hm = std::getenv("SORIQ_FAKE_HEALTH")) {   // simule les cycles audio. clean : tout va bien ; spike : un cycle du casque trop long toutes les 300 mesures (plugins VST3) ;
        const std::string mode = hm;                              // jitter : réveils irréguliers mais marge toujours positive ; dry : jitter + un trou de la carte son toutes les 200 mesures
        std::thread([mode] {
            const bool spike = mode == "spike", jitter = mode == "jitter" || mode == "dry", dry = mode == "dry";
            double now = 1000.0; unsigned n = 0, tick = 0;     // temps simulé : exactement 3 ms entre deux cycles (sauf jitter), donc aucun « réveil en retard » dû au hasard de la machine de test
            for (;;) {
                std::this_thread::sleep_for(std::chrono::milliseconds(3)); now += 0.003; ++n;
                if (jitter && n % 4 == 0) now += 0.006;                                       // un réveil sur quatre arrive 9 ms après le précédent (3 périodes)
                const bool bad = spike && (n % 300 == 0);
                master.healthHead.begin(now, 3.0); master.healthHead.mark(health::kPull, now + 0.0001); master.healthHead.mark(health::kChain, now + 0.0003);
                master.healthHead.mark(health::kVst, now + (bad ? 0.0036 : 0.0005)); master.healthHead.mark(health::kOut, now + (bad ? 0.0037 : 0.0006)); master.healthHead.end(now + (bad ? 0.0037 : 0.0006));
                if (jitter && n > 10) master.healthHead.noteLead(dry && n % 200 == 0 ? -4.0 : 2.5);
                master.healthStream.begin(now, 10.0); master.healthStream.mark(health::kPull, now + 0.0002); master.healthStream.mark(health::kNoise, now + 0.0009); master.healthStream.mark(health::kOut, now + 0.0011); master.healthStream.end(now + 0.0011);
                if (++tick % 333 == 0) { master.healthHead.roll(); master.healthStream.roll(); }
            }
        }).detach();
    }
    int ls = socket(AF_INET, SOCK_STREAM, 0); int one = 1; setsockopt(ls, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
    sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons((uint16_t)port); a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(ls, (sockaddr*)&a, sizeof a) != 0 || listen(ls, 8) != 0) { std::perror("bind"); return 1; }
    std::printf("READY %d\n", port); std::fflush(stdout);
    for (;;) {
        int c = accept(ls, nullptr, nullptr); if (c < 0) continue;
        if (nowMs() < downUntilMs.load()) { shutdown(c, SHUT_RDWR); close(c); continue; }   // moteur « en cours de redémarrage » : plus de réponse
        const std::string raw = http::readRaw([c](char* b, size_t cap) { return (int)recv(c, b, cap, 0); }, token);   // comme le moteur Windows : corps lu seulement pour l'envoi d'un son
        const http::Request rq = http::parse(raw);
        api::Response r;
        if (rq.ok && rq.path == "/test/audio_fail") { audioFail = 1; r = api::Response{200, "{\"ok\":true}"}; const std::string o3 = api::serialize(r); send(c, o3.data(), o3.size(), 0); shutdown(c, SHUT_RDWR); close(c); continue; }
        if (rq.ok && rq.path == "/test/cables" && rq.query.count("n")) { cableMode = std::atoi(rq.query.at("n").c_str()); r = api::Response{200, "{\"ok\":true}"}; const std::string o5 = api::serialize(r); send(c, o5.data(), o5.size(), 0); shutdown(c, SHUT_RDWR); close(c); continue; }
        if (rq.ok && rq.path == "/test/quits") { r = api::Response{200, "{\"count\":" + std::to_string(quitCount.load()) + "}"}; const std::string o4 = api::serialize(r); send(c, o4.data(), o4.size(), 0); shutdown(c, SHUT_RDWR); close(c); continue; }
        if (rq.ok && rq.path == "/test/restarts") { r = api::Response{200, "{\"count\":" + std::to_string(restartCount.load()) + "}"}; const std::string o2 = api::serialize(r); send(c, o2.data(), o2.size(), 0); shutdown(c, SHUT_RDWR); close(c); continue; }
        if (rq.ok && rq.path == "/test/level" && rq.query.count("v")) { micLevel = std::atof(rq.query.at("v").c_str()); r = api::Response{200, "{\"ok\":true}"}; }
        else if (rq.ok && rq.path == "/test/micout" && rq.query.count("v")) { master.micOut = static_cast<float>(std::atof(rq.query.at("v").c_str())); r = api::Response{200, "{\"ok\":true}"}; }
        else if (rq.ok && rq.path == "/test/active" && rq.query.count("key")) { std::lock_guard<std::mutex> g(srcMx); playing[rq.query.at("key")] = rq.query.count("v") && rq.query.at("v") == "1"; r = api::Response{200, "{\"ok\":true}"}; }
        else if (rq.ok && rq.path == "/test/proc" && rq.query.count("key")) { std::lock_guard<std::mutex> g(srcMx); if (rq.query.count("alive") && rq.query.at("alive") == "1") deadProc.erase(rq.query.at("key")); else deadProc.insert(rq.query.at("key")); r = api::Response{200, "{\"ok\":true}"}; }
        else r = api::handle(rq, srcs, token, 0.0, 0.0, &master, &sb, &ui, &dir, &srcMx);
        const std::string out = api::serialize(r);
        send(c, out.data(), out.size(), 0); shutdown(c, SHUT_RDWR); close(c);
    }
}
