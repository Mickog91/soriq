// Moteur v0.13 : sources ajoutées À CHAUD (une application ou un jeu par capture de processus, ou un périphérique d'entrée), retirables, via /v1/apps, /v1/devices, /v1/sources/add et /v1/sources/N/remove.
// Moteur v0.6 (soundboard : --pads DOSSIER, touches 1-9) ; v0.5 (effets natifs : gate, égaliseur, compresseur + limiteur de sortie ; avant : v0.2 jalon 1b) : PLUSIEURS sources -> casque + stream, un envoi par source vers chaque sortie.
//   Source 1 (le micro)  : WASAPI EXCLUSIF 3 ms, chemin court vers le casque.
//   Autres sources (--src, ex. un câble virtuel où jouent ta musique/ton jeu) : WASAPI partagé, file plus large.
//   --tone ajoute une source de test (sinus 440 Hz) pour vérifier le mélange sans aucun câble.
//   Casque : exclusif ; Stream : partagé vers une sortie virtuelle (ex. « CABLE In »).
// Touches : Tab = source suivante ; ↑/↓ volume casque de la source ; ←/→ volume stream ; m/s = muet casque/stream ;
//          1-9 = lancer le pad n, 0 = tout arrêter ;
//          g/e/c = gate / égaliseur / compresseur de la source ; n = voix nette (IA) ; v = changeur de voix, p = préréglage suivant (femme / homme grave / très grave) ; o = écho ; r = réverb ; h = m'entendre avec écho + réverb dans le casque ; w = m'entendre avec ma voix changée (+50 ms dans le casque) ; l = limiteur de sortie ; q = quitter.
// Réutilise temporairement les fonctions de ../../spike0/spike0.cpp. NON TESTÉ sur Windows : compile seulement.
#define main spike0_main_unused
#include "../../spike0/spike0.cpp"
#undef main
#include <filesystem>
#include <tlhelp32.h>
#include <conio.h>
#include <audiopolicy.h>
#include <shellapi.h>
#include <map>
#include <deque>
#include <mutex>
#include <memory>
#include <set>
#include <winsock2.h>
#include <chrono>
#include "../core/mixer.hpp"
#include "../core/fx.hpp"
#include "../core/pad_loader.hpp"
#include "../core/api.hpp"
#include "../core/ui_page.hpp"
#include "../core/denoise.hpp"
#include "../core/voicechange.hpp"
#include "../core/feedback_guard.hpp"
#include "../core/png.hpp"
#include "../core/settings.hpp"
#include "../core/trackeq.hpp"
#include "../core/autoadd.hpp"
#include "../core/apptree.hpp"
#include "../core/audio_health.hpp"
#include "../core/rt_thread.hpp"
#include "../core/audio_gate.hpp"
#include "../core/device_link.hpp"
#include "../core/obs_feed.hpp"
#include "../core/ducker.hpp"
#include "../core/profiles.hpp"
#include "vsteditor.hpp"   // VST3 : fenêtre du plugin, examen à part, fil principal (v0.18)
#include "popup.hpp"       // popups « débranché / reconnecté / nouveau périphérique » (v0.67)
#include "hotkeys.hpp"     // raccourcis clavier globaux (v0.68)
#include "../core/hotkey_actions.hpp"
#include "updater.hpp"     // mise à jour depuis l’application (v0.70)

using namespace soriq;

struct EngineArgs {
    std::string mic, head, stream, obs;                // obs : 2e sortie stream (2e câble virtuel), vide = pas de 2e sortie
    std::string vod;                                   // sortie VOD (encore un câble virtuel) : le live sans les pistes retirées de la VOD
    std::vector<std::string> srcs;
    bool tone = false;
    double streamTarget = 480.0, headTarget = 0.0, srcTarget = 480.0, headMs = 3.0;
    int apiPort = 17900; bool noApi = false, noSave = false;
    std::string settingsFile;                          // réglages sauvegardés (par défaut : soriq-reglages.txt à côté du .exe)
    std::string pads;                                  // dossier de sons .wav pour le soundboard
};

static EngineArgs parseEngineArgs(int argc, char** argv) {
    EngineArgs a;
    for (int i = 2; i < argc; ++i) {
        const std::string k = argv[i];
        if (k == "--tone") { a.tone = true; continue; }
        if (k == "--no-api") { a.noApi = true; continue; }
        if (k == "--no-save") { a.noSave = true; continue; }
        if (i + 1 >= argc) break;
        const std::string v = argv[++i];
        if (k == "--mic") a.mic = v; else if (k == "--head") a.head = v; else if (k == "--stream") a.stream = v; else if (k == "--obs") a.obs = v;
        else if (k == "--vod") a.vod = v;
        else if (k == "--src") a.srcs.push_back(v);
        else if (k == "--stream-target") a.streamTarget = std::atof(v.c_str());
        else if (k == "--head-target") a.headTarget = std::atof(v.c_str());
        else if (k == "--src-target") a.srcTarget = std::atof(v.c_str());
        else if (k == "--head-ms") a.headMs = std::atof(v.c_str());
        else if (k == "--pads") a.pads = v;
        else if (k == "--settings") a.settingsFile = v;
        else if (k == "--api-port") a.apiPort = std::atoi(v.c_str());
    }
    return a;
}

// Flux de capture d'une source ajoutée à chaud : un périphérique d'entrée, ou le son d'UNE application (capture par processus, Windows 10 2004 et plus).
struct DynCap {
    IAudioClient* client = nullptr; IAudioCaptureClient* cap = nullptr; HANDLE event = nullptr;
    int ch = 2; bool isFloat = true;
};
static void closeDyn(DynCap& d) {
    if (d.client) d.client->Stop();
    safeRelease(d.cap); safeRelease(d.client);
    if (d.event) { CloseHandle(d.event); d.event = nullptr; }
}

struct Source {
    std::string name;
    bool exclusive = false, isTone = false;
    StripSends sends;
    FxParams fx;                                   // réglages des effets (écrits par l'API et les touches)
    TrackEqParams teq;                             // égaliseur de la piste (applications et périphériques) : écrit par l'API
    TrackEq teqH, teqS;                            // un filtre par chemin : casque et stream gardent chacun leur état
    FxChain chainH, chainS;                        // une chaîne par chemin : casque et stream ont chacun leur état interne
    VoiceChanger voiceS;                           // changeur de voix du stream (+50 ms quand il est allumé, 0 sinon)
    VoiceChanger voiceH;                           // le même pour le casque, seulement si « m'entendre avec ma voix changée » (+50 ms dans le casque)
    VoiceDenoiser nrS;                             // anti-bruit de voix : stream seulement (+20 ms sur ce chemin, 0 dans le casque)
    Stream cs; ExclFmt cf;
    RingBuffer ringH{1 << 14}, ringS{1 << 14};
    std::unique_ptr<ProducerClock> clkH, clkS;
    std::unique_ptr<DriftReader> readH, readS;
    std::unique_ptr<SmoothGain> gainH, gainS;
    std::atomic<unsigned long> overH{0}, overS{0};
    float routeS = 1.f, routeO = 1.f, routeV = 1.f;   // rampes de routage vers les sorties vocal, live et VOD (fil stream seulement)
    std::atomic<double> peak{0.0};
    std::atomic<double> level{0.0};   // niveau d'entrée qui retombe (≈150 ms) : pour l'interface web, ne s'efface jamais
    double targetH = 0, targetS = 480;
    bool startedH = false, startedS = false, warmH = false, warmS = false;
    double tStartH = 0, tStartS = 0;
    float phaseH = 0.f, phaseS = 0.f;   // sinus du test, un par chemin
    // sources ajoutées à chaud : jamais libérées tant que les fils audio tournent ; « removed » les fait sauter, c'est tout
    std::atomic<bool> removed{false};
    std::string kind = "mic", key;      // kind : mic | device | app | test ; key : identifiant du périphérique ou numéro de processus
    bool removable = false;
    std::string iconUri;                // logo de l'application (« data:image/png;base64,… »), écrit une fois avant la publication de la source
    DynCap dc; std::thread capThread;
    std::string otherKey, otherName; int otherStreak = 0;   // l'appli est muette alors qu'un autre processus du même programme joue (sous srcMx) : processus proposé, et nombre de passages de suite
    std::atomic<bool> offline{false};   // piste d'application gardée en historique : son programme est fermé (rien n'est capté, la piste reste silencieuse) ; repasse à faux dès qu'il revient
    std::atomic<bool> stopCap{false};   // demande d'arrêt du fil de capture seul (rattachement à un nouveau processus), sans retirer la source
    // périphérique débranché : la piste est silencieuse (lost) ; au retour, chaque chemin vide sa file et se recale (rejoinH / rejoinS)
    std::atomic<bool> lost{false}, rejoinH{false}, rejoinS{false}, back{false};   // back : revenu après une coupure (ne doit plus faire taire le casque le temps de se remplir)
    std::atomic<bool> capBroken{false};          // Windows a invalidé le flux de capture (pistes ajoutées à chaud)
    LinkWatch watch; std::set<std::string> known;   // pistes « périphérique » : surveillance (fil principal, sous srcMx)
    bool announced = false;                         // son débranchement a été annoncé par un popup
    ~Source() { closeDyn(dc); }
};

// Windows signale ainsi qu'un flux ne vaut plus rien : périphérique retiré, format changé dans les réglages Windows, service audio relancé.
static bool isGone(HRESULT h) { return h == (HRESULT)0x88890004L /*DEVICE_INVALIDATED*/ || h == (HRESULT)0x88890026L /*RESOURCES_INVALIDATED*/ || h == (HRESULT)0x88890010L /*SERVICE_NOT_RUNNING*/; }

// Un périphérique ouvert par le moteur (micro, casque, sorties, entrées --src), surveillé pour être rouvert s'il est débranché.
struct Link {
    const char* role = ""; std::string id, name; IMMDevice* dev = nullptr;
    Stream* st = nullptr; ExclFmt* ef = nullptr;      // ef non nul : flux exclusif
    bool capture = false; Source* src = nullptr;      // src : la piste alimentée (entrées seulement)
    LinkWatch watch; std::set<std::string> known;     // known : périphériques présents au dernier passage où tout allait bien
    AudioGate gate; std::atomic<bool> broken{false};  // gate : gare LE fil audio de ce lien pendant la fermeture / réouverture, les autres continuent
    bool open = true;
    bool announced = false;                          // son débranchement a été annoncé par un popup
};

// Table des sources lues par les fils casque et stream : taille fixe, jamais déplacée. On ajoute en écrivant le pointeur PUIS le compteur.
constexpr size_t kMaxSlots = 96;
static std::atomic<Source*> gSlots[kMaxSlots];
static std::atomic<size_t> gSlotCount{0};

// Lit n images de la source pour un chemin ; renvoie false si la file n'est pas encore prête (la source est muette).
// Début de chaque fil audio : classe « Pro Audio » de Windows (priorité temps réel) + nombres dénormalisés traités comme zéro (sinon une queue d'écho, un filtre ou un plugin
// qui s'éteint peut d'un coup coûter 10 à 100 fois plus de calcul et dépasser le tampon de 3 ms du casque).
static void audioThreadInit() { setRealtimePriority(); flushDenormalsToZero(); }

// Windows ralentit volontairement les programmes qu'il juge « en arrière-plan » (économie d'énergie : réveils regroupés, horloge à 15,6 ms).
// Pour un moteur audio c'est exactement ce qu'il ne faut pas : on demande l'inverse (fonctions chargées à l'exécution : absentes de certains Windows / en-têtes).
static const char* windowsNoThrottle() {
    typedef struct { ULONG Version; ULONG ControlMask; ULONG StateMask; } PowerThrottle;
    typedef BOOL (WINAPI *SetProcInfo)(HANDLE, int, LPVOID, DWORD);
    typedef UINT (WINAPI *TimeBegin)(UINT);
    bool throttleOff = false, timerOk = false;
    if (HMODULE k = GetModuleHandleW(L"kernel32.dll")) {
        if (SetProcInfo f = reinterpret_cast<SetProcInfo>(reinterpret_cast<void*>(GetProcAddress(k, "SetProcessInformation")))) {
            PowerThrottle pt{1, 0x1 | 0x4, 0};          // version 1 ; contrôle : vitesse d'exécution (0x1) + résolution du minuteur (0x4) ; état 0 = « ne pas brider »
            throttleOff = f(GetCurrentProcess(), 4 /*ProcessPowerThrottling*/, &pt, sizeof pt) != 0;
        }
    }
    if (HMODULE w = LoadLibraryW(L"winmm.dll")) {
        if (TimeBegin tb = reinterpret_cast<TimeBegin>(reinterpret_cast<void*>(GetProcAddress(w, "timeBeginPeriod")))) timerOk = tb(1) == 0;   // minuteur à 1 ms tant que le moteur tourne
    }
    return throttleOff && timerOk ? "anti-étranglement Windows actif, minuteur 1 ms" : throttleOff ? "anti-étranglement Windows actif (minuteur 1 ms refusé)" : timerOk ? "minuteur 1 ms actif (anti-étranglement non accepté par ce Windows)" : "réglages anti-étranglement non acceptés par ce Windows";
}

static const char* gThrottleMsg = "";
static std::atomic<bool> gRestartRequested{false};   // la page (ou le deck) a demandé « Redémarrer le moteur audio » : le moteur s'arrête proprement, puis se relance lui-même
static const char* const kSoriqVersion = "0.70";   // la même que installer/soriq.nsi et win/soriq.rc
static std::atomic<bool> gQuitRequested{false};        // mode application : « Quitter » dans le menu de la zone de notification
static bool (*gWindowMaximize)() = nullptr;                  // renseigné par le mode application (appmode.hpp) : agrandit la fenêtre de l'interface
static std::atomic<unsigned> gNavId{0}; static std::atomic<DWORD> gNavTick{0};   // clic sur un popup « nouveau périphérique » : la page ouvre les Réglages
static std::string gHotkeyPath;                       // mode application : fichier des raccourcis clavier, à côté de soriq.ini
static std::function<void()> gShowWindow;             // mode application : ouvrir la fenêtre Soriq (raccourci clavier)
static std::function<void(bool)> gSaveLanguage;   // mode application : écrit « langue= » dans soriq.ini
static bool gAppMode = false;                                // mode application : pas de console visible, réglages dans soriq.ini
static std::function<std::string()> gAppConfigGet;                                                    // mode application : lecture des réglages de démarrage (JSON)
static std::function<std::string(const std::map<std::string, std::string>&)> gAppConfigSet;   // … et écriture (soriq.ini, démarrage avec Windows)

// Relance le même programme avec la même ligne de commande (mêmes appareils, mêmes réglages). À appeler APRÈS la fermeture des flux audio (carte son en exclusif) et du port de l'API.
// Redémarrage LÉGER de l'audio (bouton « Redémarrer l'audio » de la page et du deck) : les fils audio se garent,
// les flux Windows sont fermés puis rouverts, les files remises en phase, puis tout repart. Le programme, la page, le jeton et les plugins ne bougent pas.
static AudioGate gGate;
static std::atomic<bool> gSoftRestartRequested{false};
static std::atomic<int> gArState{0};            // 0 repos, 1 en cours, 2 fini, 3 échec (le moteur se relance alors entièrement)
static std::atomic<unsigned> gArCount{0};
static std::atomic<int> gArLastMs{0};
static std::mutex gArMx; static std::string gArMsg;
static std::string audioRestartJson() {
    static const char* names[4] = {"idle", "running", "done", "failed"};
    std::string m; { std::lock_guard<std::mutex> g(gArMx); m = gArMsg; }
    const int st = gArState.load();
    return std::string("{\"state\":\"") + names[st >= 0 && st < 4 ? st : 0] + "\",\"count\":" + std::to_string(gArCount.load()) + ",\"last_ms\":" + std::to_string(gArLastMs.load()) + ",\"message\":\"" + http::jsonEscape(m) + "\"}";
}

static bool relaunchSelf(bool newConsole) {
    wchar_t exe[2048]; const DWORD n = GetModuleFileNameW(nullptr, exe, 2048); if (n == 0 || n >= 2048) return false;
    std::wstring cmd = GetCommandLineW();
    SetEnvironmentVariableW(L"SORIQ_RESTARTED", L"1");              // le nouveau moteur patiente un peu si le port de l'API n'est pas encore libéré
    STARTUPINFOW si{}; si.cb = sizeof si; PROCESS_INFORMATION pi{};
    if (!CreateProcessW(exe, &cmd[0], nullptr, nullptr, FALSE, newConsole ? CREATE_NEW_CONSOLE : (gAppMode ? CREATE_NO_WINDOW : 0), nullptr, nullptr, &si, &pi)) return false;
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess); return true;
}

// Diagnostic « Rattrapages par source » : état des deux lecteurs d'une source (lus sans verrou : simples compteurs, lecture approximative acceptée).
static std::string driftReaderJson(const DriftStats& st, double sr) {
    char b[320];
    const bool any = st.maxLeft >= st.minLeft;
    std::snprintf(b, sizeof b, "{\"catchups\":%lu,\"dropped_ms\":%.1f,\"underruns\":%lu,\"left_min_ms\":%.2f,\"left_max_ms\":%.2f,\"ppm\":%.1f}",
                  st.catchups, st.droppedFrames * 1000.0 / sr, st.underruns, any ? st.minLeft * 1000.0 / sr : 0.0, any ? st.maxLeft * 1000.0 / sr : 0.0, (st.lastRatio - 1.0) * 1e6);
    return b;
}
static std::string driftSourceJson(const Source* s, double sr) {
    if (!s || !s->readH || !s->readS) return "{\"head\":{\"catchups\":0,\"dropped_ms\":0,\"underruns\":0,\"left_min_ms\":0,\"left_max_ms\":0,\"ppm\":0},\"stream\":{\"catchups\":0,\"dropped_ms\":0,\"underruns\":0,\"left_min_ms\":0,\"left_max_ms\":0,\"ppm\":0}}";
    return "{\"head\":" + driftReaderJson(s->readH->stats(), sr) + ",\"stream\":" + driftReaderJson(s->readS->stats(), sr) + "}";
}

