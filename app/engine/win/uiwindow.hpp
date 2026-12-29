// Fenêtre de l'interface : une fenêtre « application » d'Edge (classe Chrome_WidgetWin_1) dont le titre est celui de la
// page (« Soriq · … »). Une fenêtre de navigateur ordinaire porte le nom du navigateur dans son titre : on n'y touche
// jamais, même si elle affiche une page qui parle de Soriq (la fermer fermerait tous les onglets de la personne).
#pragma once
#include <windows.h>
#include <string>

struct UiFind { int port; HWND found; };
static bool isUiTitle(const std::wstring& t, int port) {
    for (const wchar_t* browser : {L"Microsoft", L"Google Chrome", L"Brave", L"Opera", L"Vivaldi", L"Chromium"})
        if (t.find(browser) != std::wstring::npos) return false;
    return t.rfind(L"Soriq \u00B7 ", 0) == 0 || t.rfind(L"127.0.0.1:" + std::to_wstring(port), 0) == 0;   // le second : page pas encore chargée
}
static BOOL CALLBACK findUiProc(HWND h, LPARAM lp) {
    UiFind* c = reinterpret_cast<UiFind*>(lp);
    if (!IsWindowVisible(h)) return TRUE;
    wchar_t cls[64] = {0}; GetClassNameW(h, cls, 63);
    if (wcscmp(cls, L"Chrome_WidgetWin_1") != 0) return TRUE;
    wchar_t t[256] = {0}; GetWindowTextW(h, t, 255);
    if (isUiTitle(t, c->port)) { c->found = h; return FALSE; }
    return TRUE;
}
static HWND findUiWindow(int port) { UiFind c{port, nullptr}; EnumWindows(findUiProc, reinterpret_cast<LPARAM>(&c)); return c.found; }
// Ferme la ou les fenêtres Soriq et attend qu'elles aient disparu (au plus `ms`).
static void closeUiWindows(int port, int ms) {
    for (int waited = 0; waited < ms; waited += 250) {
        const HWND h = findUiWindow(port);
        if (!h) return;
        PostMessageW(h, WM_CLOSE, 0, 0);
        Sleep(250);
    }
}
