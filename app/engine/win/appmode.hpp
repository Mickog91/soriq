// Mode « application » de Soriq (v0.25) : un double-clic suffit, plus de .bat.
//   - réglages de démarrage dans soriq.ini (à côté du .exe), créé au premier lancement avec les périphériques par défaut de Windows ;
//   - pas de console : le journal va dans soriq.log ;
//   - icône dans la zone de notification (Ouvrir / Redémarrer l'audio / Lancer avec Windows / Quitter) ;
//   - ouverture de la page dans une fenêtre Edge « application » (sinon dans le navigateur par défaut) ;
//   - une seule instance : relancer Soriq ré-ouvre simplement la fenêtre.
// Inclus par soriq_engine.cpp (même unité de compilation : utilise gStop, gQuitRequested, gAppMode, engineMain…).
#pragma once
#include "../core/lang.hpp"
#include <algorithm>
#include <fstream>
#include <sstream>
#include "../core/ini.hpp"

namespace appmode {

static std::string exeDir() {
    char exe[MAX_PATH] = {0}; GetModuleFileNameA(nullptr, exe, MAX_PATH);
    std::string b = exe; return b.substr(0, b.find_last_of("\\/") + 1);
}
static std::wstring wide8(const std::string& u) {
    if (u.empty()) return std::wstring();
    const int n = MultiByteToWideChar(CP_UTF8, 0, u.c_str(), (int)u.size(), nullptr, 0);
    std::wstring w((size_t)n, L'\0'); MultiByteToWideChar(CP_UTF8, 0, u.c_str(), (int)u.size(), &w[0], n); return w;
}
using soriq::ini::Ini;
using soriq::ini::lower;
static std::string lowerStr(const std::string& x) { return lower(x); }
static std::string trimStr(const std::string& x) { return soriq::ini::trim(x); }
static Ini readIni(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return Ini();
    std::stringstream ss; ss << f.rdbuf(); return soriq::ini::parse(ss.str());
}
static std::string iniFirst(const Ini& i, const char* k) { return i.first(k); }

static std::string defaultEndpointName(IMMDeviceEnumerator* en, EDataFlow flow, const std::vector<Endpoint>& eps) {
    IMMDevice* d = nullptr;
    if (FAILED(en->GetDefaultAudioEndpoint(flow, eConsole, &d)) || !d) return eps.empty() ? std::string() : eps.front().name;
    LPWSTR id = nullptr; std::string want;
    if (SUCCEEDED(d->GetId(&id)) && id) { want = narrow(id); CoTaskMemFree(id); }
    safeRelease(d);
    for (const auto& e : eps) if (e.id == want) return e.name;
    return eps.empty() ? std::string() : eps.front().name;
}

// Premier lancement : soriq.ini avec le micro et la sortie par défaut de Windows ; le stream va sur le câble virtuel « CABLE Input » s'il existe.
static bool writeDefaultIni(const std::string& path, IMMDeviceEnumerator* en) {
    auto caps = listEndpoints(en, eCapture), rens = listEndpoints(en, eRender);
    const std::string mic = defaultEndpointName(en, eCapture, caps), head = defaultEndpointName(en, eRender, rens);
    std::string stream; bool cable = false;
    for (const auto& r : rens) if (lowerStr(r.name).find("cable in") != std::string::npos) { stream = r.name; cable = true; break; }
    if (stream.empty()) stream = head;
    std::ostringstream o;
    o << TR("# Soriq : réglages de démarrage.\n"
         "# Remplace les noms ci-dessous (un morceau du nom suffit s'il est unique), enregistre le fichier,\n"
         "# puis quitte Soriq (icône de la zone de notification > Quitter) et relance-le.\n#\n"
         "# micro   : ton micro\n# casque  : la sortie où tu t'écoutes\n# stream  : la sortie lue par ton logiciel de stream (en général « CABLE Input »)\n\n", "# Soriq: startup settings.\n# Replace the names below (part of the name is enough if it is unique), save the file,\n# then quit Soriq (notification area icon > Quit) and launch it again.\n#\n# micro   : your mic\n# casque  : the output you listen on\n# stream  : the output read by your streaming software (usually “CABLE Input”)\n\n");
    o << "micro=" << mic << "\ncasque=" << head << "\nstream=" << stream << "\n\n";
    if (!cable) o << TR("# Attention : aucun câble virtuel « CABLE Input » détecté. Le stream est réglé sur la même sortie que le casque ;\n"
                     "# installe un câble virtuel puis remplace la ligne « stream= » par son nom.\n\n", "# Warning: no “CABLE Input” virtual cable detected. The stream is set to the same output as the headphones;\n# install a virtual cable, then put its name on the “stream=” line.\n\n");
    o << TR("# Entrées supplémentaires à ouvrir au lancement (une ligne par source) :\n# source=Nom de l'entrée\n\n"
         "port=17900\n\n# Ouvrir la fenêtre au lancement de Soriq (1 = oui, 0 = non : seule l'icône de la zone de notification apparaît) :\nouvrir_fenetre=1\n\n# Dossier des sons du soundboard (par défaut : le dossier « sons » à côté de Soriq.exe ; on y ajoute des sons depuis la page Soundboard) :\n# sons=C:\\Users\\toi\\Sons\n\n"
         "# Périphériques détectés au premier lancement\n# Entrées :\n", "# Extra inputs to open at launch (one line per source):\n# source=Input name\n\nport=17900\n\n# Open the window when Soriq launches (1 = yes, 0 = no: only the notification area icon shows):\nouvrir_fenetre=1\n\n# Soundboard sounds folder (default: the “sons” folder next to Soriq.exe; sounds are added from the Soundboard page):\n# sons=C:\\Users\\you\\Sounds\n\n# Devices detected at first launch\n# Inputs:\n");
    for (const auto& c : caps) o << "#   " << c.name << "\n";
    o << "# Sorties :\n";
    for (const auto& r : rens) o << "#   " << r.name << "\n";
    std::ofstream f(path, std::ios::binary | std::ios::trunc);
    if (!f) return false;
    f << o.str(); return true;
}

// ---- ouverture de la page ----------------------------------------------------------------------------------------
static bool waitPort(int port, int maxMs) {
    WSADATA w; if (WSAStartup(MAKEWORD(2, 2), &w) != 0) return false;
    bool ok = false;
    for (int t = 0; t < maxMs && !ok && !gStop.load(); t += 150) {
        SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (s != INVALID_SOCKET) {
            sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons((u_short)port); a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
            ok = connect(s, reinterpret_cast<sockaddr*>(&a), sizeof a) == 0; closesocket(s);
        }
        if (!ok) Sleep(150);
    }
    WSACleanup(); return ok;
}
static int gUiPort = 17900;
// ---- fenêtre de l'interface : on la retrouve par sa classe (Edge/Chrome) et son titre ----
struct UiFind { int port; HWND found; };
static BOOL CALLBACK findUiProc(HWND h, LPARAM lp) {
    UiFind* c = reinterpret_cast<UiFind*>(lp);
    if (!IsWindowVisible(h)) return TRUE;
    wchar_t cls[64] = {0}; GetClassNameW(h, cls, 63);
    if (wcscmp(cls, L"Chrome_WidgetWin_1") != 0) return TRUE;
    wchar_t t[256] = {0}; GetWindowTextW(h, t, 255);
    const std::wstring ti = t;
    if (ti.find(L"Soriq") != std::wstring::npos || ti.find(L"127.0.0.1:" + std::to_wstring(c->port)) != std::wstring::npos) { c->found = h; return FALSE; }
    return TRUE;
}
static HWND findUiWindow(int port) { UiFind c{port, nullptr}; EnumWindows(findUiProc, reinterpret_cast<LPARAM>(&c)); return c.found; }
// Windows 10+ : le processus est « per-monitor DPI aware » (manifeste). Filet de sécurité si le manifeste manquait : on le demande à l'exécution.
static void makeDpiAware() {
    HMODULE u = GetModuleHandleW(L"user32.dll"); if (!u) return;
    typedef BOOL (WINAPI *CtxFn)(HANDLE);
    CtxFn f = reinterpret_cast<CtxFn>(reinterpret_cast<void*>(GetProcAddress(u, "SetProcessDpiAwarenessContext")));
    if (f && f(reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-4)))) return;   // PER_MONITOR_AWARE_V2
    typedef BOOL (WINAPI *OldFn)();
    OldFn g = reinterpret_cast<OldFn>(reinterpret_cast<void*>(GetProcAddress(u, "SetProcessDPIAware")));
    if (g) g();
}
static int uiScalePercent(HWND h) {
    typedef UINT (WINAPI *DpiFn)(HWND);
    HMODULE u = GetModuleHandleW(L"user32.dll");
    DpiFn f = u ? reinterpret_cast<DpiFn>(reinterpret_cast<void*>(GetProcAddress(u, "GetDpiForWindow"))) : nullptr;
    const UINT d = f ? f(h) : 96;
    return d >= 96 && d <= 768 ? static_cast<int>(d * 100 / 96) : 100;
}
// Au lancement : fenêtre centrée sur l'écran où elle s'ouvre (environ 70 % de large, 80 % de haut, avec des bornes).
static void centerUiWindow(HWND h) {
    if (IsZoomed(h) || IsIconic(h)) return;
    MONITORINFO mi{}; mi.cbSize = sizeof mi;
    if (!GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTOPRIMARY), &mi)) return;
    const int aw = mi.rcWork.right - mi.rcWork.left, ah = mi.rcWork.bottom - mi.rcWork.top;
    const int sc = uiScalePercent(h);                              // les bornes (900-1280 x 620-820) valent à 100 % ; on les suit avec la mise à l'échelle de l'écran
    int w = aw * 70 / 100, hh = ah * 80 / 100;
    w = (std::max)((std::min)(900 * sc / 100, aw), (std::min)(w, 1280 * sc / 100)); hh = (std::max)((std::min)(620 * sc / 100, ah), (std::min)(hh, 820 * sc / 100));
    const int x = mi.rcWork.left + (aw - w) / 2, y = mi.rcWork.top + (ah - hh) / 2;
    SetWindowPos(h, nullptr, x, y, w, hh, SWP_NOZORDER | SWP_NOACTIVATE);
}
static DWORD WINAPI placeUiThread(LPVOID arg) {
    const int port = static_cast<int>(reinterpret_cast<INT_PTR>(arg));
    for (int i = 0; i < 160; ++i) {                              // jusqu'à ~8 s : le temps qu'Edge crée sa fenêtre
        const HWND h = findUiWindow(port);
        if (h) { centerUiWindow(h); return 0; }
        Sleep(50);
    }
    return 0;
}
// Appelé par la page quand l'animation d'ouverture est finie : la fenêtre passe en grand (agrandie, barre des tâches visible).
static bool maximizeUiWindow() {
    const HWND h = findUiWindow(gUiPort);
    if (!h) return false;
    ShowWindow(h, SW_MAXIMIZE);
    return true;
}
static volatile LONG gUiLaunchTick = 0;
// fromTray : ouverte depuis l'icône près de l'horloge (sans animation d'ouverture) ; sinon depuis le bureau / au lancement (avec animation).
// Une fenêtre Soriq déjà ouverte (ou en cours d'ouverture) est simplement ramenée devant : pas de doublon.
static void openUi(int port, bool fromTray = false) {
    const HWND ex = findUiWindow(port);
    if (ex) {
        if (IsIconic(ex)) ShowWindow(ex, SW_RESTORE);
        SetForegroundWindow(ex);
        return;
    }
    const LONG now = static_cast<LONG>(GetTickCount()), last = gUiLaunchTick;
    if (last != 0 && static_cast<LONG>(now - last) < 8000 && static_cast<LONG>(now - last) >= 0) return;   // Edge est en train d'ouvrir la fenêtre
    InterlockedExchange(&gUiLaunchTick, now ? now : 1);
    const std::wstring url = L"http://127.0.0.1:" + std::to_wstring(port) + L"/";
    const std::wstring arg = L"--app=" + url + (fromTray ? L"?app=1&tray=1" : L"?app=1");   // app=1 : la page sait qu'elle est dans la fenêtre Soriq ; tray=1 : pas d'animation
    HINSTANCE r = ShellExecuteW(nullptr, L"open", L"msedge.exe", arg.c_str(), nullptr, SW_SHOWNORMAL);
    if ((INT_PTR)r <= 32) { ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL); return; }   // pas d'Edge : navigateur par défaut
    HANDLE t = CreateThread(nullptr, 0, placeUiThread, reinterpret_cast<LPVOID>(static_cast<INT_PTR>(port)), 0, nullptr);
    if (t) CloseHandle(t);
}

