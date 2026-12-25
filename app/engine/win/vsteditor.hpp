// Partie Windows de l'hébergement VST3 (v0.18) : fenêtre du plugin, examen dans un processus à part, dossiers habituels, fil « principal VST3 ».
// NON TESTÉ sur Windows (écrit sans PC Windows sous la main : compile avec mingw, à essayer chez Mike). Tout le reste (hôte, rack, API) est testé sous Linux avec de vrais plugins.
#pragma once
#include "../core/lang.hpp"
#include <windows.h>
#include <shlobj.h>
#include <cstdio>
#include <map>
#include <string>
#include <vector>
#include "../core/vstrack.hpp"

namespace soriq::vstwin {

namespace S = Steinberg;

inline std::wstring widen(const std::string& u) {
    if (u.empty()) return L"";
    const int n = MultiByteToWideChar(CP_UTF8, 0, u.data(), (int)u.size(), nullptr, 0);
    std::wstring w((size_t)n, L'\0'); MultiByteToWideChar(CP_UTF8, 0, u.data(), (int)u.size(), &w[0], n); return w;
}
inline std::string narrow(const std::wstring& w) {
    if (w.empty()) return "";
    const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s((size_t)n, '\0'); WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), &s[0], n, nullptr, nullptr); return s;
}

// Dossiers où Windows range les plugins VST3 (norme Steinberg).
inline std::vector<std::string> defaultDirs() {
    std::vector<std::string> d;
    auto add = [&](const std::wstring& base, const wchar_t* sub) { if (base.empty()) return; const std::string p = narrow(base + sub); for (const auto& x : d) if (x == p) return; d.push_back(p); };
    wchar_t buf[MAX_PATH];
    if (GetEnvironmentVariableW(L"CommonProgramW6432", buf, MAX_PATH) > 0) add(buf, L"\\VST3");
    if (GetEnvironmentVariableW(L"CommonProgramFiles", buf, MAX_PATH) > 0) add(buf, L"\\VST3");
    if (GetEnvironmentVariableW(L"LOCALAPPDATA", buf, MAX_PATH) > 0) add(buf, L"\\Programs\\Common\\VST3");
    return d;
}

// Examen d'un plugin dans un processus à part : « soriq_engine.exe --vst-probe CHEMIN MODE INDEX NOM FICHIER_RÉSULTAT x ».
// Un plugin qui plante, se fige ou ouvre une fenêtre d'erreur ne touche ni le moteur ni le stream : on arrête le processus d'examen au bout de 20 s.
inline std::string probe(const std::string& path, int mode, int effect, const std::string& effName, std::string& out, int timeoutMs = 20000) {
    wchar_t exe[MAX_PATH * 2]; if (!GetModuleFileNameW(nullptr, exe, (DWORD)(MAX_PATH * 2))) return TR("examen impossible", "cannot check the plugin");
    wchar_t tmpDir[MAX_PATH]; if (!GetTempPathW(MAX_PATH, tmpDir)) return TR("examen impossible", "cannot check the plugin");
    static std::atomic<int> counter{0};
    const std::wstring outFile = std::wstring(tmpDir) + L"soriq-probe-" + std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(counter++) + L".txt";
    DeleteFileW(outFile.c_str());
    const std::string nm = effName.empty() ? "-" : settings::enc(effName);
    std::wstring cmd = L"\"" + std::wstring(exe) + L"\" --vst-probe \"" + widen(path) + L"\" " + std::to_wstring(mode) + L" " + std::to_wstring(effect) + L" " + widen(nm) + L" \"" + outFile + L"\" x";
    STARTUPINFOW si{}; si.cb = sizeof si; PROCESS_INFORMATION pi{};
    if (!CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) return TR("impossible de lancer l'examen du plugin", "cannot start checking the plugin");
    std::string res;
    if (WaitForSingleObject(pi.hProcess, (DWORD)timeoutMs) != WAIT_OBJECT_0) {
        TerminateProcess(pi.hProcess, 1); WaitForSingleObject(pi.hProcess, 2000);
        res = TR("le plugin ne répond pas (plus de ", "the plugin is not responding (over ") + std::to_string(timeoutMs / 1000) + TR(" s) : abandonné, le moteur n'a pas été touché", " s): abandoned, the engine was not affected");
    } else {
        DWORD code = 1; GetExitCodeProcess(pi.hProcess, &code);
        if (code != 0) res = TR("ce plugin plante dès son chargement : refusé (examiné à part, le moteur n'a pas été touché)", "this plugin crashes as soon as it loads: refused (checked separately, the engine was not affected)");
    }
    CloseHandle(pi.hProcess); CloseHandle(pi.hThread);
    if (!res.empty()) { DeleteFileW(outFile.c_str()); return res; }
    std::string txt; if (!vst::readFile(narrow(outFile), txt, 1 << 20)) return TR("résultat d'examen illisible", "unreadable check result");
    DeleteFileW(outFile.c_str());
    if (txt.compare(0, 4, "ERR\t") == 0) { std::string msg = txt.substr(4); while (!msg.empty() && (msg.back() == '\n' || msg.back() == '\r')) msg.pop_back(); return msg; }
    out = txt; return "";
}