static bool pull(Source& s, bool head, UINT32 n, std::vector<float>& tmp) {
    tmp.assign(n, 0.f);
    if (s.isTone) {
        float& ph = head ? s.phaseH : s.phaseS;
        for (UINT32 i = 0; i < n; ++i) { tmp[i] = 0.5f * std::sin(ph); ph += 2.f * 3.14159265f * 440.f / 48000.f; if (ph > 6.2831853f) ph -= 6.2831853f; }
        s.peak.store(0.5); s.level.store(0.5);
        return true;
    }
    if (s.lost.load()) { s.level.store(0.0); return true; }   // débranchée : silence (la piste reste dans le mélange, le casque n'est pas coupé)
    RingBuffer& ring = head ? s.ringH : s.ringS;
    DriftReader& rd = head ? *s.readH : *s.readS;
    bool& started = head ? s.startedH : s.startedS; bool& warm = head ? s.warmH : s.warmS; double& t0 = head ? s.tStartH : s.tStartS;
    const double target = head ? s.targetH : s.targetS;
    if ((head ? s.rejoinH : s.rejoinS).exchange(false)) { started = false; warm = false; rd.resync(qpcNowSeconds()); }
    if (!started) {
        if (ring.available() < n + (UINT32)target + 40) return s.back.load();
        started = true; t0 = qpcNowSeconds();
    }
    rd.read(tmp.data(), n, qpcNowSeconds());
    if (!warm && qpcNowSeconds() - t0 > 2.0) { rd.clearStats(); warm = true; }
    return true;
}

static std::atomic<long long> gBusyHeadNs{0}, gBusyStreamNs{0};   // temps passé à calculer dans chaque fil audio (pour la « charge » affichée)
struct BusyTimer {                                                 // mesure la durée d'un tour de boucle, même quand il sort par `continue`
    std::atomic<long long>& acc; std::chrono::steady_clock::time_point t0 = std::chrono::steady_clock::now();
    explicit BusyTimer(std::atomic<long long>& a) : acc(a) {}
    ~BusyTimer() { acc += std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - t0).count(); }
};
static std::atomic<double> gOutHead{0.0}, gOutStream{0.0};   // crêtes réellement écrites dans les tampons de sortie


extern "C" BOOLEAN NTAPI SystemFunction036(PVOID buffer, ULONG length);   // RtlGenRandom : octets aléatoires du système (jeton)

static std::string makeToken() {
    unsigned char b[16] = {0};
    if (!SystemFunction036(b, sizeof b)) return "";            // pas de hasard sûr : pas de jeton, donc API refusée
    static const char* hx = "0123456789abcdef"; std::string t;
    for (unsigned char c : b) { t += hx[c >> 4]; t += hx[c & 15]; }
    return t;
}



// ---------------------------------------------------------------------------------------------------------------------
// Sources ajoutées à chaud : outils COM (appelés depuis les fils de l'API, qui ne sont pas initialisés pour COM)
struct ComScope { bool ok = false; ComScope() { ok = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED)); } ~ComScope() { if (ok) CoUninitialize(); } };
static std::wstring widen(const std::string& s) {
    if (s.empty()) return L"";
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring w((size_t)(n > 0 ? n : 0), L'\0'); if (n > 0) MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], n);
    return w;
}
static std::string hexHr(HRESULT h) { char b[24]; std::snprintf(b, sizeof b, "0x%08lX", (unsigned long)h); return b; }
static std::string friendlyName(IMMDevice* d) {
    std::string name = TR("(sans nom)", "(no name)"); IPropertyStore* ps = nullptr;
    if (SUCCEEDED(d->OpenPropertyStore(STGM_READ, &ps)) && ps) {
        PROPVARIANT v; PropVariantInit(&v);
        if (SUCCEEDED(ps->GetValue(PKEY_Device_FriendlyName, &v)) && v.vt == VT_LPWSTR) name = narrow(v.pwszVal);
        PropVariantClear(&v);
    }
    safeRelease(ps); return name;
}
// Identifiants et noms des périphériques dans les états voulus (actifs, ou débranchés). Faux si Windows ne répond pas.
static bool listIds(IMMDeviceEnumerator* en, EDataFlow flow, DWORD states, std::vector<EndpointId>& out) {
    IMMDeviceCollection* coll = nullptr; if (FAILED(en->EnumAudioEndpoints(flow, states, &coll)) || !coll) return false;
    UINT n = 0; coll->GetCount(&n);
    for (UINT i = 0; i < n; ++i) {
        IMMDevice* d = nullptr; if (FAILED(coll->Item(i, &d)) || !d) continue;
        LPWSTR id = nullptr; if (SUCCEEDED(d->GetId(&id)) && id) { out.push_back({narrow(id), friendlyName(d)}); CoTaskMemFree(id); }
        safeRelease(d);
    }
    safeRelease(coll); return true;
}
// Le périphérique d'un réglage, au lancement. S'il n'est pas branché, rend une fiche sans « dev » (nom et identifiant repris de la liste des
// débranchés de Windows quand il y figure) : Soriq démarre sans lui et la surveillance l'ouvrira à son retour. Faux : nom ambigu.
static bool pickAtLaunch(IMMDeviceEnumerator* en, const std::vector<Endpoint>& active, EDataFlow flow, const std::string& wanted, const char* what, Endpoint& out) {
    const int i = resolveEndpoint(active, -1, wanted, what);
    if (i >= 0) { out = active[(size_t)i]; return true; }
    std::vector<EndpointId> ids; for (const auto& e : active) ids.push_back({e.id, e.name});
    const int k = findConfigured(wanted, ids);
    if (k >= 0) { out = active[(size_t)k]; return true; }      // même périphérique, autre prise USB
    if (k == -2) return false;
    std::vector<EndpointId> gone; listIds(en, flow, DEVICE_STATE_DISABLED | DEVICE_STATE_NOTPRESENT | DEVICE_STATE_UNPLUGGED, gone);
    out = Endpoint{}; out.name = wanted;
    const int g = findConfigured(wanted, gone);
    if (g >= 0) { out.id = gone[(size_t)g].id; out.name = gone[(size_t)g].name; }
    std::printf("[!] %s « %s » : pas branché. Soriq démarre sans et l'ouvrira dès qu'il sera là.\n", what, out.name.c_str());
    return true;
}
// Le programme tourne-t-il encore ? (une source application dont le programme s'est arrêté ne reçoit plus rien : l'ajout automatique la remplace à la relance)
static bool processRunning(DWORD pid) {
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid); if (!h) return false;
    DWORD code = 0; const BOOL ok = GetExitCodeProcess(h, &code); CloseHandle(h);
    return ok && code == STILL_ACTIVE;
}
// Un programme qui tourne (même sans session audio ouverte) : on retrouve son processus « racine » (celui dont le parent n'est pas le même programme).
// La capture par application suit tout l'arbre des processus : Spotify, Discord ou un jeu reviennent donc tout de suite, même s'ils n'ont encore rien joué.
static DWORD findRunningRoot(const std::string& exeLower) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); if (snap == INVALID_HANDLE_VALUE) return 0;
    std::vector<std::pair<DWORD, DWORD>> same; PROCESSENTRY32W pe{}; pe.dwSize = sizeof pe;
    if (Process32FirstW(snap, &pe)) do {
        std::string n = narrow(pe.szExeFile); for (char& c : n) c = (char)std::tolower((unsigned char)c);
        if (n == exeLower && pe.th32ProcessID > 4 && pe.th32ProcessID != GetCurrentProcessId()) same.push_back({pe.th32ProcessID, pe.th32ParentProcessID});
    } while (Process32NextW(snap, &pe));
    CloseHandle(snap);
    DWORD best = 0;
    for (const auto& x : same) {
        bool parentSame = false; for (const auto& y : same) if (y.first == x.second) parentSame = true;
        if (!parentSame && (best == 0 || x.first < best)) best = x.first;
    }
    return best;
}
static std::string processExeName(DWORD pid) {
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid); if (!h) return "";
    wchar_t buf[MAX_PATH]; DWORD n = MAX_PATH; std::string r;
    if (QueryFullProcessImageNameW(h, 0, buf, &n)) { const std::wstring p(buf, n); const size_t k = p.find_last_of(L"\\/"); r = narrow((k == std::wstring::npos ? p : p.substr(k + 1)).c_str()); }
    CloseHandle(h); return r;
}
static std::wstring processExePath(DWORD pid) {
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid); if (!h) return L"";
    wchar_t buf[MAX_PATH * 2]; DWORD n = MAX_PATH * 2; std::wstring r;
    if (QueryFullProcessImageNameW(h, 0, buf, &n)) r.assign(buf, n);
    CloseHandle(h); return r;
}
// Logo d'une application : l'icône du fichier .exe (celle que l'Explorateur affiche), convertie en PNG. Vide si Windows n'en donne pas.
// Les icônes modernes ont un canal alpha ; les anciennes n'ont qu'un masque noir/blanc, qu'on traduit en transparence.
static std::string extractExeIcon(const std::wstring& path) {
    if (path.empty()) return "";
    ComScope com;
    SHFILEINFOW fi{}; if (!SHGetFileInfoW(path.c_str(), 0, &fi, sizeof fi, SHGFI_ICON | SHGFI_LARGEICON) || !fi.hIcon) return "";
    std::string out; ICONINFO ii{};
    if (GetIconInfo(fi.hIcon, &ii)) {
        BITMAP bm{};
        if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof bm, &bm) && bm.bmWidth > 0 && bm.bmWidth <= 64 && bm.bmHeight > 0 && bm.bmHeight <= 64) {
            const int w = bm.bmWidth, hh = bm.bmHeight;
            std::vector<uint8_t> col((size_t)w * hh * 4, 0), msk((size_t)w * hh * 4, 0);
            BITMAPINFO bi{}; bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER); bi.bmiHeader.biWidth = w; bi.bmiHeader.biHeight = -hh; bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
            HDC dc = GetDC(nullptr);
            const bool ok = GetDIBits(dc, ii.hbmColor, 0, (UINT)hh, col.data(), &bi, DIB_RGB_COLORS) == hh;
            const bool haveMask = ii.hbmMask && GetDIBits(dc, ii.hbmMask, 0, (UINT)hh, msk.data(), &bi, DIB_RGB_COLORS) == hh;
            ReleaseDC(nullptr, dc);
            if (ok) {
                bool anyAlpha = false; for (size_t i = 0; i < (size_t)w * hh; ++i) if (col[i * 4 + 3]) { anyAlpha = true; break; }
                for (size_t i = 0; i < (size_t)w * hh; ++i) {
                    const uint8_t b = col[i * 4], g = col[i * 4 + 1], r = col[i * 4 + 2];
                    col[i * 4] = r; col[i * 4 + 1] = g; col[i * 4 + 2] = b;                      // BGRA → RGBA
                    if (!anyAlpha) col[i * 4 + 3] = (haveMask && msk[i * 4] > 127) ? 0 : 255;
                }
                out = img::pngDataUri(col.data(), w, hh);
            }
        }
        if (ii.hbmColor) DeleteObject(ii.hbmColor);
        if (ii.hbmMask) DeleteObject(ii.hbmMask);
    }
    DestroyIcon(fi.hIcon); return out;
}
static std::string exeIconUri(const std::wstring& path) {                    // mémorisé par chemin : l'extraction coûte quelques ms, et la liste est relue à chaque actualisation
    static std::mutex mx; static std::map<std::wstring, std::string> cache;
    { std::lock_guard<std::mutex> g(mx); const auto it = cache.find(path); if (it != cache.end()) return it->second; }
    const std::string uri = extractExeIcon(path);
    std::lock_guard<std::mutex> g(mx); if (cache.size() > 256) cache.clear(); cache[path] = uri; return uri;
}
static bool createEnumerator(IMMDeviceEnumerator** en) {
    return SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(en)));
}

// Micros et autres entrées actifs (clé = identifiant Windows du périphérique).
static std::vector<api::Candidate> listCaptureDevices() {
    std::vector<api::Candidate> out; ComScope com; IMMDeviceEnumerator* en = nullptr; IMMDeviceCollection* coll = nullptr;
    if (!createEnumerator(&en)) return out;
    if (SUCCEEDED(en->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE, &coll))) {
        UINT n = 0; coll->GetCount(&n);
        for (UINT i = 0; i < n; ++i) {
            IMMDevice* d = nullptr; if (FAILED(coll->Item(i, &d)) || !d) continue;
            LPWSTR id = nullptr;
            if (SUCCEEDED(d->GetId(&id)) && id) { api::Candidate c; c.key = narrow(id); c.name = friendlyName(d); c.active = true; out.push_back(c); CoTaskMemFree(id); }
            safeRelease(d);
        }
    }
    safeRelease(coll); safeRelease(en);
    std::sort(out.begin(), out.end(), [](const api::Candidate& a, const api::Candidate& b) { return a.name != b.name ? a.name < b.name : a.key < b.key; });
    return out;
}

// Applications qui ont une session audio (en cours de lecture ou silencieuse), une ligne par processus.
// ---- une application = un arbre de processus (core/apptree.hpp) : on capte la racine, pas celui qui joue ce matin (OBS et son processus de page web, Discord et ses aides...)
static std::string lowerStr(std::string t) { for (char& c : t) c = (char)std::tolower((unsigned char)c); return t; }
static std::vector<std::string> appBaseDirs() {
    std::vector<std::string> v;
    auto env = [&](const char* n, const char* sub) { char b[MAX_PATH * 2]; const DWORD k = GetEnvironmentVariableA(n, b, sizeof b); if (k && k < sizeof b) { std::string t = lowerStr(std::string(b, k)); while (!t.empty() && (t.back() == '\\' || t.back() == '/')) t.pop_back(); if (sub) t += sub; if (!t.empty()) v.push_back(t); } };
    env("ProgramFiles", nullptr); env("ProgramFiles(x86)", nullptr); env("ProgramW6432", nullptr); env("LOCALAPPDATA", nullptr); env("LOCALAPPDATA", "\\programs"); env("APPDATA", nullptr);
    env("ProgramData", nullptr); env("SystemRoot", nullptr); env("SystemRoot", "\\system32"); env("USERPROFILE", nullptr);
    return v;
}
struct ProcView {                                           // une photo des processus, à construire pour un passage (liste, ajout...) ; les détails sont lus à la demande
    std::map<DWORD, std::pair<DWORD, std::string>> snap;    // numéro -> (parent, nom du programme en minuscules)
    std::map<DWORD, apptree::Proc> cache; std::vector<std::string> bases;
    ProcView() {
        bases = appBaseDirs();
        HANDLE h = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); if (h == INVALID_HANDLE_VALUE) return;
        PROCESSENTRY32W pe{}; pe.dwSize = sizeof pe;
        if (Process32FirstW(h, &pe)) do { snap[pe.th32ProcessID] = {pe.th32ParentProcessID, lowerStr(narrow(pe.szExeFile))}; } while (Process32NextW(h, &pe));
        CloseHandle(h);
    }
    const apptree::Proc* get(DWORD pid) {
        auto c = cache.find(pid); if (c != cache.end()) return c->second.pid ? &c->second : nullptr;
        apptree::Proc p; auto s = snap.find(pid);
        if (s != snap.end()) {
            p.pid = pid; p.parent = s->second.first; p.exe = s->second.second;
            HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
            if (h) {
                wchar_t buf[MAX_PATH * 2]; DWORD n = MAX_PATH * 2;
                if (QueryFullProcessImageNameW(h, 0, buf, &n)) { const std::string path = lowerStr(narrow(std::wstring(buf, n).c_str())); const size_t k = path.find_last_of('\\'); p.dir = k == std::string::npos ? std::string() : path.substr(0, k); }
                FILETIME cr, ex, kr, us; if (GetProcessTimes(h, &cr, &ex, &kr, &us)) p.created = ((uint64_t)cr.dwHighDateTime << 32) | cr.dwLowDateTime;
                CloseHandle(h);
            }
        }
        apptree::Proc& slot = cache[pid]; slot = p; return p.pid ? &slot : nullptr;
    }
    apptree::Getter getter() { return [this](uint32_t pid) { return get(pid); }; }
    DWORD root(DWORD pid) { return apptree::appRoot(pid, getter(), bases); }
};
static std::vector<api::Candidate> listAppSessions() {
    std::vector<api::Candidate> out; ComScope com; IMMDeviceEnumerator* en = nullptr; IMMDeviceCollection* coll = nullptr;
    if (!createEnumerator(&en)) return out;
    if (SUCCEEDED(en->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &coll))) {
        UINT nd = 0; coll->GetCount(&nd);
        for (UINT i = 0; i < nd; ++i) {
            IMMDevice* dev = nullptr; if (FAILED(coll->Item(i, &dev)) || !dev) continue;
            IAudioSessionManager2* mgr = nullptr; IAudioSessionEnumerator* se = nullptr; int ns = 0;
            if (SUCCEEDED(dev->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&mgr))) && mgr &&
                SUCCEEDED(mgr->GetSessionEnumerator(&se)) && se && SUCCEEDED(se->GetCount(&ns))) {
                for (int j = 0; j < ns; ++j) {
                    IAudioSessionControl* ctl = nullptr; IAudioSessionControl2* c2 = nullptr;
                    if (SUCCEEDED(se->GetSession(j, &ctl)) && ctl && SUCCEEDED(ctl->QueryInterface(__uuidof(IAudioSessionControl2), reinterpret_cast<void**>(&c2))) && c2) {
                        DWORD pid = 0; AudioSessionState st = AudioSessionStateInactive;
                        if (c2->IsSystemSoundsSession() != S_OK && SUCCEEDED(c2->GetProcessId(&pid)) && pid > 4 && pid != GetCurrentProcessId() && SUCCEEDED(ctl->GetState(&st)) && st != AudioSessionStateExpired) {
                            const std::string key = std::to_string((unsigned long)pid); bool found = false;
                            for (api::Candidate& c : out) if (c.key == key) { c.active = c.active || st == AudioSessionStateActive; found = true; }
                            if (!found) { api::Candidate c; c.key = key; c.name = processExeName(pid); if (c.name.empty()) c.name = "Processus " + key; c.active = st == AudioSessionStateActive; c.icon = exeIconUri(processExePath(pid)); out.push_back(c); }
                        }
                    }
                    safeRelease(c2); safeRelease(ctl);
                }
            }
            safeRelease(se); safeRelease(mgr); safeRelease(dev);
        }
    }
    safeRelease(coll); safeRelease(en);
    {   // une ligne par APPLICATION : les processus d'un même arbre (OBS et son processus de page web, Discord et ses aides) sont réunis sous leur racine, « joue du son » si l'un d'eux joue
        ProcView pv; std::vector<api::Candidate> merged;
        for (const api::Candidate& c : out) {
            const DWORD pid = (DWORD)std::strtoul(c.key.c_str(), nullptr, 10), r = pv.root(pid); const std::string rk = std::to_string((unsigned long)r);
            api::Candidate* m = nullptr; for (api::Candidate& x : merged) if (x.key == rk) { m = &x; break; }
            if (!m) {
                api::Candidate n; n.key = rk;
                if (r == pid) { n.name = c.name; n.icon = c.icon; } else { n.name = processExeName(r); if (n.name.empty()) n.name = c.name; n.icon = exeIconUri(processExePath(r)); }
                merged.push_back(n); m = &merged.back();
            }
            m->active = m->active || c.active;
        }
        out = merged;
    }
    std::sort(out.begin(), out.end(), [](const api::Candidate& a, const api::Candidate& b) { return a.name != b.name ? a.name < b.name : a.key < b.key; });
    return out;
}