// ---- icône de la zone de notification ----------------------------------------------------------------------------
static const UINT WM_TRAYICON = WM_APP + 1, WM_TRAYCLEAN = WM_APP + 2;
enum { ID_OPEN = 1, ID_AUDIO, ID_AUTOSTART, ID_FOLDER, ID_QUIT };
static HWND gTrayWnd = nullptr;
static UINT gTaskbarCreated = 0;
static const wchar_t* kRunKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";

// Lancement par Windows à l'ouverture de session : l'entrée de démarrage ajoute --silencieux, donc pas de fenêtre, seulement l'icône de la zone de notification.
static bool silentLaunch() { const std::wstring c = GetCommandLineW(); return c.find(L"--silencieux") != std::wstring::npos; }

static bool autostartOn() {
    HKEY k; if (RegOpenKeyExW(HKEY_CURRENT_USER, kRunKey, 0, KEY_READ, &k) != ERROR_SUCCESS) return false;
    const bool on = RegQueryValueExW(k, L"Soriq", nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS; RegCloseKey(k); return on;
}
static void setAutostart(bool on) {
    HKEY k; if (RegOpenKeyExW(HKEY_CURRENT_USER, kRunKey, 0, KEY_SET_VALUE, &k) != ERROR_SUCCESS) return;
    if (on) {
        wchar_t exe[2048]; const DWORD n = GetModuleFileNameW(nullptr, exe, 2048);
        if (n > 0 && n < 2048) { const std::wstring v = L"\"" + std::wstring(exe) + L"\" --silencieux"; RegSetValueExW(k, L"Soriq", 0, REG_SZ, reinterpret_cast<const BYTE*>(v.c_str()), (DWORD)((v.size() + 1) * sizeof(wchar_t))); }
    } else RegDeleteValueW(k, L"Soriq");
    RegCloseKey(k);
}
static NOTIFYICONDATAW trayData() {
    NOTIFYICONDATAW nid{}; nid.cbSize = sizeof nid; nid.hWnd = gTrayWnd; nid.uID = 1;
    nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP; nid.uCallbackMessage = WM_TRAYICON;
    HICON ic = (HICON)LoadImageW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_SHARED);
    nid.hIcon = ic ? ic : LoadIconW(nullptr, MAKEINTRESOURCEW(32512));
    wcsncpy(nid.szTip, L"Soriq", 63);
    return nid;
}
static void trayMenu(HWND hw) {
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, ID_OPEN, TRW(L"Ouvrir Soriq", L"Open Soriq"));
    AppendMenuW(m, MF_STRING, ID_AUDIO, TRW(L"Redémarrer l’audio", L"Restart audio"));
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING | (autostartOn() ? MF_CHECKED : 0), ID_AUTOSTART, TRW(L"Lancer avec Windows", L"Start with Windows"));
    AppendMenuW(m, MF_STRING, ID_FOLDER, TRW(L"Ouvrir le dossier de Soriq", L"Open the Soriq folder"));
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, ID_QUIT, TRW(L"Quitter Soriq", L"Quit Soriq"));
    SetMenuDefaultItem(m, ID_OPEN, FALSE);
    POINT p; GetCursorPos(&p);
    SetForegroundWindow(hw);                                  // sans ça, le menu ne se ferme pas quand on clique ailleurs
    TrackPopupMenu(m, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN, p.x, p.y, 0, hw, nullptr);
    PostMessageW(hw, WM_NULL, 0, 0); DestroyMenu(m);
}
static LRESULT CALLBACK trayProc(HWND hw, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_TRAYICON) {
        if (lp == WM_LBUTTONUP) openUi(gUiPort, true);   // le double-clic envoie aussi un « relâché » : une seule ouverture
        else if (lp == WM_RBUTTONUP || lp == WM_CONTEXTMENU) trayMenu(hw);
        return 0;
    }
    if (msg == WM_COMMAND) {
        switch (LOWORD(wp)) {
            case ID_OPEN: openUi(gUiPort, true); break;
            case ID_AUDIO: gSoftRestartRequested = true; break;
            case ID_AUTOSTART: setAutostart(!autostartOn()); break;
            case ID_FOLDER: ShellExecuteW(nullptr, L"open", wide8(exeDir()).c_str(), nullptr, nullptr, SW_SHOWNORMAL); break;
            case ID_QUIT: gQuitRequested = true; break;
        }
        return 0;
    }
    if (gTaskbarCreated && msg == gTaskbarCreated) { NOTIFYICONDATAW nid = trayData(); Shell_NotifyIconW(NIM_ADD, &nid); return 0; }   // l'Explorateur a redémarré : on remet l'icône
    if (msg == WM_CLOSE) { gQuitRequested = true; return 0; }                     // demande venue de l'extérieur (installeur, désinstalleur) : on quitte proprement
    if (msg == WM_TRAYCLEAN) { NOTIFYICONDATAW nid = trayData(); Shell_NotifyIconW(NIM_DELETE, &nid); DestroyWindow(hw); return 0; }   // le moteur est arrêté : on retire l'icône
    if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(hw, msg, wp, lp);
}
static DWORD WINAPI trayThread(LPVOID arg) {
    const bool balloon = arg != nullptr;
    gTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    WNDCLASSW wc{}; wc.lpfnWndProc = trayProc; wc.hInstance = GetModuleHandleW(nullptr); wc.lpszClassName = L"SoriqTray";
    RegisterClassW(&wc);
    gTrayWnd = CreateWindowExW(WS_EX_TOOLWINDOW, wc.lpszClassName, L"Soriq", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
    if (!gTrayWnd) return 1;
    NOTIFYICONDATAW nid = trayData();
    Shell_NotifyIconW(NIM_ADD, &nid);
    if (balloon) {                                            // une seule fois par lancement : Windows 11 range les nouvelles icônes dans le menu « ^ »
        nid.uFlags = NIF_INFO; nid.dwInfoFlags = NIIF_INFO;
        wcsncpy(nid.szInfoTitle, TRW(L"Soriq tourne", L"Soriq is running"), 63);
        wcsncpy(nid.szInfo, TRW(L"Clic droit sur l’icône pour ouvrir ou quitter.", L"Right-click the icon to open or quit."), 255);
        Shell_NotifyIconW(NIM_MODIFY, &nid);
    }
    MSG m; while (GetMessageW(&m, nullptr, 0, 0) > 0) { TranslateMessage(&m); DispatchMessageW(&m); }
    return 0;
}


// ---- réglages modifiables depuis la page (Réglages > Audio, Démarrage) -------------------------------------------
static std::string gIniPath;
static bool listNames(std::vector<std::string>& caps, std::vector<std::string>& rens) {
    const HRESULT ci = CoInitializeEx(nullptr, COINIT_MULTITHREADED);              // appelé depuis un fil de l'API
    IMMDeviceEnumerator* en = nullptr; bool ok = false;
    const bool prev = gHrThrows; gHrThrows = true;
    try {
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(&en))) && en) {
            auto c = listEndpoints(en, eCapture); auto r = listEndpoints(en, eRender);
            for (auto& e : c) { caps.push_back(e.name); safeRelease(e.dev); }
            for (auto& e : r) { rens.push_back(e.name); safeRelease(e.dev); }
            ok = true;
        }
    } catch (const HrFail&) {}
    gHrThrows = prev; safeRelease(en);
    if (SUCCEEDED(ci)) CoUninitialize();
    return ok;
}
static int matchCount(const std::vector<std::string>& names, const std::string& needle) {
    int n = 0; const std::string nd = lowerStr(needle);
    for (const auto& x : names) if (lowerStr(x) == nd) return 1;                // nom complet exact
    for (const auto& x : names) if (lowerStr(x).find(nd) != std::string::npos) ++n;
    return n;
}
static std::string jsonList(const std::vector<std::string>& v) {
    std::string j = "["; for (size_t i = 0; i < v.size(); ++i) j += (i ? ",\"" : "\"") + http::jsonEscape(v[i]) + "\""; return j + "]";
}
static std::string readFileText(const std::string& path) { std::ifstream f(path, std::ios::binary); if (!f) return std::string(); std::stringstream ss; ss << f.rdbuf(); return ss.str(); }
static std::string configJson() {
    const Ini cfg = readIni(gIniPath);
    std::vector<std::string> caps, rens; listNames(caps, rens);
    const std::string of = iniFirst(cfg, "ouvrir_fenetre"); const int port = std::atoi(iniFirst(cfg, "port").c_str());
    return "{\"micro\":\"" + http::jsonEscape(iniFirst(cfg, "micro")) + "\",\"casque\":\"" + http::jsonEscape(iniFirst(cfg, "casque")) + "\",\"stream\":\"" + http::jsonEscape(iniFirst(cfg, "stream")) + "\",\"stream2\":\"" + http::jsonEscape(iniFirst(cfg, "stream2")) + "\",\"stream3\":\"" + http::jsonEscape(iniFirst(cfg, "stream3")) +
           "\",\"port\":" + std::to_string(port > 0 ? port : 17900) + ",\"auto_open\":" + (of == "0" ? "false" : "true") + ",\"autostart\":" + (autostartOn() ? "true" : "false") + ",\"assistant_fait\":" + (iniFirst(cfg, "assistant") == "1" ? "true" : "false") +
           ",\"ini_path\":\"" + http::jsonEscape(gIniPath) + "\",\"capture\":" + jsonList(caps) + ",\"render\":" + jsonList(rens) + ",\"notes_vues\":\"" + http::jsonEscape(iniFirst(cfg, "notes_vues")) + "\",\"maj_vue\":\"" + http::jsonEscape(iniFirst(cfg, "maj_vue")) + "\",\"verif_maj\":" + (iniFirst(cfg, "verif_maj") == "0" ? "false" : "true") +
           ",\"maj_auto\":" + (GetFileAttributesA((exeDir() + "Uninstall.exe").c_str()) != INVALID_FILE_ATTRIBUTES ? "true" : "false") + ",\"version\":\"" + std::string(kSoriqVersion) + "\"}";
}
static std::string configSet(const std::map<std::string, std::string>& q) {
    std::vector<std::string> caps, rens; listNames(caps, rens);
    std::string text = readFileText(gIniPath);
    struct Dev { const char* key; const char* label; const std::vector<std::string>* list; };
    const Dev devs[3] = {{"micro", TR("Micro", "Mic"), &caps}, {"casque", TR("Sortie casque", "Headphone output"), &rens}, {"stream", TR("Sortie stream", "Voice chat output"), &rens}};
    for (const Dev& d : devs) {
        auto it = q.find(d.key); if (it == q.end()) continue;
        const std::string v = trimStr(it->second);
        if (v.empty() || v.size() > 200) return std::string(d.label) + TR(" : nom vide ou trop long.", " : empty or too long name.");
        for (unsigned char c : v) if (c < 0x20) return std::string(d.label) + TR(" : caractères interdits.", " : forbidden characters.");
        if (!caps.empty() || !rens.empty()) {
            const int n = matchCount(*d.list, v);
            if (n != 1 && !(n == 0 && v == iniFirst(readIni(gIniPath), d.key))) return std::string(d.label) + TR(" : « ", " : “ ") + v + TR(" » ", " ” ") + (n == 0 ? TR("n'existe pas.", "does not exist.") : TR("correspond à plusieurs périphériques.", "matches several devices."));
        }
        text = soriq::ini::setKey(text, d.key, v);
    }
    { auto it = q.find("stream2"); if (it != q.end()) {      // 2e sortie stream (OBS) : facultative, vide = désactivée
        const std::string v = trimStr(it->second);
        if (v.size() > 200) return TR("Sortie live : nom trop long.", "Stream output: name too long.");
        for (unsigned char c : v) if (c < 0x20) return TR("Sortie live : caractères interdits.", "Stream output: forbidden characters.");
        if (!v.empty() && (!caps.empty() || !rens.empty())) {
            const int n = matchCount(rens, v);
            if (n != 1 && !(n == 0 && v == iniFirst(readIni(gIniPath), "stream2"))) return TR("Sortie live : « ", "Stream output: “ ") + v + TR(" » ", " ” ") + (n == 0 ? TR("n'existe pas.", "does not exist.") : TR("correspond à plusieurs périphériques.", "matches several devices."));
        }
        auto st = q.find("stream"); const std::string other = trimStr(st != q.end() ? st->second : iniFirst(readIni(gIniPath), "stream"));
        auto hd = q.find("casque"); const std::string head = trimStr(hd != q.end() ? hd->second : iniFirst(readIni(gIniPath), "casque"));
        if (!v.empty() && (lowerStr(v) == lowerStr(other) || lowerStr(v) == lowerStr(head))) return TR("Sortie live : choisis un autre périphérique que le stream et le casque (un 2e câble virtuel).", "Stream output: pick a device other than the voice chat and headphone outputs (a 2nd virtual cable).");
        text = soriq::ini::setKey(text, "stream2", v); } }
    { auto it = q.find("stream3"); if (it != q.end()) {      // sortie VOD : facultative, vide = désactivée
        const std::string v = trimStr(it->second);
        if (v.size() > 200) return TR("Sortie VOD : nom trop long.", "VOD output: name too long.");
        for (unsigned char c : v) if (c < 0x20) return TR("Sortie VOD : caractères interdits.", "VOD output: forbidden characters.");
        if (!v.empty() && (!caps.empty() || !rens.empty())) {
            const int n = matchCount(rens, v);
            if (n != 1 && !(n == 0 && v == iniFirst(readIni(gIniPath), "stream3"))) return TR("Sortie VOD : « ", "VOD output: “ ") + v + TR(" » ", " ” ") + (n == 0 ? TR("n'existe pas.", "does not exist.") : TR("correspond à plusieurs périphériques.", "matches several devices."));
        }
        for (const char* k : {"stream", "casque", "stream2"}) {
            auto o = q.find(k); const std::string other = trimStr(o != q.end() ? o->second : iniFirst(readIni(gIniPath), k));
            if (!v.empty() && lowerStr(v) == lowerStr(other)) return TR("Sortie VOD : choisis un câble virtuel qui ne sert pas déjà au casque, au vocal ou au live.", "VOD output: pick a virtual cable not already used by headphones, voice chat or stream.");
        }
        text = soriq::ini::setKey(text, "stream3", v); } }
    { auto it = q.find("port"); if (it != q.end()) {
        const int p = std::atoi(it->second.c_str());
        if (p < 1024 || p > 65535 || std::to_string(p) != trimStr(it->second)) return TR("Port : un nombre entre 1024 et 65535.", "Port: a number between 1024 and 65535.");
        text = soriq::ini::setKey(text, "port", std::to_string(p)); } }
    { auto it = q.find("auto_open"); if (it != q.end()) {
        if (it->second != "0" && it->second != "1") return TR("Ouverture de la fenêtre : 0 ou 1.", "Open window: 0 or 1.");
        text = soriq::ini::setKey(text, "ouvrir_fenetre", it->second); } }
    { auto it = q.find("assistant_fait"); if (it != q.end()) {
        if (it->second != "0" && it->second != "1") return TR("Assistant : 0 ou 1.", "Wizard: 0 or 1.");
        text = soriq::ini::setKey(text, "assistant", it->second); } }
    for (const char* k : {"notes_vues", "maj_vue"}) { auto it = q.find(k); if (it != q.end()) {   // dernière version dont les notes ont été montrées
        if (it->second.empty() || it->second.size() > 12 || it->second.find_first_not_of("0123456789.") != std::string::npos) return TR("Version : chiffres et points.", "Version: digits and dots.");
        text = soriq::ini::setKey(text, k, it->second); } }
    { auto it = q.find("verif_maj"); if (it != q.end()) {
        if (it->second != "0" && it->second != "1") return TR("Vérification des mises à jour : 0 ou 1.", "Update check: 0 or 1.");
        text = soriq::ini::setKey(text, "verif_maj", it->second); } }
    bool setAuto = false, autoVal = false;
    { auto it = q.find("autostart"); if (it != q.end()) {
        if (it->second != "0" && it->second != "1") return TR("Démarrage avec Windows : 0 ou 1.", "Start with Windows: 0 or 1.");
        setAuto = true; autoVal = it->second == "1"; } }
    if (text != readFileText(gIniPath)) {
        std::ofstream f(gIniPath, std::ios::binary | std::ios::trunc);
        if (!f) return TR("Impossible d'écrire soriq.ini (dossier en lecture seule ?).", "Cannot write soriq.ini (read-only folder?).");
        f << text; f.close();
        if (!f) return TR("Écriture de soriq.ini incomplète.", "soriq.ini was not fully written.");
    }
    if (setAuto) setAutostart(autoVal);
    return std::string();
}