// Dans le processus d'examen : si la ligne de commande demande un examen, le fait. Renvoie vrai (le programme doit quitter avec *code).
inline bool probeMainIfRequested(int* code) {
    int argc = 0; LPWSTR* a = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!a) return false;
    bool done = false;
    if (argc >= 8 && std::wstring(a[1]) == L"--vst-probe") {
        SetErrorMode(SEM_NOGPFAULTERRORBOX | SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX);   // pas de fenêtre « ... a cessé de fonctionner » : le plugin meurt, point
        CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        const std::string nm = narrow(a[5]);
        *code = vst::probeMain(narrow(a[2]), std::atoi(narrow(a[3]).c_str()), std::atoi(narrow(a[4]).c_str()), nm == "-" ? "" : settings::dec(nm), 48000.0, narrow(a[6]));
        done = true;
    }
    LocalFree(a);
    return done;
}

// ───────────── fenêtre du plugin (sur le fil principal VST3, qui pompe les messages) ─────────────
class EditorFrame : public S::IPlugFrame {
public:
    HWND hwnd = nullptr; S::IPlugView* view = nullptr;
    S::tresult PLUGIN_API resizeView(S::IPlugView* v, S::ViewRect* r) override {
        if (!hwnd || !r) return S::kResultFalse;
        RECT rc{0, 0, r->getWidth(), r->getHeight()}; AdjustWindowRect(&rc, (DWORD)GetWindowLongPtrW(hwnd, GWL_STYLE), FALSE);
        SetWindowPos(hwnd, nullptr, 0, 0, rc.right - rc.left, rc.bottom - rc.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        if (v) { S::ViewRect now{0, 0, r->getWidth(), r->getHeight()}; v->onSize(&now); }
        return S::kResultTrue;
    }
    S::tresult PLUGIN_API queryInterface(const S::TUID iid, void** obj) override {
        if (S::FUnknownPrivate::iidEqual(iid, S::IPlugFrame::iid) || S::FUnknownPrivate::iidEqual(iid, S::FUnknown::iid)) { *obj = static_cast<S::IPlugFrame*>(this); return S::kResultOk; }
        *obj = nullptr; return S::kNoInterface;
    }
    S::uint32 PLUGIN_API addRef() override { return 2; }
    S::uint32 PLUGIN_API release() override { return 1; }
};

class Editors {
public:
    explicit Editors(vst::Rack* r) : rack_(r) {}
    // appelé par le rack, sur le fil principal VST3. open=vrai : ouvre (ou ramène devant) ; faux : ferme. Renvoie « » si fait, sinon le message.
    std::string toggle(int slot, vst::Instance* inst, bool open) {
        if (!open) { close(slot); return ""; }
        auto it = wins_.find(slot);
        if (it != wins_.end()) { ShowWindow(it->second.hwnd, SW_SHOW); SetForegroundWindow(it->second.hwnd); return ""; }
        S::IPtr<S::IPlugView> view = inst->createView();
        if (!view) return TR("ce plugin n'a pas de fenêtre de réglages : utilise les réglages de la page", "this plugin has no settings window: use the settings on the page");
        if (view->isPlatformTypeSupported(S::kPlatformTypeHWND) != S::kResultTrue) return TR("la fenêtre de ce plugin n'est pas compatible Windows : utilise les réglages de la page", "this plugin’s window is not compatible with Windows: use the settings on the page");
        S::ViewRect vr{}; if (view->getSize(&vr) != S::kResultOk || vr.getWidth() < 16 || vr.getHeight() < 16) { vr = S::ViewRect{0, 0, 600, 400}; }
        registerClass();
        const bool resizable = view->canResize() == S::kResultTrue;
        const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | (resizable ? (WS_THICKFRAME | WS_MAXIMIZEBOX) : 0);
        RECT rc{0, 0, vr.getWidth(), vr.getHeight()}; AdjustWindowRect(&rc, style, FALSE);
        const std::wstring title = widen(inst->info().name + " — Soriq");
        HWND h = CreateWindowExW(0, L"SoriqVstEditor", title.c_str(), style, CW_USEDEFAULT, CW_USEDEFAULT, rc.right - rc.left, rc.bottom - rc.top, nullptr, nullptr, GetModuleHandleW(nullptr), this);
        if (!h) return TR("impossible d'ouvrir la fenêtre du plugin", "cannot open the plugin window");
        Win w; w.hwnd = h; w.view = view; w.slot = slot; wins_.emplace(slot, w);
        Win& ref = wins_[slot]; ref.frame.hwnd = h; ref.frame.view = view.get();
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)(intptr_t)(slot + 1));
        view->setFrame(&ref.frame);
        if (view->attached((void*)h, S::kPlatformTypeHWND) != S::kResultOk) { close(slot); return TR("le plugin a refusé d'ouvrir sa fenêtre : utilise les réglages de la page", "the plugin refused to open its window: use the settings on the page"); }
        ShowWindow(h, SW_SHOW); SetForegroundWindow(h);
        return "";
    }
    void close(int slot) {
        auto it = wins_.find(slot); if (it == wins_.end()) return;
        Win w = std::move(it->second); wins_.erase(it);
        if (w.view) { w.view->removed(); w.view->setFrame(nullptr); }
        if (w.hwnd) { SetWindowLongPtrW(w.hwnd, GWLP_USERDATA, 0); DestroyWindow(w.hwnd); }
        w.view = nullptr;
        if (rack_) rack_->editorClosed(slot);
    }
    void closeAll() { std::vector<int> ks; for (auto& kv : wins_) ks.push_back(kv.first); for (int k : ks) close(k); }
    // le fil principal pompe les messages ; WM_CLOSE de la croix arrive ici
    void onCloseRequest(int slot) { close(slot); }
    void onSize(int slot, int w, int h) { auto it = wins_.find(slot); if (it == wins_.end() || !it->second.view) return; S::ViewRect r{0, 0, w, h}; it->second.view->onSize(&r); }

