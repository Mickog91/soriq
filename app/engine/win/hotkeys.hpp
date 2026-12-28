// Raccourcis clavier globaux : ils marchent aussi quand un jeu est au premier plan (RegisterHotKey).
// Deux fils : la fenêtre (cachée) enregistre les touches et les reçoit, sans jamais rien attendre ; un fil d'exécution
// fait l'action (il peut attendre le verrou des sources sans bloquer l'enregistrement).
#pragma once
#include <windows.h>
#include <atomic>
#include <condition_variable>
#include <deque>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#include "../core/hotkeys.hpp"

namespace soriq::hotkeywin {

static const UINT WM_HK_APPLY = WM_APP + 30, WM_HK_CAPTURE = WM_APP + 31, WM_HK_QUIT = WM_APP + 32;

struct State {
    std::thread window, worker;
    std::atomic<HWND> hwnd{nullptr};
    std::function<void(const std::string&, bool)> act;                   // (action, relâchée)
    std::mutex mx; std::condition_variable cv; std::deque<std::pair<std::string, bool>> todo; bool quit = false;
    std::vector<hotkeys::Binding> bindings; int registered = 0;          // fil fenêtre seulement
    std::vector<std::pair<std::string, unsigned>> held;                  // fil fenêtre seulement : « tant que la touche est enfoncée »
};
inline State& state() { static State s; return s; }

inline void push(const std::string& action, bool released) {
    State& s = state(); std::lock_guard<std::mutex> g(s.mx);
    if (released || s.todo.size() < 32) s.todo.push_back({action, released});        // un relâchement n'est jamais jeté : le micro ne reste pas bloqué
    s.cv.notify_one();
}
// Windows ne prévient pas quand la touche remonte : on la surveille tant qu'elle est tenue. all : on relâche tout de suite.
inline void watchHeld(HWND h, bool all) {
    State& s = state();
    for (size_t i = 0; i < s.held.size();) {
        if (all || !(GetAsyncKeyState(static_cast<int>(s.held[i].second)) & 0x8000)) { push(s.held[i].first, true); s.held.erase(s.held.begin() + static_cast<long long>(i)); }
        else ++i;
    }
    if (s.held.empty()) KillTimer(h, 2);
}
inline void release(HWND h) { State& s = state(); watchHeld(h, true); for (int i = 0; i < s.registered; ++i) UnregisterHotKey(h, i + 1); s.registered = 0; }
inline void grab(HWND h) {
    State& s = state(); release(h);
    for (size_t i = 0; i < s.bindings.size(); ++i) {
        auto& b = s.bindings[i];
        b.ok = RegisterHotKey(h, static_cast<int>(i) + 1, b.mods | (hotkeys::repeats(b.action) ? 0u : 0x4000u /* MOD_NOREPEAT */), b.vk) != 0;
    }
    s.registered = static_cast<int>(s.bindings.size());
}

inline LRESULT CALLBACK proc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    State& s = state();
    switch (msg) {
    case WM_HOTKEY: {
        const size_t i = static_cast<size_t>(wp) - 1;
        if (i >= s.bindings.size()) return 0;
        const auto& b = s.bindings[i];
        if (hotkeys::isHold(b.action)) {
            for (const auto& k : s.held) if (k.first == b.action) return 0;
            s.held.push_back({b.action, b.vk}); SetTimer(h, 2, 20, nullptr);
        }
        push(b.action, false);
        return 0; }
    case WM_HK_APPLY: {
        auto* list = reinterpret_cast<std::vector<hotkeys::Binding>*>(lp);
        KillTimer(h, 1); s.bindings = *list; grab(h); *list = s.bindings;
        return 0; }
    case WM_HK_CAPTURE:
        KillTimer(h, 1);
        if (wp) { release(h); SetTimer(h, 1, 15000, nullptr); }       // si la page est fermée en cours de saisie, on reprend seul
        else grab(h);
        return 0;
    case WM_TIMER:
        if (wp == 2) { watchHeld(h, false); return 0; }
        KillTimer(h, 1); grab(h); return 0;
    case WM_HK_QUIT: release(h); DestroyWindow(h); return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

inline void start(std::function<void(const std::string&, bool)> act) {
    State& s = state(); if (s.hwnd.load()) return;
    s.act = std::move(act); s.quit = false;
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    s.window = std::thread([ready] {
        WNDCLASSW wc{}; wc.lpfnWndProc = proc; wc.hInstance = GetModuleHandleW(nullptr); wc.lpszClassName = L"SoriqHotkeys";
        RegisterClassW(&wc);
        state().hwnd = CreateWindowExW(0, wc.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
        SetEvent(ready);
        MSG m; while (state().hwnd.load() && GetMessageW(&m, nullptr, 0, 0) > 0) DispatchMessageW(&m);
    });
    WaitForSingleObject(ready, 3000); CloseHandle(ready);
    s.worker = std::thread([] {
        State& st = state();
        for (;;) {
            std::pair<std::string, bool> a;
            { std::unique_lock<std::mutex> g(st.mx); st.cv.wait(g, [&] { return st.quit || !st.todo.empty(); }); if (st.quit && (st.todo.empty() || !st.todo.front().second)) return; a = st.todo.front(); st.todo.pop_front(); }
            st.act(a.first, a.second);
        }
    });
}

inline void apply(std::vector<hotkeys::Binding>& list) {
    const HWND h = state().hwnd.load();
    if (!h) { for (auto& b : list) b.ok = false; return; }
    SendMessageW(h, WM_HK_APPLY, 0, reinterpret_cast<LPARAM>(&list));
}
inline void capture(bool on) { if (const HWND h = state().hwnd.load()) SendMessageW(h, WM_HK_CAPTURE, on ? 1 : 0, 0); }

inline void stop() {
    State& s = state();
    if (const HWND h = s.hwnd.load()) PostMessageW(h, WM_HK_QUIT, 0, 0);
    if (s.window.joinable()) s.window.join();
    s.hwnd = nullptr;
    { std::lock_guard<std::mutex> g(s.mx); std::deque<std::pair<std::string, bool>> keep; for (auto& t : s.todo) if (t.second) keep.push_back(t); s.todo.swap(keep); s.quit = true; }
    s.cv.notify_one();
    if (s.worker.joinable()) s.worker.join();
}

}  // namespace soriq::hotkeywin