static std::string logTail(const std::string& path, size_t maxChars) {
    std::ifstream f(path, std::ios::binary); if (!f) return std::string();
    std::stringstream ss; ss << f.rdbuf(); std::string t = ss.str();
    if (t.size() > maxChars) t = "…" + t.substr(t.size() - maxChars);
    return trimStr(t);
}

}  // namespace appmode

static int appMainInner() {
    using namespace appmode;
    makeDpiAware();
    gWindowMaximize = maximizeUiWindow;
    const std::string dir = exeDir(), iniPath = dir + "soriq.ini", logPath = dir + "soriq.log";
    const bool restarted = std::getenv("SORIQ_RESTARTED") != nullptr;
#ifdef SORIQ_GUI
    if (!std::freopen(logPath.c_str(), restarted ? "a" : "w", stdout)) return 1;   // pas de console : stdout devient le journal
    std::setvbuf(stdout, nullptr, _IOLBF, 4096);
#endif
    // une seule instance (au redémarrage demandé par la page, l'ancienne se termine : on patiente un peu)
    HANDLE mtx = CreateMutexW(nullptr, FALSE, L"Local\\Soriq.Engine.Singleton");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        if (!restarted) {
            if (silentLaunch()) return 0;                                     // Windows relance Soriq alors qu'il tourne déjà : rien à faire
            const Ini cfg = readIni(iniPath); const int p = std::atoi(iniFirst(cfg, "port").c_str());
            openUi(p > 0 ? p : 17900);
            return 0;
        }
        for (int i = 0; i < 60; ++i) {
            if (mtx) CloseHandle(mtx);
            Sleep(200);
            mtx = CreateMutexW(nullptr, FALSE, L"Local\\Soriq.Engine.Singleton");
            if (GetLastError() != ERROR_ALREADY_EXISTS) break;
        }
    }
    HR(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
    IMMDeviceEnumerator* en = nullptr;
    HR(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(&en)));

    // langue : « langue=fr|en » dans soriq.ini si l’utilisateur a choisi, sinon celle de Windows (français, ou anglais pour toutes les autres)
    Ini cfg = readIni(iniPath);
    { const std::string l = lower(iniFirst(cfg, "langue"));
      soriq::lang::gEnglish = l == "en" || (l != "fr" && PRIMARYLANGID(GetUserDefaultUILanguage()) != LANG_FRENCH); }
    if (!cfg.exists) {
        if (!writeDefaultIni(iniPath, en)) std::printf("Impossible d'écrire %s (dossier en lecture seule ?).\n", iniPath.c_str());
        cfg = readIni(iniPath);
    }
    EngineArgs ea;
    ea.mic = iniFirst(cfg, "micro"); ea.head = iniFirst(cfg, "casque"); ea.stream = iniFirst(cfg, "stream"); ea.obs = iniFirst(cfg, "stream2"); ea.vod = iniFirst(cfg, "stream3");
    { auto it = cfg.kv.find("source"); if (it != cfg.kv.end()) ea.srcs = it->second; }
    ea.pads = iniFirst(cfg, "sons");
    if (ea.pads.empty()) ea.pads = exeDir() + "sons";            // par défaut : le dossier « sons » à côté de Soriq.exe (on y ajoute des sons depuis la page Soundboard)
    { const int p = std::atoi(iniFirst(cfg, "port").c_str()); if (p > 0 && p < 65536) ea.apiPort = p; }
    gUiPort = ea.apiPort; gIniPath = iniPath; gHotkeyPath = dir + "soriq-raccourcis.txt";
    gSaveLanguage = [](bool english) {
        const std::string text = soriq::ini::setKey(readFileText(gIniPath), "langue", english ? "en" : "fr");
        std::ofstream f(gIniPath, std::ios::binary | std::ios::trunc); if (f) f << text; };
    gShowWindow = [] { openUi(gUiPort, true); };
    gAppConfigGet = [] { return configJson(); }; gAppConfigSet = [](const std::map<std::string, std::string>& q) { return configSet(q); };
    popupwin::gOpen = [](bool settings) { if (settings) { gNavTick = GetTickCount(); ++gNavId; } openUi(gUiPort, true); };
    const bool silent = silentLaunch();
    const bool openWindow = iniFirst(cfg, "ouvrir_fenetre") != "0" && !silent;
    std::printf("Soriq démarre.\n  micro  : %s\n  casque : %s\n  stream : %s\n  port   : %d\n", ea.mic.c_str(), ea.head.c_str(), ea.stream.c_str(), ea.apiPort); std::fflush(stdout);

    int rc = 1;
    if (ea.mic.empty() || ea.head.empty() || ea.stream.empty()) {
        std::printf("soriq.ini : micro, casque ou stream manquant (aucun périphérique audio détecté ?).\n");
    } else {
        HANDLE tray = CreateThread(nullptr, 0, trayThread, (restarted || silent) ? nullptr : reinterpret_cast<LPVOID>(1), 0, nullptr);
        std::thread opener([&] { if (!restarted && openWindow && waitPort(ea.apiPort, 20000)) openUi(ea.apiPort); });
        popupwin::start();
        rc = engineMain(en, ea);
        gStop = true;
        popupwin::stop();
        opener.join();
        if (gTrayWnd) PostMessageW(gTrayWnd, WM_TRAYCLEAN, 0, 0);
        if (tray) { WaitForSingleObject(tray, 2000); CloseHandle(tray); }
    }
    safeRelease(en); CoUninitialize();
    std::fflush(stdout);
    if (rc != 0 && !gQuitRequested.load() && !gRestartRequested.load()) {
        std::string msg = TR("Soriq n’a pas pu démarrer.\n\n", "Soriq could not start.\n\n");
        const std::string tail = logTail(logPath, 700);
        if (!tail.empty()) msg += tail + "\n\n";
        msg += TR("Vérifie les noms de périphériques dans :\n", "Check the device names in:\n") + iniPath;
        MessageBoxW(nullptr, wide8(msg).c_str(), L"Soriq", MB_OK | MB_ICONERROR);
    }
    if (mtx) CloseHandle(mtx);
    return rc;
}