static std::string finishDyn(DynCap& d) {
    d.event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    HRESULT h = d.client->SetEventHandle(d.event); if (FAILED(h)) return TR("SetEventHandle a échoué (", "SetEventHandle failed (") + hexHr(h) + ")";
    h = d.client->GetService(__uuidof(IAudioCaptureClient), reinterpret_cast<void**>(&d.cap)); if (FAILED(h)) return TR("GetService a échoué (", "GetService failed (") + hexHr(h) + ")";
    return "";
}

// Périphérique d'entrée en partagé : le format du mixage Windows s'il est en 48 kHz flottant, sinon Windows convertit pour nous (AUTOCONVERTPCM).
static std::string openDeviceCapture(IMMDevice* dev, DynCap& d) {
    auto activate = [&](IAudioClient** c) { return dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(c)); };
    HRESULT h = activate(&d.client); if (FAILED(h) || !d.client) return TR("ce périphérique ne s'ouvre pas (", "this device will not open (") + hexHr(h) + TR(") : est-il utilisé en exclusif par un autre programme ?", "): is another program using it in exclusive mode?");
    REFERENCE_TIME defP = 0, minP = 0; d.client->GetDevicePeriod(&defP, &minP);
    WAVEFORMATEX* mix = nullptr; h = d.client->GetMixFormat(&mix);
    h = E_FAIL;
    if (mix && isFloat(mix) && mix->nSamplesPerSec == 48000) { h = d.client->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_EVENTCALLBACK, defP, 0, mix, nullptr); d.ch = mix->nChannels; d.isFloat = true; }
    if (mix) CoTaskMemFree(mix);
    if (FAILED(h)) {
        closeDyn(d); h = activate(&d.client); if (FAILED(h) || !d.client) return TR("ce périphérique ne s'ouvre pas (", "this device will not open (") + hexHr(h) + ")";
        WAVEFORMATEX f{}; f.wFormatTag = WAVE_FORMAT_IEEE_FLOAT; f.nChannels = 2; f.nSamplesPerSec = 48000; f.wBitsPerSample = 32; f.nBlockAlign = 8; f.nAvgBytesPerSec = 48000 * 8;
        h = d.client->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_EVENTCALLBACK | 0x80000000u /*AUTOCONVERTPCM*/ | 0x08000000u /*SRC_DEFAULT_QUALITY*/, defP, 0, &f, nullptr);
        d.ch = 2; d.isFloat = true;
        if (FAILED(h)) { closeDyn(d); return TR("ce périphérique refuse le format 48 kHz (", "this device refuses the 48 kHz format (") + hexHr(h) + ")"; }
    }
    const std::string e = finishDyn(d); if (!e.empty()) closeDyn(d);
    return e;
}

// Capture par processus (API Windows « Process Loopback ») : le son d'une seule application, avant ta sortie Windows.
struct KActivationParams { int type; DWORD pid; int mode; };      // = AUDIOCLIENT_ACTIVATION_PARAMS (type 1 = capture par processus, mode 0 = ce processus et ses enfants)
struct ActivateHandler : public IActivateAudioInterfaceCompletionHandler, public IAgileObject {
    std::atomic<long> ref{1}; HANDLE ev; HRESULT result = E_FAIL; IAudioClient* client = nullptr;
    ActivateHandler() { ev = CreateEventW(nullptr, TRUE, FALSE, nullptr); }
    virtual ~ActivateHandler() { if (ev) CloseHandle(ev); }
    STDMETHOD(QueryInterface)(REFIID riid, void** out) override {
        if (!out) return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IActivateAudioInterfaceCompletionHandler)) *out = static_cast<IActivateAudioInterfaceCompletionHandler*>(this);
        else if (riid == __uuidof(IAgileObject)) *out = static_cast<IAgileObject*>(this);
        else { *out = nullptr; return E_NOINTERFACE; }
        AddRef(); return S_OK;
    }
    STDMETHOD_(ULONG, AddRef)() override { return (ULONG)++ref; }
    STDMETHOD_(ULONG, Release)() override { const long r = --ref; if (r == 0) delete this; return (ULONG)r; }
    STDMETHOD(ActivateCompleted)(IActivateAudioInterfaceAsyncOperation* op) override {
        HRESULT act = E_FAIL; IUnknown* u = nullptr;
        const HRESULT h = op->GetActivateResult(&act, &u);
        result = FAILED(h) ? h : act;
        if (SUCCEEDED(result) && u) u->QueryInterface(__uuidof(IAudioClient), reinterpret_cast<void**>(&client));
        safeRelease(u); SetEvent(ev); return S_OK;
    }
};
static std::string activateProcessClient(DWORD pid, IAudioClient** out) {
    KActivationParams p{1, pid, 0};
    PROPVARIANT pv; PropVariantInit(&pv); pv.vt = VT_BLOB; pv.blob.cbSize = sizeof p; pv.blob.pBlobData = reinterpret_cast<BYTE*>(&p);
    ActivateHandler* hd = new ActivateHandler(); IActivateAudioInterfaceAsyncOperation* op = nullptr;
    const HRESULT h = ActivateAudioInterfaceAsync(L"VAD\\Process_Loopback", __uuidof(IAudioClient), &pv, hd, &op);
    if (FAILED(h)) { hd->Release(); return TR("Windows refuse de capter une application seule : il faut Windows 10 version 2004 ou plus récent (", "Windows refuses to capture a single app: Windows 10 version 2004 or later is needed (") + hexHr(h) + ")"; }
    const DWORD w = WaitForSingleObject(hd->ev, 5000); safeRelease(op);
    if (w != WAIT_OBJECT_0) { hd->Release(); return TR("Windows n'a pas répondu à temps", "Windows did not answer in time"); }
    if (FAILED(hd->result) || !hd->client) { const HRESULT r = hd->result; hd->Release(); return TR("Windows n'a pas pu capter cette application (", "Windows could not capture this app (") + hexHr(r) + TR(") : est-elle toujours lancée ?", "): is it still running?"); }
    *out = hd->client; hd->client = nullptr; hd->Release(); return "";
}
static std::string openProcessCapture(DWORD pid, DynCap& d) {
    // Windows est strict sur les options de ce flux virtuel et ne dit pas lesquelles il accepte : on essaie plusieurs combinaisons (format × options)
    // jusqu'à ce que l'une passe, et on garde tous les codes d'erreur pour les afficher si aucune ne passe.
    const DWORD LB = AUDCLNT_STREAMFLAGS_LOOPBACK, EV = AUDCLNT_STREAMFLAGS_EVENTCALLBACK, NP = 0x00080000u, AC = 0x80000000u | 0x08000000u;
    struct Try { bool flt; DWORD flags; REFERENCE_TIME period; };
    const Try tries[] = {
        {true, LB | EV, 0}, {true, LB | EV | NP, 0}, {true, LB | EV | NP, (REFERENCE_TIME)LB},   // le dernier reproduit l'exemple de Microsoft (sa périodicité vaut LOOPBACK)
        {false, LB | EV, 0}, {false, LB | EV | NP, 0}, {false, LB | EV | NP, (REFERENCE_TIME)LB},
        {true, LB | EV | AC, 0}, {false, LB | EV | AC, 0}};
    std::string codes;
    for (const Try& t : tries) {
        const std::string e = activateProcessClient(pid, &d.client); if (!e.empty()) return e;
        WAVEFORMATEX f{}; f.nChannels = 2; f.nSamplesPerSec = 48000;
        if (t.flt) { f.wFormatTag = WAVE_FORMAT_IEEE_FLOAT; f.wBitsPerSample = 32; } else { f.wFormatTag = WAVE_FORMAT_PCM; f.wBitsPerSample = 16; }
        f.nBlockAlign = (WORD)(f.nChannels * f.wBitsPerSample / 8); f.nAvgBytesPerSec = f.nSamplesPerSec * f.nBlockAlign;
        const HRESULT h = d.client->Initialize(AUDCLNT_SHAREMODE_SHARED, t.flags, 200000, t.period, &f, nullptr);
        if (SUCCEEDED(h)) { d.ch = 2; d.isFloat = t.flt; const std::string e2 = finishDyn(d); if (!e2.empty()) closeDyn(d); return e2; }
        const std::string c = hexHr(h); if (codes.find(c) == std::string::npos) codes += (codes.empty() ? "" : ", ") + c;
        closeDyn(d);
    }
    return TR("Windows refuse le format de capture de cette application (codes essayés : ", "Windows refuses the capture format of this app (codes tried: ") + codes + ")";
}

// Fil de capture d'une source ajoutée à chaud. Il redécoupe tout ce qui arrive en blocs de 480 images (10 ms) pour l'horloge de dérive, et,
// quand l'application se tait (Windows n'envoie alors plus rien), il pose des blocs de silence au rythme de l'horloge murale.
static void dynCaptureLoop(Source* sp, double sr) {
    Source& s = *sp; DynCap& d = s.dc;
    const bool live = d.event != nullptr;                       // sans capture (piste hors ligne) : le fil ne fait que fournir du silence, au rythme normal
    if (live) audioThreadInit();
    const UINT32 B = 480; std::vector<float> acc, zero(B, 0.f); acc.reserve(8192);
    double lastData = qpcNowSeconds(), idleT = 0, lastCheck = lastData; bool idle = false;
    auto emit = [&](const float* x, double t) {
        double bp = 0; for (UINT32 i = 0; i < B; ++i) bp = std::max(bp, (double)std::fabs(x[i]));
        s.peak.store(std::max(s.peak.load(), bp));
        const double dec = s.level.load() * std::exp(-(double)B / (sr * 0.15)); s.level.store(bp > dec ? bp : dec);
        if (s.ringH.write(x, B) < B) ++s.overH;
        if (s.ringS.write(x, B) < B) ++s.overS;
        s.clkH->onBlock(t, B); s.clkS->onBlock(t, B);
    };
    while (!gStop && !s.removed.load() && !s.stopCap.load()) {
        bool signaled = false;
        if (live) signaled = WaitForSingleObject(d.event, 10) == WAIT_OBJECT_0; else Sleep(5);
        bool got = false;
        if (signaled) for (;;) {
            BYTE* data = nullptr; UINT32 n = 0; DWORD flags = 0;
            const HRESULT h = d.cap->GetBuffer(&data, &n, &flags, nullptr, nullptr);
            if (isGone(h)) s.capBroken.store(true);
            if (h == AUDCLNT_S_BUFFER_EMPTY || FAILED(h) || n == 0) break;
            const size_t o = acc.size(); acc.resize(o + n, 0.f);
            if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT)) {
                if (d.isFloat) { const float* f = reinterpret_cast<const float*>(data); for (UINT32 i = 0; i < n; ++i) { float v = 0; for (int c = 0; c < d.ch; ++c) v += f[i * d.ch + c]; acc[o + i] = v / d.ch; } }
                else { const int16_t* q = reinterpret_cast<const int16_t*>(data); for (UINT32 i = 0; i < n; ++i) { float v = 0; for (int c = 0; c < d.ch; ++c) v += q[i * d.ch + c] / 32768.f; acc[o + i] = v / d.ch; } }
            }
            d.cap->ReleaseBuffer(n); got = true;
        }
        const double now = qpcNowSeconds();
        if (got) { lastData = now; idle = false; }
        else if (live && now - lastData > 0.5 && now - lastCheck > 0.5) { lastCheck = now; UINT32 pd = 0; if (isGone(d.client->GetCurrentPadding(&pd))) s.capBroken.store(true); }
        const size_t blocks = acc.size() / B;
        for (size_t k = 0; k < blocks; ++k) emit(acc.data() + k * B, now - (double)(blocks - 1 - k) * B / sr);
        if (blocks) acc.erase(acc.begin(), acc.begin() + (std::ptrdiff_t)(blocks * B));
        if (!got && now - lastData > 0.03) {
            if (!idle) { idle = true; if (!acc.empty()) { acc.resize(B, 0.f); emit(acc.data(), now); acc.clear(); } idleT = now; }
            while (now - idleT >= (double)B / sr) { idleT += (double)B / sr; emit(zero.data(), idleT); }
        }
    }
}

// Serveur HTTP minimal : 127.0.0.1 seulement, une requête par connexion.
static void apiServer(std::vector<api::Source>* srcs, MasterParams* master, Soundboard* sb, std::string token, int port, api::Directory* dir, std::mutex* mx) {
    WSADATA w; if (WSAStartup(MAKEWORD(2, 2), &w) != 0) { std::printf("API : WSAStartup a échoué.\n"); return; }
    SOCKET ls = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons((u_short)port); a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    BOOL excl = TRUE; setsockopt(ls, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, reinterpret_cast<const char*>(&excl), sizeof excl);
    bool bound = false;                                                    // après un redémarrage demandé, l'ancien port peut mettre un instant à se libérer : on réessaie 10 s
    for (int tries = std::getenv("SORIQ_RESTARTED") ? 50 : 1; tries > 0 && !bound; --tries) { bound = bind(ls, reinterpret_cast<sockaddr*>(&a), sizeof a) == 0 && listen(ls, 8) == 0; if (!bound && tries > 1) Sleep(200); }
    if (!bound) {
        std::printf("API indisponible : le port %d est déjà pris (essaie --api-port 17901).\n", port); closesocket(ls); WSACleanup(); return;
    }
    static std::atomic<int> activeConns{0};
    while (!gStop) {
        fd_set fds; FD_ZERO(&fds); FD_SET(ls, &fds); timeval tv{0, 200000};
        if (select(0, &fds, nullptr, nullptr, &tv) <= 0) continue;
        SOCKET c = accept(ls, nullptr, nullptr);
        if (c == INVALID_SOCKET) continue;
        // Une connexion = un petit fil : un navigateur ouvre parfois des connexions « de réserve » qui n'envoient rien ; sans ça, une seule
        // connexion muette bloquerait tout le reste (page, deck) pendant la durée du délai de lecture.
        if (activeConns.load() >= 16) { closesocket(c); continue; }
        ++activeConns;
        std::thread([c, srcs, master, sb, token, dir, mx] {
            DWORD to = 2000; setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&to), sizeof to);
            const std::string raw = http::readRaw([c](char* b, size_t cap) { return (int)recv(c, b, (int)cap, 0); }, token);   // en-têtes, et le corps seulement pour l'envoi d'un son (jeton vérifié avant)
            static const api::UiPage ui{soriq::ui::kHtml, soriq::ui::kCsp, soriq::ui::kHtmlEn, soriq::ui::kCspEn};
            api::Response r = api::handle(http::parse(raw), *srcs, token, gOutHead.load(), gOutStream.load(), master, sb, &ui, dir, mx);
            const std::string out = api::serialize(r);
            send(c, out.data(), (int)out.size(), 0);
            shutdown(c, SD_BOTH); closesocket(c);
            --activeConns;
        }).detach();
    }
    closesocket(ls);
    for (int i = 0; i < 100 && activeConns.load() > 0; ++i) Sleep(20);   // laisse finir les requêtes en cours avant de fermer Winsock
    WSACleanup();
}