private:
    struct Win { HWND hwnd = nullptr; S::IPtr<S::IPlugView> view; int slot = 0; EditorFrame frame; };
    static LRESULT CALLBACK proc(HWND h, UINT m, WPARAM wp, LPARAM lp) {
        if (m == WM_NCCREATE) { auto* cs = (CREATESTRUCTW*)lp; SetWindowLongPtrW(h, GWLP_USERDATA, 0); g_self = (Editors*)cs->lpCreateParams; }
        const int slot = (int)(intptr_t)GetWindowLongPtrW(h, GWLP_USERDATA) - 1;
        if (m == WM_CLOSE && slot >= 0 && g_self) { g_self->onCloseRequest(slot); return 0; }
        if (m == WM_SIZE && slot >= 0 && g_self && wp != SIZE_MINIMIZED) { g_self->onSize(slot, LOWORD(lp), HIWORD(lp)); return 0; }
        return DefWindowProcW(h, m, wp, lp);
    }
    static void registerClass() {
        static bool done = false; if (done) return; done = true;
        WNDCLASSW wc{}; wc.lpfnWndProc = proc; wc.hInstance = GetModuleHandleW(nullptr); wc.lpszClassName = L"SoriqVstEditor"; wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512)); wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        RegisterClassW(&wc);
    }
    static inline Editors* g_self = nullptr;
    vst::Rack* rack_; std::map<int, Win> wins_;
};

// Le fil « principal VST3 » : COM (appartement), boucle de messages, rack.drain() / rack.tick(). Il fait aussi l'arrêt propre du rack. Lance-le avant de charger quoi que ce soit.
class MainThread {
public:
    MainThread(vst::Rack& rack, std::atomic<bool>& stop) : rack_(rack), stop_(stop), editors_(&rack) {
        wake_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        rack_.wake = [this] { SetEvent(wake_); };
        rack_.editorHook = [this](int slot, vst::Instance* in, bool open) { return editors_.toggle(slot, in, open); };
        rack_.closeEditorHook = [this](int slot) { editors_.close(slot); };
        th_ = std::thread([this] { run(); });
    }
    ~MainThread() { join(); if (wake_) CloseHandle(wake_); }
    void join() { if (th_.joinable()) { SetEvent(wake_); th_.join(); } }
private:
    void run() {
        CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        rack_.loadConfig();
        while (!stop_.load()) {
            MsgWaitForMultipleObjects(1, &wake_, FALSE, 120, QS_ALLINPUT);
            MSG m; while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) { TranslateMessage(&m); DispatchMessageW(&m); }
            rack_.drain(); rack_.tick();
        }
        editors_.closeAll();
        rack_.shutdown();          // enregistre les états, décharge les plugins : sur CE fil, comme pour le chargement
        CoUninitialize();
    }
    vst::Rack& rack_; std::atomic<bool>& stop_; Editors editors_; HANDLE wake_ = nullptr; std::thread th_;
};

}  // namespace soriq::vstwin