// Filet de sécurité : un échec Windows à l'ouverture d'un périphérique (macro HR) écrit dans le journal puis quitte le programme
// (std::exit). Sans console, personne ne le verrait : on affiche donc le journal dans une boîte de dialogue.
static bool gAppClean = false;
static void appFatalNotice() {
    if (gAppClean) return;
    using namespace appmode;
    std::fflush(stdout);
    const std::string logPath = exeDir() + "soriq.log";
    std::string msg = TR("Soriq s’est arrêté de façon inattendue.\n\n", "Soriq stopped unexpectedly.\n\n");
    const std::string tail = logTail(logPath, 800);
    if (!tail.empty()) msg += tail + "\n\n";
    msg += TR("Journal complet :\n", "Full log:\n") + logPath;
    MessageBoxW(nullptr, wide8(msg).c_str(), L"Soriq", MB_OK | MB_ICONERROR);
}
static int appMain() {
    std::atexit(appFatalNotice);
    int rc = 1;
    try { rc = appMainInner(); }
    catch (const HrFail& f) { std::printf("Erreur Windows 0x%08lX.\n", f.hr); explainHr(f.hr); rc = 2; gAppClean = false; return rc; }
    catch (const std::exception& e) { std::printf("Erreur : %s\n", e.what()); rc = 2; gAppClean = false; return rc; }
    gAppClean = true;
    return rc;
}