static int engineMain(IMMDeviceEnumerator* en, const EngineArgs& ea) {
    if (ea.mic.empty() || ea.head.empty() || ea.stream.empty()) {
        std::printf("Usage : soriq_engine run --mic NOM --head NOM --stream NOM [--src NOM]... [--tone] [--pads DOSSIER]\n"
                    "  ex. : soriq_engine run --mic micro --head casque --stream \"CABLE In\" --tone\n");
        return 1;
    }
    auto caps = listEndpoints(en, eCapture), rens = listEndpoints(en, eRender);
    Endpoint mic, head, stream;
    if (!pickAtLaunch(en, caps, eCapture, ea.mic, "Micro", mic) || !pickAtLaunch(en, rens, eRender, ea.head, "Casque", head) || !pickAtLaunch(en, rens, eRender, ea.stream, "Stream", stream)) {
        std::printf("Nom de périphérique ambigu (lance « spike0 list »).\n"); return 1; }
    auto isOpen = [](const Endpoint& e) { return e.dev != nullptr; };
    std::set<std::string> launchIn, launchOut; for (const auto& e : caps) launchIn.insert(e.id); for (const auto& e : rens) launchOut.insert(e.id);   // présents au lancement
    const double sr = 48000.0;

    std::vector<std::unique_ptr<Source>> srcs;
    std::printf("Micro (exclusif) : %s\nCasque (exclusif) : %s\nStream (partagé) : %s\n", mic.name.c_str(), head.name.c_str(), stream.name.c_str());

    Stream hs, ss; ExclFmt hf;
    std::vector<std::unique_ptr<Link>> links;                  // tous les périphériques ouverts : reconnexion un par un, et redémarrage léger de l'audio
    auto addLink = [&](const char* role, const Endpoint& e, Stream* st, ExclFmt* ef, bool capture, Source* src) -> Link* {
        auto l = std::make_unique<Link>(); l->role = role; l->id = e.id; l->name = e.name; l->dev = e.dev; if (l->dev) l->dev->AddRef();
        l->st = st; l->ef = ef; l->capture = capture; l->src = src;
        if (!l->dev) {            // pas branché au lancement : déjà « perdu », la surveillance l'ouvrira
            l->watch.markLost(); l->open = false; l->known = capture ? launchIn : launchOut; if (src) src->lost.store(true);
            st->bufferFrames = ef ? 144 : 960; st->periodFrames = ef ? 144 : 480;      // tailles provisoires, remplacées à l'ouverture
        }
        links.push_back(std::move(l)); return links.back().get();
    };
    {   // source 1 : le micro, en exclusif
        auto m = std::make_unique<Source>();
        m->name = mic.name; m->exclusive = true;
        if (isOpen(mic)) openExcl(m->cs, m->cf, mic.dev, true, ea.headMs, sr);
        m->targetH = ea.headTarget; m->targetS = ea.streamTarget;
        addLink("mic", mic, &m->cs, &m->cf, true, m.get());
        srcs.push_back(std::move(m));
    }
    if (isOpen(head)) openExcl(hs, hf, head.dev, false, ea.headMs, sr);
    if (isOpen(stream)) openStream(ss, stream.dev, false, 0);
    if (isOpen(stream) && (!isFloat(ss.fmt) || ss.fmt->nSamplesPerSec != 48000)) { std::printf("Le périphérique stream n'est pas en 48 kHz flottant : non géré.\n"); return 1; }
    // 2e sortie stream (OBS) : facultative. Un échec ne bloque jamais Soriq : on le note (la page l'affiche) et tout marche comme avant.
    Stream os; bool obsOk = false; std::string obsError, obsNameReal; int oi = -1;
    ObsFeed obsFeed;
    if (!ea.obs.empty()) {
        oi = resolveEndpoint(rens, -1, ea.obs, "Live");
        if (oi < 0) obsError = TR("périphérique introuvable ou ambigu : vérifie le nom dans Réglages", "device not found or ambiguous: check the name in Settings");
        else if (rens[oi].id == stream.id) obsError = TR("c'est la même sortie que le stream : choisis un deuxième câble virtuel", "this is the same output as the voice chat: pick a second virtual cable");
        else if (rens[oi].id == head.id) obsError = TR("c'est la sortie du casque : choisis un deuxième câble virtuel", "this is the headphone output: pick a second virtual cable");
        else {
            gHrThrows = true;
            try {
                openStream(os, rens[oi].dev, false, 0);
                if (!isFloat(os.fmt) || os.fmt->nSamplesPerSec != 48000) { closeStream(os); obsError = TR("ce périphérique n'est pas en 48 kHz flottant (format Windows)", "this device is not in 48 kHz float (Windows format)"); }
                else { obsOk = true; obsNameReal = rens[oi].name; }
            } catch (const HrFail& f) { closeStream(os); obsError = TR("Windows a refusé d'ouvrir ce périphérique (", "Windows refused to open this device (") + hexHr((HRESULT)f.hr) + ")"; }
            gHrThrows = false;
        }
        if (obsOk) std::printf("OBS (2e sortie stream, partagé) : %s\n", obsNameReal.c_str());
        else std::printf("2e sortie live ignorée : %s\n", obsError.c_str());
        std::fflush(stdout);
    }

    // Sortie VOD : facultative elle aussi, même règle (un échec est noté, rien d'autre ne change).
    Stream vs; bool vodOk = false; std::string vodError, vodNameReal; int vi = -1;
    ObsFeed vodFeed;
    if (!ea.vod.empty()) {
        vi = resolveEndpoint(rens, -1, ea.vod, "VOD");
        if (vi < 0) vodError = TR("périphérique introuvable ou ambigu : vérifie le nom dans Réglages", "device not found or ambiguous: check the name in Settings");
        else if (rens[vi].id == stream.id || (obsOk && rens[vi].id == rens[oi].id)) vodError = TR("c'est déjà la sortie du vocal ou du live : choisis un câble virtuel de plus", "this is already the voice chat or stream output: pick one more virtual cable");
        else if (rens[vi].id == head.id) vodError = TR("c'est la sortie du casque : choisis un câble virtuel", "this is the headphone output: pick a virtual cable");
        else {
            gHrThrows = true;
            try {
                openStream(vs, rens[vi].dev, false, 0);
                if (!isFloat(vs.fmt) || vs.fmt->nSamplesPerSec != 48000) { closeStream(vs); vodError = TR("ce périphérique n'est pas en 48 kHz flottant (format Windows)", "this device is not in 48 kHz float (Windows format)"); }
                else { vodOk = true; vodNameReal = rens[vi].name; }
            } catch (const HrFail& f) { closeStream(vs); vodError = TR("Windows a refusé d'ouvrir ce périphérique (", "Windows refused to open this device (") + hexHr((HRESULT)f.hr) + ")"; }
            gHrThrows = false;
        }
        if (vodOk) std::printf("Sortie VOD (partagé) : %s\n", vodNameReal.c_str());
        else std::printf("Sortie VOD ignorée : %s\n", vodError.c_str());
        std::fflush(stdout);
    }

    for (const auto& nm : ea.srcs) {    // sources supplémentaires, en partagé
        Endpoint in;
        if (!pickAtLaunch(en, caps, eCapture, nm, "Source", in)) return 1;
        if (!in.id.empty() && in.id == mic.id) { std::printf("« %s » est déjà le micro.\n", nm.c_str()); return 1; }
        auto s = std::make_unique<Source>();
        s->name = in.name; s->kind = "device";
        std::printf("Source supplémentaire (partagé) : %s\n", s->name.c_str()); std::fflush(stdout);
        if (isOpen(in)) {
            openStream(s->cs, in.dev, true, 0);
            if (!isFloat(s->cs.fmt) || s->cs.fmt->nSamplesPerSec != 48000) { std::printf("« %s » n'est pas en 48 kHz flottant : non géré.\n", s->name.c_str()); return 1; }
        }
        s->targetH = ea.srcTarget; s->targetS = ea.srcTarget;
        s->sends.streamDb = -6.f; s->sends.headDb = -6.f;
        addLink("source", in, &s->cs, nullptr, true, s.get());
        srcs.push_back(std::move(s));
    }
    Link* headLink = addLink("head", head, &hs, &hf, false, nullptr);
    Link* streamLink = addLink("stream", stream, &ss, nullptr, false, nullptr);
    Link* obsLink = obsOk ? addLink("obs", rens[oi], &os, nullptr, false, nullptr) : nullptr;
    Link* vodLink = vodOk ? addLink("vod", rens[vi], &vs, nullptr, false, nullptr) : nullptr;
    if (ea.tone) {
        auto t = std::make_unique<Source>();
        t->name = "Test 440 Hz"; t->isTone = true; t->kind = "test";
        t->sends.headDb = -26.f; t->sends.streamDb = 0.f; t->sends.headMute = true; t->sends.streamMute = true;   // muet au départ : on l'active avec m / s
        srcs.push_back(std::move(t));
    }
    MasterParams master;                                        // limiteur de sortie (actif par défaut, plafond -1 dBFS)
    Limiter limH((float)sr), limS((float)sr);
    HeadBoost hbH((float)sr);                         // booster de basses + égalisation du niveau, casque seulement
    SmoothGain outGainH((float)sr), outGainS((float)sr), outGainO((float)sr), outGainV((float)sr);   // volume général de chaque sortie (avant le limiteur)
    Limiter limO((float)sr), limV((float)sr);
    master.obsOn = obsOk; master.vodOn = vodOk;
    Ducker duckS, duckH; duckS.init((float)sr); duckH.init((float)sr);     // ducking : décidé par le fil stream, suivi par le casque
    outGainH.jumpTo(dbToLin(master.outHeadDb.load())); outGainS.jumpTo(dbToLin(master.outStreamDb.load())); outGainO.jumpTo(dbToLin(master.outObsDb.load()));
    outGainV.jumpTo(dbToLin((obsOk ? master.outObsDb : master.outStreamDb).load()));
    for (auto& s : srcs) {
        s->chainH.init((float)sr); s->chainS.init((float)sr); s->voiceS.init((float)sr); s->voiceH.init((float)sr); if (!s->nrS.init()) std::printf("Anti-bruit de voix indisponible pour « %s » (mémoire).\n", s->name.c_str()); s->fx.periodFrames = (int)hs.bufferFrames;
        s->gainH = std::make_unique<SmoothGain>((float)sr); s->gainH->jumpTo(s->sends.headTarget());
        s->gainS = std::make_unique<SmoothGain>((float)sr); s->gainS->jumpTo(s->sends.streamTarget());
        if (s->isTone) continue;
        const UINT32 per = s->exclusive ? s->cs.bufferFrames : s->cs.periodFrames;
        s->clkH = std::make_unique<ProducerClock>(sr, per); s->clkS = std::make_unique<ProducerClock>(sr, per);
        s->readH = std::make_unique<DriftReader>(s->ringH, *s->clkH, s->targetH, sr);
        s->readS = std::make_unique<DriftReader>(s->ringS, *s->clkS, s->targetS, sr);
        s->readH->setCatchupCounter(&master.catchups); s->readS->setCatchupCounter(&master.catchups);
    }
    for (size_t k = 0; k < srcs.size() && k < kMaxSlots; ++k) gSlots[k].store(srcs[k].get(), std::memory_order_release);
    gSlotCount.store(std::min(srcs.size(), kMaxSlots), std::memory_order_release);
    std::printf("\nCasque : tampon %u images = %.2f ms ; Stream : période %u images = %.2f ms ; %zu source(s)\n\n",
                hs.bufferFrames, framesToMs(hs.bufferFrames, sr), ss.periodFrames, framesToMs(ss.periodFrames, sr), srcs.size());

    // Soundboard : chaque .wav du dossier devient un pad (ordre alphabétique, 64 au maximum). Chargé AVANT le démarrage des fils audio.
    Soundboard sb((float)sr);
    if (!ea.pads.empty()) {
        { std::error_code mkec; std::filesystem::create_directories(std::filesystem::u8path(ea.pads), mkec); }   // dossier de sons : créé au besoin (on y range les sons ajoutés depuis la page)
        const PadLoadReport lr = loadPadsFromFolder(sb, ea.pads);
        if (lr.unreadable) std::printf("Dossier de pads introuvable ou illisible : %s\n", ea.pads.c_str());
        for (const auto& m : lr.messages) std::printf("%s\n", m.c_str());
        std::printf("Soundboard : %zu pad(s) chargé(s) depuis %s\n", sb.count(), ea.pads.c_str());
        for (size_t i = 0; i < sb.size(); ++i) {
            if (!sb.has(i)) continue;
            if (i < 9) std::printf("  touche %zu  %s (%.1f s)  [API : pad %zu]\n", i + 1, sb.nameOf(i).c_str(), sb.pad(i).seconds(), i);
            else std::printf("  (pas de touche)  %s (%.1f s)  [API : pad %zu]\n", sb.nameOf(i).c_str(), sb.pad(i).seconds(), i);
        }
    }
    SoundboardPath sbHead = sb.makePath(), sbStream = sb.makePath();
    std::vector<api::Source> apiSrcs; std::vector<Source*> apiMap;      // apiMap[i] = la source du numéro i de l'API (nullptr pour le soundboard)
    profiles::Book book; std::string profilesPath;
    settings::Store settingsStore; std::string settingsPath; const std::string intTok = "interne";   // réglages sauvegardés ; intTok : jeton des requêtes internes (rejouées par api::handle)
    std::mutex srcMx; std::vector<std::unique_ptr<Source>> dynSrcs;       // sources ajoutées à chaud ; srcMx protège apiSrcs, apiMap et dynSrcs
    for (auto& up : srcs) { Source* p = up.get(); api::Source a{p->name, &p->sends, [p] { return p->peak.load(); }, &p->fx, [p] { return p->level.load(); }}; a.kind = p->kind; if (!p->isTone) a.drift = [p, sr] { return driftSourceJson(p, sr); }; a.lost = [p] { return p->lost.load(); }; apiSrcs.push_back(a); apiMap.push_back(p); }
    if (sb.size() > 0 || !ea.pads.empty()) { apiSrcs.push_back({"Soundboard", &sb.sends, [&sb] { return sb.peak(); }, nullptr}); apiMap.push_back(nullptr); }

    hotkeys::Store hotStore; hotkeys::Memory hotMemory;   // avant dir : les requêtes en cours les utilisent jusqu'à l'arrêt du serveur
    hotkeys::Context hotCtx{apiSrcs, nullptr, nullptr, nullptr, {}, {}};
    api::Directory dir; dir.padsDir = ea.pads; dir.restartEngine = [] { gRestartRequested = true; }; dir.micName = mic.name; dir.headName = head.name; dir.streamName = stream.name; dir.obsName = obsOk ? obsNameReal : std::string(); dir.obsError = obsError; dir.vodName = vodOk ? vodNameReal : std::string(); dir.vodError = vodError; api::AutoAdd autoAdd; autoadd::Policy autoPolicy; dir.autoAdd = &autoAdd;
    if (gAppMode) { dir.saveLanguage = gSaveLanguage; }
    if (gAppMode) {
        dir.nav = [] { const unsigned id = gNavId.load(); return id == 0 ? std::string() : "{\"id\":" + std::to_string(id) + ",\"ms\":" + std::to_string(GetTickCount() - gNavTick.load()) + "}"; };
    }
    if (gAppMode) { dir.quitEngine = [] { gQuitRequested = true; }; dir.appConfig = gAppConfigGet; dir.appConfigSet = gAppConfigSet; }
    std::unique_ptr<soriq::update::Updater> updater;
    if (gAppMode) {
        soriq::update::Env ue; ue.current = kSoriqVersion; ue.fetch = soriq::updatewin::fetch; ue.install = soriq::updatewin::install;
        ue.quit = [] { gQuitRequested = true; };
        updater.reset(new soriq::update::Updater(std::move(ue)));
        dir.update = [&updater](const http::Request& r) { return updater->handle(r); };
    }
    dir.restartAudio = [] { int idle = 0; if (gArState.compare_exchange_strong(idle, 1) || gArState.load() >= 2) { gArState = 1; gSoftRestartRequested = true; } };   // une demande déjà en cours n'en lance pas une deuxième
    dir.audioRestartStatus = [] { return audioRestartJson(); };
    std::string micId = mic.id; const std::string streamName = stream.name;   // micId change si le micro revient sur une autre prise (écrit sous srcMx)
    std::vector<api::LostDevice> lostNow; dir.lostDevices = [&lostNow] { return lostNow; };   // lu et écrit sous srcMx
    auto aliveKey = [&](const std::string& kind, const std::string& key) { for (auto& d : dynSrcs) if (!d->removed.load() && d->kind == kind && d->key == key) return true; return false; };
    dir.devices = [&] { std::vector<api::Candidate> v = listCaptureDevices(); for (auto& c : v) c.added = c.key == micId || aliveKey("device", c.key); return v; };
    dir.apps = [&] { std::vector<api::Candidate> v = listAppSessions(); for (auto& c : v) c.added = aliveKey("app", c.key); return v; };
    // ── pistes d'application « gardées en historique » : la piste existe (cartes, réglages, égaliseur…) même programme fermé, et se rebranche toute seule à son retour ──
    auto initSource = [&](Source& s) {                                   // paramètres communs à toutes les sources ajoutées à chaud (avec ou sans capture)
        s.targetH = ea.srcTarget; s.targetS = ea.srcTarget; s.sends.headDb = -6.f; s.sends.streamDb = -6.f;
        s.teqH.init((float)sr); s.teqS.init((float)sr); s.chainH.init((float)sr); s.chainS.init((float)sr); s.voiceS.init((float)sr); s.voiceH.init((float)sr); s.nrS.init(); s.fx.periodFrames = (int)hs.bufferFrames;
        s.gainH = std::make_unique<SmoothGain>((float)sr); s.gainH->jumpTo(s.sends.headTarget());
        s.gainS = std::make_unique<SmoothGain>((float)sr); s.gainS->jumpTo(s.sends.streamTarget());
        s.clkH = std::make_unique<ProducerClock>(sr, 480.0); s.clkS = std::make_unique<ProducerClock>(sr, 480.0);
        s.readH = std::make_unique<DriftReader>(s.ringH, *s.clkH, s.targetH, sr);
        s.readS = std::make_unique<DriftReader>(s.ringS, *s.clkS, s.targetS, sr);
        s.readH->setCatchupCounter(&master.catchups); s.readS->setCatchupCounter(&master.catchups);
    };
    // Démarre le fil de capture (silence tant qu'il n'y a pas de capture), publie la source pour les fils audio puis dans l'API. Appelé avec srcMx pris.
    auto publishSource = [&](std::unique_ptr<Source> sp, const std::string& key) {
        Source* p = sp.get();
        p->capThread = std::thread(dynCaptureLoop, p, sr);
        const size_t idx = gSlotCount.load(std::memory_order_acquire);
        gSlots[idx].store(p, std::memory_order_release); gSlotCount.store(idx + 1, std::memory_order_release);   // les fils audio la voient à partir d'ici
        dynSrcs.push_back(std::move(sp));
        api::Source a{p->name, &p->sends, [p] { return p->peak.load(); }, nullptr, [p] { return p->level.load(); }};
        a.kind = p->kind; a.removable = true; a.removed = [p] { return p->removed.load(); }; a.teq = &p->teq; a.drift = [p, sr] { return driftSourceJson(p, sr); };
        a.offline = [p] { return p->offline.load(); };
        a.lost = [p] { return p->lost.load(); };
        if (p->kind == "app") a.other = [p] { return p->otherKey.empty() ? std::string() : p->otherKey + "|" + p->otherName; };
        if (p->kind == "app") { a.icon = [p] { return p->iconUri; }; a.hasIcon = !p->iconUri.empty(); }
        a.key = p->kind == "device" ? key : std::string();
        if (p->kind == "app" && isMusicApp(p->name)) { p->sends.duck = true; p->sends.toVod = false; }   // musique : baisse quand tu parles (si le ducking est allumé) et reste hors de la VOD ; tes réglages enregistrés passent après
        apiSrcs.push_back(a); apiMap.push_back(p);
    };
    auto exeLowerOf = [&](size_t i) { return api::lowerAscii(apiSrcs[i].origName.empty() ? apiSrcs[i].name : apiSrcs[i].origName); };
    auto retireSource = [&](Source* p) {                                 // sortie propre d'une source (fondu, arrêt du fil, fermeture de la capture)
        p->sends.headMute = true; p->sends.streamMute = true; if (!p->offline.load()) Sleep(50);   // fondu de sortie (le gain lisse) avant de la sortir des fils audio : pas de claquement
        p->removed.store(true);
        if (p->capThread.joinable()) p->capThread.join();
        closeDyn(p->dc);
    };
    // Une piste en historique (programme fermé ou mort) pour ce programme : on la retire avant d'en créer une neuve, après avoir sauvegardé ses réglages (ils reviennent par le nom du programme).
    auto retireStaleApp = [&](const std::string& exeLower) {
        if (exeLower.empty()) return;
        for (size_t i = 0; i < apiMap.size(); ++i) {
            Source* p = apiMap[i]; if (!p || !p->removable || p->kind != "app" || p->removed.load() || exeLowerOf(i) != exeLower) continue;
            if (!p->offline.load() && processRunning((DWORD)std::strtoul(p->key.c_str(), nullptr, 10))) continue;
            if (!settingsPath.empty()) settingsStore.capture(apiSrcs, &master, &sb);
            retireSource(p);
        }
    };
    // Crée la piste d'un programme qui n'est pas lancé : une vraie carte, silencieuse. Les réglages sauvegardés sont réappliqués. Appelé avec srcMx pris (ou avant le démarrage des fils).
    auto addOffline = [&](const std::string& exe) -> bool {
        if (gSlotCount.load(std::memory_order_acquire) >= kMaxSlots) return false;
        const std::string lower = api::lowerAscii(exe);
        for (size_t i = 0; i < apiMap.size(); ++i) { Source* p = apiMap[i]; if (p && p->removable && p->kind == "app" && !p->removed.load() && exeLowerOf(i) == lower) return false; }
        auto s = std::make_unique<Source>(); s->kind = "app"; s->removable = true; s->offline = true; s->name = exe; initSource(*s);
        publishSource(std::move(s), "");
        if (settingsStore.applyTo(apiSrcs.size() - 1, apiSrcs, intTok, &master, &sb)) std::printf("  piste gardée : %s (programme fermé)\n", exe.c_str());
        return true;
    };
    // Branche (ou rebranche) une piste d'application sur un processus : l'ancien fil de capture s'arrête, la capture du nouveau processus démarre. Texte vide = fait.
    auto attachApp = [&](Source* p, DWORD pid) -> std::string {
        if (pid == GetCurrentProcessId()) return TR("Soriq ne peut pas capter sa propre sortie", "Soriq cannot capture its own output");
        p->stopCap.store(true); if (p->capThread.joinable()) p->capThread.join(); p->stopCap.store(false);
        closeDyn(p->dc); p->dc = DynCap{};
        std::string e = openProcessCapture(pid, p->dc);
        if (e.empty()) { const HRESULT h = p->dc.client->Start(); if (FAILED(h)) { closeDyn(p->dc); p->dc = DynCap{}; e = TR("le démarrage de la capture a échoué (", "starting the capture failed (") + hexHr(h) + ")"; } }
        p->capThread = std::thread(dynCaptureLoop, p, sr);               // sans capture, le fil continue de fournir du silence : la piste reste saine
        if (e.empty()) { p->key = std::to_string((unsigned long)pid); p->iconUri = exeIconUri(processExePath(pid)); p->offline.store(false); }
        return e;
    };
    dir.add = [&](const std::string& kind, const std::string& keyIn, const std::string& nameIn) -> std::string {
        ComScope com;
        std::string key = keyIn;                                          // une application : on capte la racine de son arbre de processus, quel que soit le processus qu'on a cliqué
        if (kind == "app") { ProcView pv; const DWORD p0 = (DWORD)std::strtoul(keyIn.c_str(), nullptr, 10), r0 = pv.root(p0); if (r0 && r0 != p0) key = std::to_string((unsigned long)r0); }
        if (gSlotCount.load(std::memory_order_acquire) >= kMaxSlots) return TR("trop de sources ajoutées depuis le lancement du moteur : relance-le", "too many sources added since the engine started: restart it");
        if (aliveKey(kind, key)) return TR("cette source est déjà ajoutée", "this source is already added");
        auto s = std::make_unique<Source>(); s->kind = kind; s->key = key; s->removable = true; std::string name = nameIn;
        if (kind == "app") {
            const DWORD pid = (DWORD)std::strtoul(key.c_str(), nullptr, 10);
            if (pid == GetCurrentProcessId()) return TR("Soriq ne peut pas capter sa propre sortie", "Soriq cannot capture its own output");
            const std::string exe = processExeName(pid);
            if (exe.empty()) return TR("cette application n'existe plus : clique sur « Actualiser la liste »", "this app no longer exists: click “Refresh list”");
            if (name.empty()) name = exe;
            s->iconUri = exeIconUri(processExePath(pid));
            const std::string e = openProcessCapture(pid, s->dc); if (!e.empty()) return e;
        } else {
            if (key == micId) return TR("c'est déjà ton micro", "this is already your mic");
            IMMDeviceEnumerator* en = nullptr; IMMDevice* dev = nullptr;
            if (!createEnumerator(&en)) return TR("Windows n'a pas répondu", "Windows did not answer");
            const HRESULT h = en->GetDevice(widen(key).c_str(), &dev); safeRelease(en);
            if (FAILED(h) || !dev) return TR("périphérique introuvable : clique sur « Actualiser la liste »", "device not found: click “Refresh list”");
            IMMEndpoint* ep = nullptr; EDataFlow fl = eRender; DWORD st = 0;
            if (SUCCEEDED(dev->QueryInterface(__uuidof(IMMEndpoint), reinterpret_cast<void**>(&ep))) && ep) ep->GetDataFlow(&fl);
            safeRelease(ep); dev->GetState(&st);
            if (fl != eCapture || st != DEVICE_STATE_ACTIVE) { safeRelease(dev); return TR("ce n'est pas une entrée audio disponible", "this is not an available audio input"); }
            const std::string fn = friendlyName(dev);
            if (isStreamLoopback(streamName, fn) || (!obsNameReal.empty() && isStreamLoopback(obsNameReal, fn)) || (!vodNameReal.empty() && isStreamLoopback(vodNameReal, fn))) { safeRelease(dev); return TR("cette entrée est la sortie du câble où part ton stream : l'ajouter ferait une boucle (le stream se réécouterait lui-même)", "this input is the output of the cable your voice chat goes to: adding it would create a loop (the chat would hear itself)"); }
            if (name.empty()) name = fn;
            const std::string e = openDeviceCapture(dev, s->dc); safeRelease(dev); if (!e.empty()) return e;
        }
        s->name = name;
        initSource(*s);
        Source* p = s.get();
        const HRESULT hs0 = p->dc.client->Start();
        if (FAILED(hs0)) { closeDyn(p->dc); return TR("le démarrage de la capture a échoué (", "starting the capture failed (") + hexHr(hs0) + ")"; }
        if (kind == "app") retireStaleApp(api::lowerAscii(processExeName((DWORD)std::strtoul(key.c_str(), nullptr, 10))));   // une piste gardée en historique pour ce programme : ses réglages passent à la nouvelle
        publishSource(std::move(s), key);
        if (!settingsPath.empty() && settingsStore.applyTo(apiSrcs.size() - 1, apiSrcs, intTok, &master, &sb)) std::printf("\nRéglages retrouvés pour : %s\n", p->name.c_str());
        std::printf("\nSource ajoutée : %s (%s)\n", p->name.c_str(), kind == "app" ? "application" : "périphérique");
        return "";
    };
    // « Basculer » : la source application capte un autre processus de son programme (ses réglages restent), parce que c'est lui qui joue maintenant.
    dir.retarget = [&](size_t id, const std::string& keyIn) -> std::string {
        ComScope com;
        if (id >= apiMap.size() || !apiMap[id] || apiMap[id]->kind != "app" || apiMap[id]->removed.load()) return TR("source inconnue", "unknown source");
        Source* p = apiMap[id];
        ProcView pv; DWORD pid = (DWORD)std::strtoul(keyIn.c_str(), nullptr, 10); if (!pid) return TR("numéro de processus invalide", "invalid process number");
        const DWORD r = pv.root(pid); if (r) pid = r;
        const std::string key = std::to_string((unsigned long)pid);
        if (p->key == key && !p->offline.load()) return "";
        if (aliveKey("app", key)) return TR("ce processus est déjà capté par une autre source", "this process is already captured by another source");
        if (processExeName(pid).empty()) return TR("cette application n'existe plus : elle s'est fermée", "this app no longer exists: it has closed");
        const std::string e = attachApp(p, pid);
        if (e.empty()) { p->otherKey.clear(); p->otherName.clear(); p->otherStreak = 0; apiSrcs[id].hasIcon = !p->iconUri.empty(); std::printf("\nSource basculée : %s (processus %s)\n", p->name.c_str(), key.c_str()); }
        return e;
    };
    dir.remove = [&](size_t id) -> std::string {
        if (id >= apiMap.size() || !apiMap[id] || !apiMap[id]->removable) return TR("source inconnue", "unknown source");
        Source* p = apiMap[id];
        retireSource(p);
        std::printf("\nSource retirée : %s\n", p->name.c_str());
        return "";
    };
    // ── réglages sauvegardés : relire, réappliquer, rajouter les périphériques, puis sauvegarder en continu ──
    std::function<void()> saveSettings;
    if (!ea.noSave) {
        char exe[MAX_PATH] = {0}; GetModuleFileNameA(nullptr, exe, MAX_PATH);
        std::string base = exe; base = base.substr(0, base.find_last_of("\\/") + 1);
        settingsPath = ea.settingsFile.empty() ? base + "soriq-reglages.txt" : ea.settingsFile;
        std::string txt;
        if (FILE* f = std::fopen(settingsPath.c_str(), "rb")) { char b[4096]; size_t n; while ((n = std::fread(b, 1, sizeof b, f)) > 0 && txt.size() <= settings::Store::kMaxBytes) txt.append(b, n); std::fclose(f); }
        settingsStore = settings::Store::parse(txt);
        std::printf("Réglages : %s (%zu entrées lues)\n", settingsPath.c_str(), settingsStore.entries.size());
        settingsStore.beginWaiting();                                                // les applications qui étaient sur le mixeur à la fermeture attendent d'être rouvertes
        dir.windowMaximize = [] { return gWindowMaximize ? gWindowMaximize() : false; };
        dir.waitingApps = [&settingsStore] { return settingsStore.waitingNames(); };
        dir.forgetWaiting = [&settingsStore](const std::string& exe) { return settingsStore.forgetByName(exe); };
        settingsStore.applyMaster(apiSrcs, intTok, &master); settingsStore.applyPads(apiSrcs, intTok, &sb); settingsStore.applyAuto(autoAdd);
        if (autoAdd.on) std::printf("Ajout automatique des applications qui jouent du son : ACTIVÉ (%zu programme(s) ignoré(s))\n", autoAdd.ignored.size());
        for (size_t i = 0; i < apiSrcs.size(); ++i) settingsStore.applyTo(i, apiSrcs, intTok, &master, &sb);
        for (const settings::Entry* e : settingsStore.devicesToRestore()) {
            const std::string dk = e->devKey, err = dir.add("device", dk, "");
            std::printf("  périphérique « %s » : %s\n", e->name.empty() ? dk.c_str() : e->name.c_str(), err.empty() ? "rajouté" : ("non rajouté (" + err + ")").c_str());
        }
        for (const std::string& exe : settingsStore.waitingNames()) { if (addOffline(exe)) settingsStore.resolve(exe); }   // « revenir là où on s'est arrêté » : toutes les pistes de la veille réapparaissent, programme ouvert ou non
        // profils : un fichier à côté des réglages
        profilesPath = settingsPath + ".profils";
        { std::string pt; if (FILE* f = std::fopen(profilesPath.c_str(), "rb")) { char b[4096]; size_t n; while ((n = std::fread(b, 1, sizeof b, f)) > 0 && pt.size() < 8 * 1024 * 1024) pt.append(b, n); std::fclose(f); } book.load(pt); }
        book.write = [&profilesPath](const std::string& t) { const std::string tmp = profilesPath + ".tmp"; bool ok = false;
            if (FILE* f = std::fopen(tmp.c_str(), "wb")) { ok = std::fwrite(t.data(), 1, t.size(), f) == t.size(); ok = std::fclose(f) == 0 && ok; }
            return ok && MoveFileExA(tmp.c_str(), profilesPath.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0; };
        dir.profiles = [&](const http::Request& r) { return book.handle(r, apiSrcs, intTok, &master, &sb, settingsStore, dir.hot); };   // appelé sous le verrou des sources
        std::string last = settingsStore.text(); bool warned = false;
        saveSettings = [&, last, warned]() mutable {
            std::string t; { std::lock_guard<std::mutex> g(srcMx); settingsStore.capture(apiSrcs, &master, &sb); settingsStore.captureAuto(autoAdd); t = settingsStore.text(); }
            if (t == last) return;
            const std::string tmp = settingsPath + ".tmp"; bool ok = false;
            if (FILE* f = std::fopen(tmp.c_str(), "wb")) { ok = std::fwrite(t.data(), 1, t.size(), f) == t.size(); ok = std::fclose(f) == 0 && ok; }
            if (ok) ok = MoveFileExA(tmp.c_str(), settingsPath.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
            if (ok) last = t; else if (!warned) { warned = true; std::printf("\nRéglages : impossible d'écrire %s (dossier protégé ?). Lance le moteur depuis un dossier où tu peux écrire, ou ajoute --settings C:\\chemin\\fichier.txt\n", settingsPath.c_str()); }
        };
    }
    // VST3 sur le micro (v0.18) : le rack (4 emplacements) + son fil principal. Les plugins ne sont jamais touchés par les fils audio autrement que par process().
    // Réglages des plugins : à côté des réglages (soriq-vst*.txt/.bin) ; avec --no-save rien n'est gardé.
    vst::RackOptions vo; vo.sampleRate = (double)sr; vo.defaultDirs = vstwin::defaultDirs();
    if (!ea.noSave) { char exe2[MAX_PATH] = {0}; GetModuleFileNameA(nullptr, exe2, MAX_PATH); std::string b2 = exe2; vo.dir = b2.substr(0, b2.find_last_of("\\/") + 1); }
    vo.prober = [](const std::string& p, int mode, int eff, const std::string& nm, std::string& out) { return vstwin::probe(p, mode, eff, nm, out); };
    vst::Rack vstRack(vo); dir.vst = &vstRack;
    std::unique_ptr<vstwin::MainThread> vstMain = std::make_unique<vstwin::MainThread>(vstRack, gStop);
    std::vector<std::thread> threads;
    if (saveSettings) threads.emplace_back([&saveSettings] { while (!gStop) { for (int i = 0; i < 20 && !gStop; ++i) Sleep(100); saveSettings(); } });
    // Ajout automatique : une fois par seconde, la politique (core/autoadd.hpp, testée sous Linux) regarde quelles applications jouent du son.
    // Rien ne se passe tant que l'interrupteur de la page est éteint (il l'est par défaut).
    threads.emplace_back([&] {
        ComScope com; std::map<std::string, int> waitCool;     // nom de programme (minuscules) -> passages d'attente après un échec de rebranchement
        while (!gStop) {
            for (int i = 0; i < 10 && !gStop; ++i) Sleep(100);
            if (gStop) break;
            std::vector<api::Candidate> apps = listAppSessions();                    // sans le verrou : ça interroge Windows
            std::lock_guard<std::mutex> g(srcMx);
            // pistes d'application gardées en historique : programme fermé = carte silencieuse ; dès qu'il tourne (avec ou sans session audio), la capture se rebranche toute seule, réglages intacts
            for (size_t i = 0; i < apiMap.size(); ++i) {
                Source* p = apiMap[i]; if (!p || !p->removable || p->kind != "app" || p->removed.load()) continue;
                const bool running = !p->offline.load() && processRunning((DWORD)std::strtoul(p->key.c_str(), nullptr, 10));
                if (running) continue;
                p->offline.store(true);                                              // mort ou jamais lancé depuis l'ouverture de Soriq
                const std::string lower = exeLowerOf(i);
                if (waitCool.count(lower)) continue;
                DWORD pid = 0;
                for (const api::Candidate& c : apps) if (api::lowerAscii(c.name) == lower && !aliveKey("app", c.key)) { pid = (DWORD)std::strtoul(c.key.c_str(), nullptr, 10); break; }
                if (!pid) { pid = findRunningRoot(lower); if (pid && aliveKey("app", std::to_string((unsigned long)pid))) pid = 0; }
                if (!pid) continue;
                const std::string err = attachApp(p, pid);
                if (err.empty()) { apiSrcs[i].hasIcon = !p->iconUri.empty(); std::printf("  (piste rebranchée : %s)\n", apiSrcs[i].name.c_str()); }
                else waitCool[lower] = 30;
            }
            for (api::Candidate& c : apps) c.added = aliveKey("app", c.key);
            // une appli ajoutée est muette alors qu'un autre processus du même programme joue : on le dit après 3 passages de suite (la page propose « Basculer »)
            for (size_t i = 0; i < apiMap.size(); ++i) {
                Source* p = apiMap[i]; if (!p || !p->removable || p->kind != "app" || p->removed.load()) continue;
                std::string hk, hn;
                if (!p->offline.load()) {
                    const std::string lower = exeLowerOf(i); bool selfActive = false;
                    for (const api::Candidate& c : apps) if (c.key == p->key && c.active) selfActive = true;
                    if (!selfActive) for (const api::Candidate& c : apps) if (!c.added && c.active && api::lowerAscii(c.name) == lower) { hk = c.key; hn = c.name; break; }
                }
                if (hk.empty()) { p->otherStreak = 0; p->otherKey.clear(); p->otherName.clear(); }
                else if (++p->otherStreak >= 3) { p->otherKey = hk; p->otherName = hn; }
            }
            for (auto it = waitCool.begin(); it != waitCool.end();) it = --it->second <= 0 ? waitCool.erase(it) : std::next(it);
            std::vector<autoadd::AliveApp> alive;
            for (size_t i = 0; i < apiMap.size(); ++i) {
                Source* p = apiMap[i]; if (!p || !p->removable || p->kind != "app" || p->removed.load()) continue;
                if (p->offline.load()) { alive.push_back({"hors-ligne:" + exeLowerOf(i), exeLowerOf(i), true}); continue; }   // piste en historique : elle bloque l'ajout d'un doublon, elle se rebranche seule
                alive.push_back({p->key, exeLowerOf(i), processRunning((DWORD)std::strtoul(p->key.c_str(), nullptr, 10))});
            }
            const std::vector<autoadd::Action> todo = autoPolicy.poll(autoAdd, apps, alive);
            for (const std::string& x : autoPolicy.takeNotices()) std::printf("  (ajout automatique : %s joue du son mais tu l'avais retirée : elle revient dès que tu la fermes puis la relances, ou avec « Réautoriser »)\n", x.c_str());
            for (const autoadd::Action& a : todo) {
                if (!a.replaceKey.empty()) for (size_t i = 0; i < apiMap.size(); ++i) { Source* p = apiMap[i]; if (p && p->removable && p->kind == "app" && p->key == a.replaceKey && !p->removed.load()) { dir.remove(i); break; } }
                const std::string err = dir.add("app", a.key, "");
                if (err.empty()) { autoPolicy.added(); std::printf("  (ajout automatique : %s)\n", a.exe.c_str()); }
                else { autoPolicy.failed(a.key); std::printf("\nAjout automatique de %s impossible : %s\n", a.exe.c_str(), err.c_str()); }
            }
        }
    });
    if (!ea.noApi) {
        const std::string token = makeToken();
        if (token.empty()) std::printf("API désactivée : pas de hasard sûr disponible pour le jeton.\n");
        else {
            char exe[MAX_PATH] = {0}; GetModuleFileNameA(nullptr, exe, MAX_PATH);
            std::string path = exe; path = path.substr(0, path.find_last_of("\\/") + 1) + "soriq-token.txt";
            if (FILE* tf = std::fopen(path.c_str(), "w")) { std::fputs(token.c_str(), tf); std::fclose(tf); }
            std::printf("API : http://127.0.0.1:%d/v1/state   jeton (aussi dans soriq-token.txt) : %s\n", ea.apiPort, token.c_str());
            std::printf("INTERFACE : ouvre http://127.0.0.1:%d/ dans Edge ou Chrome\n\n", ea.apiPort);
            if (gAppMode && !gHotkeyPath.empty()) {
                hotCtx.sb = &sb; hotCtx.master = &master; hotCtx.mx = &srcMx; hotCtx.show = gShowWindow; hotCtx.audio = dir.restartAudio;
                hotCtx.profile = [&](const std::string& name) { std::lock_guard<std::mutex> g(srcMx); book.use(name, apiSrcs, intTok, &master, &sb, settingsStore); };
                hotkeywin::start([&](const std::string& action, bool released) { hotkeys::run(action, hotCtx, hotMemory, released); });
                hotStore.registrar = hotkeywin::apply; hotStore.capture = hotkeywin::capture;
                hotStore.save = [](const std::string& text) { std::ofstream f(gHotkeyPath, std::ios::binary | std::ios::trunc); f << text; return static_cast<bool>(f); };
                std::ifstream in(gHotkeyPath, std::ios::binary); hotStore.load(std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()));
                dir.hot = &hotStore;
            }
            threads.emplace_back(apiServer, &apiSrcs, &master, &sb, token, ea.apiPort, &dir, &srcMx);
        }
    }
    for (auto& up : srcs) {
        Source* sp = up.get();
        if (sp->isTone) continue;
        Link* lk = nullptr; for (auto& l : links) if (l->src == sp) lk = l.get();
        threads.emplace_back([sp, sr, lk] {
            Source& s = *sp;
            audioThreadInit();
            std::vector<float> mono;
            while (!gStop) {
                gGate.checkpoint(gStop);   // redémarrage léger de l'audio : on se gare ici, jamais au milieu d'un cycle
                lk->gate.checkpoint(gStop);   // débranchement / retour de CE périphérique
                if (!s.cs.client) { Sleep(20); continue; }
                if (WaitForSingleObject(s.cs.event, 200) != WAIT_OBJECT_0) { UINT32 pd = 0; if (isGone(s.cs.client->GetCurrentPadding(&pd))) lk->broken.store(true); continue; }
                for (;;) {
                    BYTE* data = nullptr; UINT32 n = 0; DWORD flags = 0; UINT64 devPos = 0, qpcPos = 0;
                    HRESULT h = s.cs.cap->GetBuffer(&data, &n, &flags, &devPos, &qpcPos);
                    if (isGone(h)) lk->broken.store(true);
                    if (h == AUDCLNT_S_BUFFER_EMPTY || FAILED(h) || n == 0) break;
                    mono.assign(n, 0.f);
                    if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT)) {
                        double pk = s.peak.load();
                        if (s.exclusive) {
                            const int bytes = s.cf.bits / 8;
                            for (UINT32 i = 0; i < n; ++i) { float v = 0; for (int c = 0; c < s.cf.ch; ++c) v += sampleToFloat(data + (i * s.cf.ch + c) * bytes, s.cf.bits); mono[i] = v / s.cf.ch; pk = std::max(pk, (double)std::fabs(mono[i])); }
                        } else {
                            const float* f = reinterpret_cast<const float*>(data); const int ch = s.cs.fmt->nChannels;
                            for (UINT32 i = 0; i < n; ++i) { float v = 0; for (int c = 0; c < ch; ++c) v += f[i * ch + c]; mono[i] = v / ch; pk = std::max(pk, (double)std::fabs(mono[i])); }
                        }
                        s.peak.store(pk);
                    }
                    { double bp = 0; for (float v : mono) bp = std::max(bp, (double)std::fabs(v)); const double dec = s.level.load() * std::exp(-(double)n / (sr * 0.15)); s.level.store(bp > dec ? bp : dec); }
                    s.cs.cap->ReleaseBuffer(n);
                    if (s.ringH.write(mono.data(), n) < n) ++s.overH;
                    if (s.ringS.write(mono.data(), n) < n) ++s.overS;
                    const double t = static_cast<double>(qpcPos) * 1e-7 + n / sr;
                    s.clkH->onBlock(t, n); s.clkS->onBlock(t, n);
                }
            }
        });
    }

    // Casque : exclusif ; somme de toutes les sources, chacune avec son gain « casque ».
    IAudioClock* headClock = nullptr; UINT64 headClockFreq = 0;          // horloge de la carte son : sert à mesurer la marge réelle (images écrites − images déjà jouées)
    if (hs.client && SUCCEEDED(hs.client->GetService(__uuidof(IAudioClock), reinterpret_cast<void**>(&headClock))) && headClock) { if (FAILED(headClock->GetFrequency(&headClockFreq))) headClockFreq = 0; }
    threads.emplace_back([&] {
        audioThreadInit();
        std::vector<float> tmp, shaped, mix, duckG;
        health::Bus& hb = master.healthHead;
        UINT64 headWritten = hs.bufferFrames; unsigned headCycles = 0;     // images remises à la carte son (le premier tampon est posé en silence au démarrage)
        while (!gStop) {
            const bool gAll = gGate.checkpoint(gStop), gOne = headLink->gate.checkpoint(gStop);
            if (gAll || gOne) { headWritten = hs.bufferFrames; headCycles = 0; hb.forgetPrev(); }   // flux rouvert : le premier tampon est posé en silence, la marge se remesure, la pause ne compte pas comme un réveil en retard
            if (!hs.client) { Sleep(20); continue; }                  // casque débranché : le stream continue, on attend son retour
            if (WaitForSingleObject(hs.event, 200) != WAIT_OBJECT_0) { UINT32 pd = 0; if (isGone(hs.client->GetCurrentPadding(&pd))) headLink->broken.store(true); continue; }
            BusyTimer busy(gBusyHeadNs);
            const UINT32 n = hs.bufferFrames; BYTE* data = nullptr;
            hb.begin(qpcNowSeconds(), n * 1000.0 / sr);                                   // mesure du cycle (voir audio_health.hpp)
            if (headClock && headClockFreq && ++headCycles > 200) {                         // marge = ce qu'on a déjà remis à la carte son moins ce qu'elle a déjà joué ; négatif = la carte a manqué de données
                UINT64 pos = 0, qpc = 0;
                if (SUCCEEDED(headClock->GetPosition(&pos, &qpc))) hb.noteLead((static_cast<double>(headWritten) - static_cast<double>(pos) * sr / static_cast<double>(headClockFreq)) * 1000.0 / sr);
            }
            { const HRESULT h = hs.ren->GetBuffer(n, &data); if (FAILED(h)) { if (isGone(h)) headLink->broken.store(true); continue; } }
            const int bytes = hf.bits / 8;
            mix.assign(n, 0.f); shaped.assign(n, 0.f); duckG.assign(n, 1.f);
            duckH.follow(master.duck.on.load() && master.duck.head.load() ? master.duck.gain.load() : 1.f, duckG.data(), n, master.duck.releaseMs.load());
            bool micReady = true;
            const size_t nSlots = gSlotCount.load(std::memory_order_acquire);
            bool anySolo = sb.sends.solo.load(std::memory_order_relaxed);                       // « Solo » : le casque n'entend que les sources solo (le stream n'est jamais touché)
            for (size_t k = 0; k < nSlots && !anySolo; ++k) { Source* sp = gSlots[k].load(std::memory_order_acquire); if (sp && !sp->removed.load(std::memory_order_relaxed) && sp->sends.solo.load(std::memory_order_relaxed)) anySolo = true; }
            for (size_t k = 0; k < nSlots; ++k) {
                Source* sp = gSlots[k].load(std::memory_order_acquire);
                if (!sp || sp->removed.load(std::memory_order_relaxed)) continue;
                Source& s = *sp;
                const bool ok = pull(s, true, n, tmp);
                hb.mark(health::kPull, qpcNowSeconds());
                if (k == 0 && !ok) micReady = false;
                if (!ok) continue;
                if (s.removable) s.teqH.process(tmp.data(), n, s.teq);                  // égaliseur de la piste (applications et périphériques) : rien à calculer tant qu'il est éteint ou à plat
                hb.mark(health::kTrackEq, qpcNowSeconds());
                s.voiceH.process(tmp.data(), n, headHearsVoice(s.fx), s.fx.voice.pitchSt.load(), s.fx.voice.formantSt.load());   // voix changée dans le casque : seulement si demandé (sinon aucun calcul, aucun retard)
                hb.mark(health::kVoice, qpcNowSeconds());
                s.chainH.process(tmp.data(), n, s.fx, heardCount(s.fx, (int)n));   // effets AVANT le fader : le casque entend seulement ceux d'avant le repère « Écoute »
                hb.mark(health::kChain, qpcNowSeconds());
                if (k == 0) { vstRack.process(1, tmp.data(), (int)n); hb.mark(health::kVst, qpcNowSeconds()); }   // plugins VST3 du micro : seulement ceux cochés « aussi dans mon casque » (sinon rien : latence nulle)
                s.chainH.ambience(tmp.data(), n, s.fx, headHearsEcho(s.fx), headHearsReverb(s.fx));   // écho + réverb en parallèle, seulement si « m'entendre avec les effets » : la voix directe reste instantanée
                hb.mark(health::kAmbience, qpcNowSeconds());
                s.gainH->process(tmp.data(), shaped.data(), n, s.sends.headTargetSolo(anySolo));
                if (k != 0 && s.sends.duck.load()) for (UINT32 i = 0; i < n; ++i) shaped[i] *= duckG[i];
                for (UINT32 i = 0; i < n; ++i) mix[i] += shaped[i];
                hb.mark(health::kGain, qpcNowSeconds());
            }
            if (!micReady) std::fill(mix.begin(), mix.end(), 0.f);
            sb.renderStrip(sbHead, true, mix.data(), n, anySolo);   // pads dans le casque (jouent même si le micro n'est pas prêt)
            hb.mark(health::kPads, qpcNowSeconds());
            hbH.process(mix.data(), n, master.head);        // renfort du casque (comme les améliorations Windows d'avant), jamais dans le vocal ni le live
            outGainH.process(mix.data(), mix.data(), n, dbToLin(master.outHeadDb.load()));
            limH.process(mix.data(), n, master);          // sécurité : jamais au-dessus du plafond, latence nulle
            { double pk = gOutHead.load(); for (UINT32 i = 0; i < n; ++i) pk = std::max(pk, (double)std::fabs(mix[i])); gOutHead.store(pk); }
            hb.mark(health::kLimiter, qpcNowSeconds());
            for (UINT32 i = 0; i < n; ++i) for (int c = 0; c < hf.ch; ++c) floatToSample(data + (i * hf.ch + c) * bytes, hf.bits, mix[i]);
            hs.ren->ReleaseBuffer(n, 0); headWritten += n;
            const double tEnd = qpcNowSeconds(); hb.mark(health::kOut, tEnd); hb.end(tEnd);
        }
    });

    // Stream : partagé, flottant ; même somme avec les gains « stream ».
    threads.emplace_back([&] {
        audioThreadInit();
        std::vector<float> tmp, shaped, mix, mixO, mixV, duckG;
        health::Bus& sbh = master.healthStream;
        const bool obsAct = obsOk, vodAct = vodOk;                   // 2e sortie et VOD : seulement si elles ont pu s'ouvrir
        while (!gStop) {
            const bool gAll = gGate.checkpoint(gStop), gOne = streamLink->gate.checkpoint(gStop);
            if (gAll || gOne) sbh.forgetPrev();
            if (!ss.client) { master.duck.gain.store(1.f); master.micOut.store(0.f); Sleep(20); continue; }
            if (WaitForSingleObject(ss.event, 200) != WAIT_OBJECT_0) { UINT32 pd = 0; if (isGone(ss.client->GetCurrentPadding(&pd))) streamLink->broken.store(true); continue; }
            const int ch = ss.fmt->nChannels;
            BusyTimer busy(gBusyStreamNs);
            UINT32 pad = 0; if (isGone(ss.client->GetCurrentPadding(&pad))) { streamLink->broken.store(true); continue; }
            const UINT32 n = ss.bufferFrames - pad;
            if (n == 0) continue;
            sbh.begin(qpcNowSeconds(), n * 1000.0 / sr);                                  // mesure du cycle (voir audio_health.hpp)
            BYTE* data = nullptr;
            if (FAILED(ss.ren->GetBuffer(n, &data))) continue;
            float* f = reinterpret_cast<float*>(data);
            mix.assign(n, 0.f); shaped.assign(n, 0.f); if (obsAct) mixO.assign(n, 0.f); if (vodAct) mixV.assign(n, 0.f);
            duckG.assign(n, 1.f); bool duckDone = false;                // le micro est la première piste : sa décision vaut pour toutes les suivantes
            auto duck = [&](const float* voice, bool armed) { duckS.process(voice, duckG.data(), n, armed, master.duck.thresholdDb.load(), master.duck.db.load(), master.duck.releaseMs.load()); master.duck.gain.store(duckS.current()); duckDone = true; };
            const size_t nSlots = gSlotCount.load(std::memory_order_acquire);
            for (size_t k = 0; k < nSlots; ++k) {
                Source* sp = gSlots[k].load(std::memory_order_acquire);
                if (!sp || sp->removed.load(std::memory_order_relaxed)) continue;
                Source& s = *sp;
                const bool okS = pull(s, false, n, tmp);
                sbh.mark(health::kPull, qpcNowSeconds());
                if (!okS) continue;
                if (k != 0 && !duckDone) duck(nullptr, false);
                if (s.removable) s.teqS.process(tmp.data(), n, s.teq);
                sbh.mark(health::kTrackEq, qpcNowSeconds());
                s.nrS.process(tmp.data(), n, s.fx.nr.on.load(), s.fx.nr.amountPct.load() * 0.01f);   // d'abord le réseau, puis gate / égaliseur / compresseur sur le son nettoyé
                sbh.mark(health::kNoise, qpcNowSeconds());
                s.voiceS.process(tmp.data(), n, streamHearsVoice(s.fx), s.fx.voice.pitchSt.load(), s.fx.voice.formantSt.load());   // changeur de voix (stream seulement, +50 ms quand il est allumé)
                sbh.mark(health::kVoice, qpcNowSeconds());
                s.chainS.process(tmp.data(), n, s.fx, kFxCount);                   // le stream reçoit tous les effets actifs
                sbh.mark(health::kChain, qpcNowSeconds());
                if (k == 0) { vstRack.process(0, tmp.data(), (int)n); sbh.mark(health::kVst, qpcNowSeconds()); }   // plugins VST3 du micro (4 emplacements en série), avant écho et réverb
                if (k == 0) {                                       // ta voix finie (avant écho et réverb) : niveau pour le diagnostic, et décision du ducking
                    float pk = 0.f; for (UINT32 i = 0; i < n; ++i) pk = std::max(pk, std::fabs(tmp[i]));
                    const float dec = master.micOut.load() * std::exp(-(float)n / ((float)sr * 0.15f)); master.micOut.store(pk > dec ? pk : dec);
                    duck(tmp.data(), master.duck.on.load() && !s.sends.streamMute.load() && s.sends.streamDb.load() > -60.f);
                }
                s.chainS.ambience(tmp.data(), n, s.fx, s.fx.echo.on.load(), s.fx.rev.on.load());   // puis écho et réverb : chaque effet allumé s'entend dans le stream
                sbh.mark(health::kAmbience, qpcNowSeconds());
                s.gainS->process(tmp.data(), shaped.data(), n, s.sends.streamTarget());
                if (k != 0 && s.sends.duck.load()) for (UINT32 i = 0; i < n; ++i) shaped[i] *= duckG[i];
                if (obsAct) { addRouted(mix.data(), shaped.data(), n, s.routeS, s.sends.toStream.load()); addRouted(mixO.data(), shaped.data(), n, s.routeO, s.sends.toObs.load()); }   // chaque source choisit où elle part : stream (Discord) et/ou OBS
                else for (UINT32 i = 0; i < n; ++i) mix[i] += shaped[i];
                if (vodAct) addRouted(mixV.data(), shaped.data(), n, s.routeV, s.sends.toVod.load() && (!obsAct || s.sends.toObs.load()));   // VOD = le live, moins les pistes retirées de la VOD
                sbh.mark(health::kGain, qpcNowSeconds());
            }
            if (!duckDone) duck(nullptr, false);                        // micro absent : rien ne reste baissé
            sb.renderStrip(sbStream, false, mix.data(), n, false, obsAct ? mixO.data() : nullptr, vodAct ? mixV.data() : nullptr);
            sbh.mark(health::kPads, qpcNowSeconds());
            outGainS.process(mix.data(), mix.data(), n, dbToLin(master.outStreamDb.load()));
            limS.process(mix.data(), n, master);
            { double pk = gOutStream.load(); for (UINT32 i = 0; i < n; ++i) pk = std::max(pk, (double)std::fabs(mix[i])); gOutStream.store(pk); }
            sbh.mark(health::kLimiter, qpcNowSeconds());
            if (obsAct) {        // même traitement de sortie pour OBS : volume général, limiteur, crête, puis la file lue par le fil OBS
                outGainO.process(mixO.data(), mixO.data(), n, dbToLin(master.outObsDb.load()));
                limO.process(mixO.data(), n, master);
                double pk = master.obsPeak.load(); for (UINT32 i = 0; i < n; ++i) { mixO[i] = std::max(-1.f, std::min(1.f, mixO[i])); pk = std::max(pk, (double)std::fabs(mixO[i])); } master.obsPeak.store(pk);
                obsFeed.push(mixO.data(), n);
            }
            if (vodAct) {        // VOD : même volume général que le live, son propre limiteur
                outGainV.process(mixV.data(), mixV.data(), n, dbToLin((obsAct ? master.outObsDb : master.outStreamDb).load()));
                limV.process(mixV.data(), n, master);
                double pk = master.vodPeak.load(); for (UINT32 i = 0; i < n; ++i) { mixV[i] = std::max(-1.f, std::min(1.f, mixV[i])); pk = std::max(pk, (double)std::fabs(mixV[i])); } master.vodPeak.store(pk);
                vodFeed.push(mixV.data(), n);
            }
            for (UINT32 i = 0; i < n; ++i) { const float v = std::max(-1.f, std::min(1.f, mix[i])); for (int c = 0; c < ch; ++c) f[i * ch + c] = v; }
            ss.ren->ReleaseBuffer(n, 0);
            const double tEndS = qpcNowSeconds(); sbh.mark(health::kOut, tEndS); sbh.end(tEndS);
        }
    });

    // Sorties alimentées par une file du fil stream (live, VOD) : chacune a son propre réveil, car son câble a sa propre horloge.
    auto feedOutput = [&](Stream& out, Link* lk, ObsFeed& feed) {
        audioThreadInit();
        std::vector<float> tmp;
        while (!gStop) {
            const bool gAll = gGate.checkpoint(gStop), gOne = lk->gate.checkpoint(gStop);
            if (gAll || gOne) feed.reset();
            if (!out.client) { Sleep(20); continue; }
            if (WaitForSingleObject(out.event, 200) != WAIT_OBJECT_0) { UINT32 pd = 0; if (isGone(out.client->GetCurrentPadding(&pd))) lk->broken.store(true); continue; }
            const int ch = out.fmt->nChannels;
            UINT32 pad = 0; if (isGone(out.client->GetCurrentPadding(&pad))) { lk->broken.store(true); continue; }
            const UINT32 n = out.bufferFrames - pad;
            if (n == 0) continue;
            BYTE* data = nullptr;
            if (FAILED(out.ren->GetBuffer(n, &data))) continue;
            float* f = reinterpret_cast<float*>(data);
            tmp.resize(n); feed.pull(tmp.data(), n);
            for (UINT32 i = 0; i < n; ++i) for (int c = 0; c < ch; ++c) f[i * ch + c] = tmp[i];
            out.ren->ReleaseBuffer(n, 0);
        }
    };
    if (obsOk) threads.emplace_back([&] { feedOutput(os, obsLink, obsFeed); });
    if (vodOk) threads.emplace_back([&] { feedOutput(vs, vodLink, vodFeed); });

    if (hs.client) { BYTE* d0 = nullptr; HR(hs.ren->GetBuffer(hs.bufferFrames, &d0)); HR(hs.ren->ReleaseBuffer(hs.bufferFrames, AUDCLNT_BUFFERFLAGS_SILENT)); }
    for (auto& s : srcs) if (!s->isTone && s->cs.client) HR(s->cs.client->Start());
    if (hs.client) HR(hs.client->Start());
    if (ss.client) HR(ss.client->Start());
    if (obsOk) HR(os.client->Start());
    if (vodOk) HR(vs.client->Start());

    std::printf("Réglage Windows : %s.\n", gThrottleMsg);
    std::printf("En marche. Tab = source suivante, ↑/↓ casque, ←/→ stream, m = muet casque, s = muet stream,\n"
                "  g = gate, n = anti-bruit de voix (stream), e = égaliseur, c = compresseur, v = voix (p = préréglage), o = écho, r = réverb, h = écoute écho+réverb au casque, w = écoute de la voix changée au casque (de la source choisie), l = limiteur, 1-9 = pads, 0 = stop pads, q = quitter.\n\n");
    const int gateParticipants = 2 + (obsOk ? 1 : 0) + (vodOk ? 1 : 0) + (int)std::count_if(srcs.begin(), srcs.end(), [](const std::unique_ptr<Source>& x) { return !x->isTone; });   // fils casque + stream + une capture par source ouverte au lancement
    // Ouvre le flux d'un lien (fil audio du lien garé). Rend « » ou le code d'erreur de Windows ; en cas d'échec rien ne reste ouvert.
    auto openLink = [&](Link& l, IMMDevice* dev) -> std::string {
        std::string err; gHrThrows = true;
        try {
            if (l.ef) openExcl(*l.st, *l.ef, dev, l.capture, ea.headMs, sr);
            else { openStream(*l.st, dev, l.capture, 0); if (!isFloat(l.st->fmt) || l.st->fmt->nSamplesPerSec != 48000) throw HrFail{0x88890008UL}; }
        } catch (const HrFail& f) { err = hexHr((HRESULT)f.hr); closeStream(*l.st); }
        gHrThrows = false; return err;
    };
    auto startLink = [&](Link& l) -> std::string {
        std::string err; gHrThrows = true;
        try {
            if (&l == headLink) {
                if (SUCCEEDED(hs.client->GetService(__uuidof(IAudioClock), reinterpret_cast<void**>(&headClock))) && headClock) { if (FAILED(headClock->GetFrequency(&headClockFreq))) headClockFreq = 0; }
                BYTE* d0 = nullptr; HR(hs.ren->GetBuffer(hs.bufferFrames, &d0)); HR(hs.ren->ReleaseBuffer(hs.bufferFrames, AUDCLNT_BUFFERFLAGS_SILENT));
            }
            HR(l.st->client->Start());
        } catch (const HrFail& f) { err = hexHr((HRESULT)f.hr); }
        gHrThrows = false; return err;
    };
    auto flowList = [&](EDataFlow flow, std::vector<EndpointId>& out) { return listIds(en, flow, DEVICE_STATE_ACTIVE, out); };      // faux si Windows ne répond pas (on ne conclut alors rien)
    auto isActive = [&](const Link& l) { std::vector<EndpointId> v; if (!flowList(l.capture ? eCapture : eRender, v)) return true; for (const auto& e : v) if (e.id == l.id) return true; return false; };

    // Redémarrage léger de l'audio. Rend « » si tout est reparti, sinon la raison ; en cas d'échec les fils restent garés et le moteur se relance entièrement (jamais de reprise sur des flux à moitié rouverts).
    // Un périphérique débranché est simplement laissé de côté : la surveillance le rouvrira à son retour.
    auto softRestartAudio = [&]() -> std::string {
        struct Snap { UINT32 buf, per; int ch, bits; };
        auto snapOf = [](const Link& l) { return Snap{l.st->bufferFrames, l.st->periodFrames, l.ef ? l.ef->ch : 0, l.ef ? l.ef->bits : 0}; };
        auto same = [](const Snap& a, const Snap& b) { return a.buf == b.buf && a.per == b.per && a.ch == b.ch && a.bits == b.bits; };
        if (!gGate.pause(gateParticipants, 3000, gStop)) return TR("les fils audio n'ont pas répondu à temps", "the audio threads did not answer in time");
        std::vector<Snap> old; for (const auto& l : links) old.push_back(snapOf(*l));
        safeRelease(headClock); headClockFreq = 0;
        auto closeAll = [&] { for (auto& l : links) closeStream(*l->st); };
        closeAll();
        std::string err = TR("aucune tentative", "no attempt");
        for (int attempt = 0; attempt < 6 && !err.empty(); ++attempt) {      // un périphérique exclusif met parfois un instant à se libérer
            Sleep(attempt == 0 ? 120 : 250);
            err.clear();
            for (auto& l : links) {
                if (l->watch.lost()) continue;
                const std::string e = openLink(*l, l->dev);
                if (e.empty()) continue;
                if (!isActive(*l)) { l->watch.markLost(); if (l->src) l->src->lost.store(true); continue; }   // il vient d'être débranché
                err = TR("Windows a refusé de rouvrir un flux audio (", "Windows refused to reopen an audio stream (") + e + ")";
                closeAll(); break;
            }
        }
        if (!err.empty()) return err;
        for (size_t i = 0; i < links.size(); ++i) if (!links[i]->watch.lost() && !same(old[i], snapOf(*links[i]))) return TR("le format audio a changé (fréquence ou taille de tampon) : relance complète nécessaire", "the audio format changed (sample rate or buffer size): a full restart is needed");
        // état des files : producteurs rouverts → horloge à zéro ; toutes les sources (même ajoutées à chaud, dont la capture n'a pas bougé) → file vidée et estimation recalée
        for (auto& l : links) { l->open = !l->watch.lost(); l->broken.store(false); if (l->open && l->src) { l->src->clkH->reset(); l->src->clkS->reset(); } }
        const size_t nSl = gSlotCount.load(std::memory_order_acquire); const double tNow = qpcNowSeconds();
        for (size_t k = 0; k < nSl; ++k) {
            Source* sp = gSlots[k].load(std::memory_order_acquire);
            if (!sp || sp->isTone || !sp->readH) continue;
            sp->startedH = sp->startedS = false; sp->warmH = sp->warmS = false; sp->back.store(false);       // les sources redémarrent comme au lancement : muettes le temps de remplir la file
            sp->readH->resync(tNow); sp->readS->resync(tNow);
        }
        master.healthHead.resetCounters(); master.healthStream.resetCounters(); master.catchups = 0;   // page de santé repartie de zéro : on voit tout de suite si le grésillement revient
        for (auto& l : links) {
            if (!l->open) continue;
            const std::string e = startLink(*l);
            if (!e.empty()) return TR("Windows a refusé de redémarrer un flux audio (", "Windows refused to restart an audio stream (") + e + ")";
        }
        gGate.resume();
        return "";
    };

    // ── Reconnexion automatique : deux fois par seconde, chaque périphérique ouvert est vérifié (core/device_link.hpp décide, testé sous Linux).
    auto closeLink = [&](Link& l) {
        if (l.src) l.src->lost.store(true);
        if (!l.gate.pause(1, 1000, gStop)) return;                 // fil occupé : on réessaie au passage suivant
        if (&l == headLink) { safeRelease(headClock); headClockFreq = 0; }
        closeStream(*l.st); l.open = false; l.gate.resume();
    };
    auto reopenLink = [&](Link& l, const EndpointId& found) -> bool {
        IMMDevice* dev = nullptr; if (FAILED(en->GetDevice(widen(found.id).c_str(), &dev)) || !dev) return false;
        if (!l.gate.pause(1, 1000, gStop)) { safeRelease(dev); return false; }
        std::string e = openLink(l, dev);
        if (e.empty()) { e = startLink(l); if (!e.empty()) { if (&l == headLink) { safeRelease(headClock); headClockFreq = 0; } closeStream(*l.st); } }
        const bool ok = e.empty();
        if (ok) {
            safeRelease(l.dev); l.dev = dev; l.open = true; l.broken.store(false);
            { std::lock_guard<std::mutex> g(srcMx);
              l.id = found.id; l.name = found.name;
              if (std::string(l.role) == "mic") { micId = found.id; dir.micName = found.name; }
              else if (&l == headLink) dir.headName = found.name; }
            const size_t nSl = gSlotCount.load(std::memory_order_acquire);
            if (l.src) {                                             // entrée : horloge neuve (la période peut différer), puis chaque chemin se recale
                const UINT32 per = l.ef ? l.st->bufferFrames : l.st->periodFrames;
                std::lock_guard<std::mutex> g(srcMx);                // le bilan de dérive (API) lit ces horloges
                *l.src->clkH = ProducerClock(sr, per); *l.src->clkS = ProducerClock(sr, per);
                l.src->rejoinH.store(true); l.src->rejoinS.store(true); l.src->back.store(true); l.src->lost.store(false);
            } else for (size_t k = 0; k < nSl; ++k) {                // sortie : ses files se sont remplies pendant la coupure, on jette ce vieux son
                Source* sp = gSlots[k].load(std::memory_order_acquire); if (!sp || sp->isTone) continue;
                if (&l == headLink) { sp->rejoinH.store(true); sp->fx.periodFrames = (int)hs.bufferFrames; }
                else if (&l == streamLink) sp->rejoinS.store(true);
            }
        } else { safeRelease(dev); std::printf("\n[!] %s : impossible de rouvrir pour l'instant (%s), nouvel essai bientôt.\n", l.name.c_str(), e.c_str()); }
        l.gate.resume();
        return ok;
    };
    // Piste « périphérique » ajoutée à chaud : on remplace sa capture (nul = silence en attendant). Appelé avec srcMx pris.
    auto swapCapture = [&](Source* p, const std::string* id) -> bool {
        p->stopCap.store(true); if (p->capThread.joinable()) p->capThread.join(); p->stopCap.store(false);
        closeDyn(p->dc); p->dc = DynCap{}; p->capBroken.store(false);
        bool ok = false; IMMDevice* dev = nullptr;
        if (id && SUCCEEDED(en->GetDevice(widen(*id).c_str(), &dev)) && dev) {
            ok = openDeviceCapture(dev, p->dc).empty() && SUCCEEDED(p->dc.client->Start());
            if (!ok) { closeDyn(p->dc); p->dc = DynCap{}; }
            safeRelease(dev);
        }
        p->capThread = std::thread(dynCaptureLoop, p, sr);
        return ok;
    };
    auto idsOf = [](const std::vector<EndpointId>& v) { std::set<std::string> s; for (const auto& e : v) s.insert(e.id); return s; };
    // Popups : on n'annonce rien pendant les premières secondes (au démarrage de Windows, les périphériques USB arrivent les uns après les autres).
    popup::ArrivalWatch arrivals; const double popupAfter = qpcNowSeconds() + 8.0;
    auto pollLinks = [&] {
        std::vector<popup::Change> unplugged, returned; std::set<std::string> returning;   // returning : matériel perdu ou tout juste revenu
        std::vector<EndpointId> ins, outs;
        if (!flowList(eCapture, ins) || !flowList(eRender, outs)) return;
        const double now = qpcNowSeconds();
        // Perdu : on attend le même périphérique (ou le même nom sur une autre prise). Sinon : seulement l'identifiant exact.
        auto find = [](const LinkWatch& w, const std::string& id, const std::string& name, const std::set<std::string>& known, const std::vector<EndpointId>& act) {
            if (w.lost()) return id.empty() ? std::max(-1, findConfigured(name, act)) : findReturned(id, name, known, act);
            for (size_t i = 0; i < act.size(); ++i) if (act[i].id == id) return (int)i;
            return -1;
        };
        for (auto& up : links) {
            Link& l = *up; const std::vector<EndpointId>& act = l.capture ? ins : outs;
            const int k = find(l.watch, l.id, l.name, l.known, act);
            const bool was = l.watch.lost();
            const bool retry = l.watch.poll(k >= 0, l.broken.load(), now);
            if (!l.watch.lost()) { l.known = idsOf(act); continue; }
            returning.insert(popup::shortName(l.name));
            if (!was) std::printf("\n[!] %s : débranché. Soriq attend son retour, le reste continue.\n", l.name.c_str());
            if (l.open) closeLink(l);
            if (retry && !l.open && k >= 0) {
                const bool ok = reopenLink(l, act[(size_t)k]);
                l.watch.reopened(ok, qpcNowSeconds());
                if (ok) { std::printf("\n%s : reconnecté.\n", l.name.c_str()); if (l.announced) { l.announced = false; returned.push_back({l.role, l.name}); } }
            }
        }
        std::lock_guard<std::mutex> g(srcMx);
        std::vector<api::LostDevice> gone;
        for (const auto& l : links) if (l->watch.lost()) {
            gone.push_back({l->role, l->name, l->watch.failedOnce()});
            if (!l->announced && now >= popupAfter) { l->announced = true; unplugged.push_back({l->role, l->name}); }
        }
        for (size_t i = 0; i < apiMap.size(); ++i) {
            Source* p = apiMap[i]; if (!p || !p->removable || p->kind != "device" || p->removed.load()) continue;
            const std::string name = apiSrcs[i].origName.empty() ? apiSrcs[i].name : apiSrcs[i].origName;   // nom Windows de départ (la piste a pu être renommée)
            const int k = find(p->watch, p->key, name, p->known, ins);
            const bool retry = p->watch.poll(k >= 0, p->capBroken.load(), now);
            if (!p->watch.lost()) { p->known = idsOf(ins); continue; }
            returning.insert(popup::shortName(name));
            p->lost.store(true);
            if (p->dc.client) swapCapture(p, nullptr);
            if (retry && k >= 0) {
                const bool ok = swapCapture(p, &ins[(size_t)k].id);
                p->watch.reopened(ok, qpcNowSeconds());
                if (ok) { p->key = ins[(size_t)k].id; apiSrcs[i].key = p->key; p->rejoinH.store(true); p->rejoinS.store(true); p->back.store(true); p->lost.store(false); std::printf("\n%s : reconnecté.\n", apiSrcs[i].name.c_str()); if (p->announced) { p->announced = false; returned.push_back({"source", apiSrcs[i].name}); } continue; }
            }
            gone.push_back({"source", apiSrcs[i].name, p->watch.failedOnce()});
            if (!p->announced && now >= popupAfter) { p->announced = true; unplugged.push_back({"source", apiSrcs[i].name}); }
        }
        lostNow = std::move(gone);
        for (const auto& c : popup::changeCards(unplugged, false)) popupwin::post(c);
        for (const auto& c : popup::changeCards(returned, true)) popupwin::post(c);
        // périphériques branchés que Soriq n'utilise pas (les siens sont annoncés par leur reconnexion)
        std::set<std::string> mine; for (const auto& l : links) mine.insert(l->id);
        for (size_t i = 0; i < apiMap.size(); ++i) { const Source* p = apiMap[i]; if (p && p->removable && p->kind == "device" && !p->removed.load()) mine.insert(p->key); }
        std::vector<EndpointId> all = ins; all.insert(all.end(), outs.begin(), outs.end());
        for (const auto& n : arrivals.poll(all, mine, returning, now, now < popupAfter)) popupwin::post(popup::arrivalCard(n));
    };
    auto lastLinkPoll = std::chrono::steady_clock::now();
    size_t sel = 0;
    auto lastDraw = std::chrono::steady_clock::now() - std::chrono::seconds(1);   // l'écriture dans la console coûte cher sous Windows : on rafraîchit 4 fois par seconde, pas 16
    for (;;) {
        if (gSoftRestartRequested.exchange(false) && !gRestartRequested.load()) {
            std::printf("\nRedémarrage de l'audio demandé : fermeture puis réouverture des flux…\n");
            const auto tR0 = std::chrono::steady_clock::now();
            const std::string e = softRestartAudio();
            const int ms = (int)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - tR0).count();
            gArLastMs = ms;
            if (e.empty()) { { std::lock_guard<std::mutex> g(gArMx); gArMsg.clear(); } ++gArCount; gArState = 2; std::printf("Audio redémarré en %d ms.\n", ms); }
            else { { std::lock_guard<std::mutex> g(gArMx); gArMsg = e; } gArState = 3; std::printf("Redémarrage de l'audio impossible : %s.\nRelance complète du moteur…\n", e.c_str()); gRestartRequested = true; }
        }
        if (!gRestartRequested.load() && std::chrono::steady_clock::now() - lastLinkPoll >= std::chrono::milliseconds(500)) { lastLinkPoll = std::chrono::steady_clock::now(); pollLinks(); }
        if (gQuitRequested.load()) { std::printf("\nArrêt demandé depuis la zone de notification.\n"); break; }
        if (gRestartRequested.load()) { std::printf("\nRedémarrage du moteur demandé depuis la page : arrêt propre, puis relance…\n"); break; }
        bool keyHit = false;
        if (_kbhit()) {
            keyHit = true;
            int k = _getch();
            Source& s = *srcs[sel];
            if (k == 0 || k == 224) {
                k = _getch();
                if (k == 72) s.sends.headDb = StripSends::clampDb(s.sends.headDb.load() + 1.f);
                else if (k == 80) s.sends.headDb = StripSends::clampDb(s.sends.headDb.load() - 1.f);
                else if (k == 77) s.sends.streamDb = StripSends::clampDb(s.sends.streamDb.load() + 1.f);
                else if (k == 75) s.sends.streamDb = StripSends::clampDb(s.sends.streamDb.load() - 1.f);
            } else if (k == 9) sel = (sel + 1) % srcs.size();
            else if (k == 'm' || k == 'M') s.sends.headMute = !s.sends.headMute.load();
            else if (k == 's' || k == 'S') s.sends.streamMute = !s.sends.streamMute.load();
            else if (k >= '1' && k <= '9') sb.play((size_t)(k - '1'));
            else if (k == '0') sb.stopAll();
            else if (k == 'g' || k == 'G') s.fx.gate.on = !s.fx.gate.on.load();
            else if (k == 'e' || k == 'E') s.fx.eq.on = !s.fx.eq.on.load();
            else if (k == 'c' || k == 'C') s.fx.comp.on = !s.fx.comp.on.load();
            else if (k == 'n' || k == 'N') s.fx.nr.on = !s.fx.nr.on.load();
            else if (k == 'r' || k == 'R') s.fx.rev.on = !s.fx.rev.on.load();
            else if (k == 'o' || k == 'O') s.fx.echo.on = !s.fx.echo.on.load();
            else if (k == 'v' || k == 'V') s.fx.voice.on = !s.fx.voice.on.load();
            else if (k == 'p' || k == 'P') {      // préréglage de voix suivant : femme → homme grave → homme très grave (et allume le changeur)
                static const float pre[3][2] = {{6.f, 3.f}, {-4.f, -1.5f}, {-8.f, -3.f}}; static int cur = -1; cur = (cur + 1) % 3;
                s.fx.voice.pitchSt = pre[cur][0]; s.fx.voice.formantSt = pre[cur][1]; s.fx.voice.on = true;
            }
            else if (k == 'h' || k == 'H') s.fx.monitorFx = !s.fx.monitorFx.load();
            else if (k == 'w' || k == 'W') s.fx.monitorVoice = !s.fx.monitorVoice.load();
            else if (k == 'l' || k == 'L') master.limiterOn = !master.limiterOn.load();
            else if (k == 'q' || k == 'Q') break;
        }
        const bool draw = keyHit || std::chrono::steady_clock::now() - lastDraw >= std::chrono::milliseconds(250);
        if (draw) lastDraw = std::chrono::steady_clock::now();
        if (draw) {
        Source& s = *srcs[sel];
        const double pk = s.peak.exchange(0.0);
        const int bars = std::min(12, static_cast<int>(pk * 24));
        std::string nm = s.name.substr(0, 22);
        const double oh = gOutHead.exchange(0.0), os_ = gOutStream.exchange(0.0); master.obsPeak.store(0.0);
        const double inDb = pk > 1e-5 ? 20.0 * std::log10(pk) : -99.0;      // niveau d'entrée de la source (pour régler le seuil du gate)
        if (!gAppMode) std::printf("\r [%zu/%zu] %-14s entrée %+6.1f dBFS | Casque %+5.1f%s Stream %+5.1f%s | effets G%s E%s C%s N%s V%s O%s R%s%s | limiteur %s | ECRIT %.2f/%.2f ", sel + 1, srcs.size(), nm.substr(0, 14).c_str(), inDb,
                    s.sends.headDb.load(), s.sends.headMute ? "(M)" : "   ", s.sends.streamDb.load(), s.sends.streamMute ? "(M)" : "   ",
                    s.fx.gate.on ? "+" : "-", s.fx.eq.on ? "+" : "-", s.fx.comp.on ? "+" : "-", s.fx.nr.on ? "+" : "-", s.fx.voice.on ? "+" : "-", s.fx.echo.on ? "+" : "-", s.fx.rev.on ? "+" : "-", s.fx.monitorFx ? "(casque)" : "", master.limiterOn ? "oui" : "non", oh, os_);
        (void)bars;
        }
        {   // charge : une mesure par seconde (temps passé à calculer / temps écoulé), et CPU total du processus en % d'UN cœur
            static auto tPrev = std::chrono::steady_clock::now(); static long long hPrev = 0, sPrev = 0; static unsigned long long cpuPrev = 0; static float shown[3] = {0, 0, 0};
            const auto now = std::chrono::steady_clock::now(); const double dt = std::chrono::duration<double>(now - tPrev).count();
            if (dt >= 1.0) {
                FILETIME c, e, kt, ut; GetProcessTimes(GetCurrentProcess(), &c, &e, &kt, &ut);
                const unsigned long long cpu = ((((unsigned long long)kt.dwHighDateTime << 32) | kt.dwLowDateTime) + (((unsigned long long)ut.dwHighDateTime << 32) | ut.dwLowDateTime));
                const long long h = gBusyHeadNs.load(), st = gBusyStreamNs.load();
                // lissage (moyenne glissante sur ~5 s) : le temps CPU d'un processus Windows n'est compté qu'à ~15 ms près, la mesure brute saute d'une seconde à l'autre
                static bool first = true; const float k = first ? 1.f : 0.2f; first = false;
                const float raw[3] = {(float)((h - hPrev) * 1e-9 / dt * 100.0), (float)((st - sPrev) * 1e-9 / dt * 100.0), (float)((cpu - cpuPrev) * 1e-7 / dt * 100.0)};
                for (int i = 0; i < 3; ++i) shown[i] += k * (raw[i] - shown[i]);
                master.loadHeadPct = shown[0]; master.loadStreamPct = shown[1]; master.loadProcessPct = shown[2];
                tPrev = now; hPrev = h; sPrev = st; cpuPrev = cpu;
                // santé des fils audio : fenêtre « 10 dernières secondes » + avertissement dans la console quand un cycle a dépassé son temps (coupure certaine) ou quand Windows a réveillé le fil trop tard
                master.healthHead.roll(); master.healthStream.roll();
                static unsigned long overPrev[2] = {0, 0}, latePrev[2] = {0, 0}; static std::chrono::steady_clock::time_point lastWarn[2];
                health::Bus* buses[2] = {&master.healthHead, &master.healthStream}; const char* names[2] = {"casque", "stream"};
                for (int bi = 0; bi < 2; ++bi) {
                    const health::Bus::Snap hs2 = buses[bi]->snap();
                    if (hs2.over < overPrev[bi]) overPrev[bi] = hs2.over;       // compteurs remis à zéro depuis la page
                    if (hs2.late < latePrev[bi]) latePrev[bi] = hs2.late;
                    const bool newOver = hs2.over > overPrev[bi], newLate = hs2.late > latePrev[bi] + 2;
                    if ((newOver || newLate) && now - lastWarn[bi] > std::chrono::seconds(5)) {
                        lastWarn[bi] = now;
                        if (newOver) std::printf("\n[!] %s : un cycle a duré %.1f ms pour un tampon de %.1f ms (étape la plus lente : %s). Ça peut craquer.\n", names[bi], hs2.lastOverMs, hs2.periodMs, health::stageLabel(hs2.lastOverStage));
                        else std::printf("\n[!] %s : Windows a réveillé le fil audio en retard (jusqu'à %.1f ms entre deux cycles pour %.1f ms attendus).\n", names[bi], hs2.gapRecentMs, hs2.periodMs);
                    }
                    overPrev[bi] = hs2.over; latePrev[bi] = hs2.late;
                }
            }
            if (draw && !gAppMode) std::printf("| charge casque %.1f%% stream %.1f%% moteur %.1f%% ", shown[0], shown[1], shown[2]);
        }
        if (draw && !gAppMode) std::fflush(stdout);
        Sleep(60);
    }
    gStop = true;
    hotkeywin::stop();                                                   // avant de libérer les sources : plus aucune touche ne doit les toucher
    for (auto& t : threads) t.join();
    vstMain->join();                                                     // enregistre l'état des plugins et les décharge (sur leur fil), après l'arrêt de l'audio
    for (auto& d : dynSrcs) { if (d->capThread.joinable()) d->capThread.join(); closeDyn(d->dc); }
    if (saveSettings) saveSettings();                                    // dernière sauvegarde, après l'arrêt des fils

    std::printf("\n\n=== Bilan ===\n");
    for (auto& up : srcs) {
        Source& s = *up;
        if (s.isTone) { std::printf("%-30s source de test (aucun bilan)\n", s.name.c_str()); continue; }
        const DriftStats& a = s.readH->stats(); const DriftStats& b = s.readS->stats();
        std::printf("%-30s casque : underruns %lu, débord. %lu, file ≈ %.2f ms | stream : underruns %lu, débord. %lu, file ≈ %.2f ms, écart %+.0f ppm\n",
                    s.name.substr(0, 30).c_str(), a.underruns, s.overH.load(), framesToMs((a.minLeft + a.maxLeft) / 2.0, sr),
                    b.underruns, s.overS.load(), framesToMs((b.minLeft + b.maxLeft) / 2.0, sr), (b.lastRatio - 1.0) * 1e6);
    }
    for (auto& s : srcs) closeStream(s->cs);
    closeStream(hs); closeStream(ss); if (obsOk) closeStream(os); if (vodOk) closeStream(vs);
    for (auto& l : links) safeRelease(l->dev);
    return 0;
}

#include "appmode.hpp"   // mode application : soriq.ini, zone de notification, fenêtre Edge (v0.25)


int main(int argc, char** argv) {
    { int code = 0; if (vstwin::probeMainIfRequested(&code)) return code; }   // processus d'examen d'un plugin VST3 (lancé par le moteur lui-même)
    SetConsoleOutputCP(CP_UTF8);
    gThrottleMsg = windowsNoThrottle();
    DWORD pids[2];
#ifdef SORIQ_GUI
    const bool ownConsole = false;                                         // exécutable « fenêtré » : jamais de console
    const bool appRequested = true;
#else
    const bool ownConsole = GetConsoleProcessList(pids, 2) <= 1;
    const bool appRequested = argc >= 2 && std::string(argv[1]) == "app";
#endif
    (void)pids;
    int rc = 1;
    if (appRequested) {
        gAppMode = true;
        rc = appMain();
    } else if (argc >= 2 && std::string(argv[1]) == "run") {
        HR(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
        IMMDeviceEnumerator* en = nullptr;
        HR(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(&en)));
        rc = engineMain(en, parseEngineArgs(argc, argv));
        safeRelease(en); CoUninitialize();
    } else {
        std::printf("Usage : soriq_engine app                                  (mode application : lit soriq.ini)\n"
                    "        soriq_engine run --mic NOM --head NOM --stream NOM [--src NOM]... [--tone]\n");
    }
    if (gRestartRequested.load()) {
        if (relaunchSelf(ownConsole)) return rc;                           // la nouvelle fenêtre prend le relais ; celle-ci se ferme sans attendre
        std::printf("\nRelance automatique impossible : relance soriq_engine.exe à la main.\n");
    }
    if (ownConsole && !gAppMode) { std::printf("\nAppuie sur Entrée pour fermer.\n"); std::getchar(); }
    return rc;
}
