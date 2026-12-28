// Popups de périphériques : de petites cartes en bas à droite de l'écran, visibles même quand Soriq est caché.
// Elles ne prennent jamais le clavier (le jeu garde la main), sont retirées de la capture d'écran (le public ne les voit pas)
// et ne s'affichent pas par-dessus un jeu en plein écran exclusif. Ce qu'elles disent est décidé par core/popup_model.hpp.
#pragma once
#include <winsock2.h>
#include <windows.h>
#include <objidl.h>
#include <shellapi.h>
#include <algorithm>
namespace Gdiplus { using std::min; using std::max; }
#include <gdiplus.h>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include "../core/popup_model.hpp"

namespace soriq { namespace popupwin {

inline std::atomic<bool> gEnabled{true};                      // Réglages > Popups de périphériques
inline void (*gOpen)(bool settings) = nullptr;                // clic sur une carte : ouvrir Soriq (sur les Réglages pour un nouveau périphérique)

// Cotes en « unités de dessin » : la carte fait 440 × 108, la fenêtre ajoute la place du halo.
constexpr float kCardW = 440.f, kCardH = 108.f, kPadL = 36.f, kPadR = 24.f, kPadY = 26.f;
constexpr float kWinW = kPadL + kCardW + kPadR, kWinH = kPadY * 2 + kCardH, kStep = kCardH + 12.f;
constexpr double kIn = 0.5, kOut = 0.35;
constexpr size_t kMaxCards = 3;

inline double lifeOf(popup::Tone t) { return t == popup::Tone::Back ? 4.0 : t == popup::Tone::New ? 7.0 : 6.0; }

inline std::wstring wide(const std::string& s) {
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring w((size_t)(n > 0 ? n : 0), L'\0');
    if (n > 0) MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], n);
    return w;
}

// ---- dessin -------------------------------------------------------------------------------------------------------
namespace gp = Gdiplus;

inline void roundRect(gp::GraphicsPath& p, float x, float y, float w, float h, float r) {
    const float d = r * 2;
    p.AddArc(x, y, d, d, 180, 90); p.AddArc(x + w - d, y, d, d, 270, 90);
    p.AddArc(x + w - d, y + h - d, d, d, 0, 90); p.AddArc(x, y + h - d, d, d, 90, 90);
    p.CloseFigure();
}
inline gp::Color toneColor(popup::Tone t, int a = 255) {
    if (t == popup::Tone::Back) return gp::Color((BYTE)a, 0x21, 0xE6, 0xD1);
    if (t == popup::Tone::New) return gp::Color((BYTE)a, 0xB5, 0x8C, 0xFF);
    return gp::Color((BYTE)a, 0xFF, 0x2E, 0x9A);
}
inline void roundPen(gp::Pen& p) { p.SetStartCap(gp::LineCapRound); p.SetEndCap(gp::LineCapRound); p.SetLineJoin(gp::LineJoinRound); }

inline void drawGlyph(gp::Graphics& g, popup::Glyph glyph, const gp::Color& c) {      // repère 24 × 24
    gp::Pen p(c, 2.f); roundPen(p);
    gp::GraphicsPath path;
    switch (glyph) {
        case popup::Glyph::Mic:
            roundRect(path, 9, 3, 6, 11, 3); g.DrawPath(&p, &path);
            g.DrawArc(&p, 5.5f, 5.f, 13.f, 13.f, 0, 180); g.DrawLine(&p, 12.f, 18.f, 12.f, 21.f); g.DrawLine(&p, 8.5f, 21.f, 15.5f, 21.f);
            break;
        case popup::Glyph::Head: {
            g.DrawLine(&p, 4.f, 14.f, 4.f, 12.f); g.DrawArc(&p, 4.f, 4.f, 16.f, 16.f, 180, 180); g.DrawLine(&p, 20.f, 12.f, 20.f, 14.f);
            roundRect(path, 3, 13.5f, 4.5f, 7, 1.8f); g.DrawPath(&p, &path);
            gp::GraphicsPath r; roundRect(r, 16.5f, 13.5f, 4.5f, 7, 1.8f); g.DrawPath(&p, &r);
            break;
        }
        case popup::Glyph::Output: {
            const gp::PointF pts[] = {{4, 9}, {8, 9}, {13, 5}, {13, 19}, {8, 15}, {4, 15}};
            g.DrawPolygon(&p, pts, 6); g.DrawArc(&p, 11.f, 8.f, 8.f, 8.f, -55, 110); g.DrawArc(&p, 9.5f, 4.5f, 15.f, 15.f, -55, 110);
            break;
        }
        case popup::Glyph::Plug:
            roundRect(path, 6.5f, 7, 11, 7.5f, 2.5f); g.DrawPath(&p, &path);
            g.DrawLine(&p, 9.f, 3.f, 9.f, 7.f); g.DrawLine(&p, 15.f, 3.f, 15.f, 7.f); g.DrawLine(&p, 12.f, 14.5f, 12.f, 21.f);
            break;
    }
}

inline void drawLogo(gp::Graphics& g, float x, float y, float size) {     // le logo Soriq (repère 28 20 188 188 du SVG)
    const gp::GraphicsState st = g.Save();
    g.TranslateTransform(x, y); g.ScaleTransform(size / 188.f, size / 188.f); g.TranslateTransform(-28.f, -20.f);
    gp::Pen ring(gp::Color(255, 0xF3, 0xF0, 0xFA), 24.f), cyan(gp::Color(255, 0x21, 0xE6, 0xD1), 20.f), pink(gp::Color(255, 0xFF, 0x2E, 0x9A), 24.f);
    roundPen(cyan); roundPen(pink);
    g.DrawEllipse(&ring, 54.f, 56.f, 124.f, 124.f); g.DrawLine(&cyan, 116.f, 118.f, 146.f, 80.f); g.DrawLine(&pink, 140.f, 138.f, 190.f, 172.f);
    gp::SolidBrush dot(gp::Color(255, 0x21, 0xE6, 0xD1)); g.FillEllipse(&dot, 136.f, 62.f, 28.f, 28.f);
    g.Restore(st);
}

struct Fonts {
    std::unique_ptr<gp::Font> brand, title, sub;
    Fonts() {
        gp::FontFamily segoe(L"Segoe UI"), semi(L"Segoe UI Semibold");
        const gp::FontFamily* base = segoe.IsAvailable() ? &segoe : gp::FontFamily::GenericSansSerif();
        const bool hasSemi = semi.IsAvailable() != FALSE;
        brand.reset(new gp::Font(hasSemi ? &semi : base, 12.f, hasSemi ? gp::FontStyleRegular : gp::FontStyleBold, gp::UnitWorld));
        title.reset(new gp::Font(base, 21.f, gp::FontStyleBold, gp::UnitWorld));
        sub.reset(new gp::Font(base, 14.f, gp::FontStyleRegular, gp::UnitWorld));
    }
};

inline float textWidth(gp::Graphics& g, const std::wstring& s, const gp::Font& f) {
    gp::StringFormat fmt(gp::StringFormat::GenericTypographic()); fmt.SetFormatFlags(fmt.GetFormatFlags() | gp::StringFormatFlagsMeasureTrailingSpaces);
    gp::RectF box; g.MeasureString(s.c_str(), -1, &f, gp::PointF(0, 0), &fmt, &box); return box.Width;
}
inline void text(gp::Graphics& g, const std::wstring& s, const gp::Font& f, const gp::Color& c, float x, float y) {
    gp::SolidBrush b(c); g.DrawString(s.c_str(), -1, &f, gp::PointF(x, y), gp::StringFormat::GenericTypographic(), &b);
}

// La carte, coin haut gauche en (0,0). since : secondes depuis l'affichage de ce contenu ; left : part de vie restante (1 → 0).
inline void drawCard(gp::Graphics& g, const Fonts& fonts, const popup::Card& card, double since, double left) {
    const popup::Tone t = card.tone;
    for (int k = 16; k >= 1; --k) {            // ombre portée puis halo à la couleur de l'état
        gp::GraphicsPath sh; roundRect(sh, (float)-k, (float)-k + 9, kCardW + 2 * k, kCardH + 2 * k, 18.f + k);
        gp::Pen ps(gp::Color((BYTE)(14 * std::pow(1.0 - k / 17.0, 1.5)), 0, 0, 0), 2.f); g.DrawPath(&ps, &sh);
        gp::GraphicsPath gl; roundRect(gl, (float)-k, (float)-k, kCardW + 2 * k, kCardH + 2 * k, 18.f + k);
        gp::Pen pg(toneColor(t, (int)(40 * std::pow(1.0 - k / 17.0, 2.0))), 2.f); g.DrawPath(&pg, &gl);
    }
    gp::GraphicsPath shape; roundRect(shape, 0, 0, kCardW, kCardH, 18);
    gp::LinearGradientBrush bg(gp::PointF(-1, -1), gp::PointF(kCardW + 1, kCardH + 1), gp::Color(255, 0x1D, 0x17, 0x32), gp::Color(255, 0x13, 0x0F, 0x23));
    g.FillPath(&bg, &shape);

    // pastille de l'icône (elle tremble quand on débranche) et sa marque (croix, coche, plus)
    const double shake = since - 0.45;
    const float sx = (t == popup::Tone::Lost && shake > 0 && shake < 0.6) ? (float)(std::sin(shake * 42) * 5 * (1 - shake / 0.6)) : 0.f;
    {
        gp::GraphicsPath tile; roundRect(tile, 18 + sx, 22, 60, 60, 15);
        gp::SolidBrush fill(toneColor(t, 33)); g.FillPath(&fill, &tile);
        gp::Pen edge(toneColor(t), 1.5f); g.DrawPath(&edge, &tile);
        const gp::GraphicsState st = g.Save(); g.TranslateTransform(31 + sx, 35); g.ScaleTransform(34.f / 24, 34.f / 24);
        drawGlyph(g, card.glyph, toneColor(t)); g.Restore(st);
    }
    const double q = std::max(0.0, std::min(1.0, (since - 0.25) / 0.35));
    const float pop = (float)(1 + 2.2 * std::pow(q - 1, 3) + 1.2 * std::pow(q - 1, 2));
    if (pop > 0.02f) {
        const gp::GraphicsState st = g.Save(); g.TranslateTransform(74, 78); g.ScaleTransform(pop, pop);
        gp::SolidBrush rim(gp::Color(255, 0x17, 0x12, 0x28)), fill(toneColor(t));
        g.FillEllipse(&rim, -12.f, -12.f, 24.f, 24.f); g.FillEllipse(&fill, -9.f, -9.f, 18.f, 18.f);
        gp::Pen p(gp::Color(255, 0x0D, 0x0A, 0x18), 2.2f); roundPen(p);
        if (t == popup::Tone::Lost) { g.DrawLine(&p, -3.5f, -3.5f, 3.5f, 3.5f); g.DrawLine(&p, 3.5f, -3.5f, -3.5f, 3.5f); }
        else if (t == popup::Tone::New) { g.DrawLine(&p, -4.5f, 0.f, 4.5f, 0.f); g.DrawLine(&p, 0.f, -4.5f, 0.f, 4.5f); }
        else { const gp::PointF v[] = {{-4.5f, 0.2f}, {-1.5f, 3.2f}, {4.5f, -3.0f}}; g.DrawLines(&p, v, 3); }
        g.Restore(st);
    }

    const gp::Color muted(255, 0xB4, 0xAA, 0xCB), white(255, 0xF3, 0xF0, 0xFA);
    drawLogo(g, 100, 14, 16);
    text(g, L"Soriq", *fonts.brand, muted, 122, 14);
    text(g, wide(card.title), *fonts.title, white, 99, 34);
    {   // « nom. suite » : le nom est raccourci s'il ne tient pas
        const float room = (t == popup::Tone::Back ? 370.f : 424.f) - 100.f;
        std::wstring name = wide(card.name); const std::wstring rest = wide(card.tail);
        std::wstring line = name + L". " + rest;
        if (textWidth(g, line, *fonts.sub) > room) {
            while (name.size() > 3 && textWidth(g, name + L"\u2026 " + rest, *fonts.sub) > room) name.pop_back();
            while (!name.empty() && name.back() == L' ') name.pop_back();
            line = name + L"\u2026 " + rest;
        }
        text(g, line, *fonts.sub, muted, 100, 67);
    }
    gp::Pen cross(gp::Color(255, 0x8A, 0x7C, 0xB0), 2.f); roundPen(cross);      // fermer
    g.DrawLine(&cross, 411.f, 15.f, 421.f, 25.f); g.DrawLine(&cross, 421.f, 15.f, 411.f, 25.f);
    if (t == popup::Tone::Back) {                                              // le son revient : petites barres de niveau
        const double grow = std::max(0.0, std::min(1.0, (since - 0.35) / 0.3));
        gp::SolidBrush bar(toneColor(t));
        for (int j = 0; j < 5; ++j) {
            const float h = (float)(5 + grow * 24 * std::fabs(std::sin(since * (7.3 + j * 1.7) + j * 1.3)));
            gp::GraphicsPath b; roundRect(b, 379.f + j * 9, 88 - h, 5, h, 2.4f); g.FillPath(&bar, &b);
        }
    }
    {   // temps restant
        const gp::GraphicsState st = g.Save(); g.SetClip(&shape);
        gp::SolidBrush life(toneColor(t)); g.FillRectangle(&life, 0.f, kCardH - 4, (float)(kCardW * std::max(0.0, std::min(1.0, left))), 4.f);
        g.Restore(st);
    }
    gp::Pen border(toneColor(t), 1.5f); g.DrawPath(&border, &shape);
}

// ---- fenêtres -----------------------------------------------------------------------------------------------------
struct Pending { popup::Card card; double delay; };

struct Win {
    HWND hwnd = nullptr; popup::Card card;
    double age = 0, since = 0, closing = -1;          // age : depuis l'apparition de la fenêtre ; since : depuis ce contenu ; closing : ≥ 0 pendant la sortie
    float y = -1;
    HDC dc = nullptr; HBITMAP bmp = nullptr, old = nullptr; std::unique_ptr<gp::Bitmap> surface;
    ~Win() {
        surface.reset();
        if (dc) { SelectObject(dc, old); DeleteDC(dc); }
        if (bmp) DeleteObject(bmp);
        if (hwnd) DestroyWindow(hwnd);
    }
};

struct State {
    std::mutex mx; std::vector<Pending> inbox;
    std::atomic<HWND> ctl{nullptr}; HANDLE thread = nullptr, ready = nullptr;
    std::vector<std::unique_ptr<Win>> wins;           // wins[0] : la plus récente, en bas
    std::vector<Pending> later;
    std::unique_ptr<Fonts> fonts;
    float scale = 1; int w = 0, h = 0; bool ticking = false; LARGE_INTEGER last{};
};
inline State& state() { static State s; return s; }

static const UINT WM_POPUP_NEW = WM_APP + 20;

inline bool exclusiveFullscreen() {                   // un jeu en plein écran exclusif : une fenêtre par-dessus le ferait sortir
    typedef HRESULT (WINAPI *Fn)(int*);
    Fn f = reinterpret_cast<Fn>(reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"shell32.dll"), "SHQueryUserNotificationState")));
    int s = 0; return f && SUCCEEDED(f(&s)) && s == 3 /* QUNS_RUNNING_D3D_FULL_SCREEN */;
}
inline void hideFromCapture(HWND h) {                 // Windows 10 2004 et plus récent ; avant, la valeur donnerait un rectangle noir : on ne fait rien
    typedef LONG (WINAPI *Ver)(OSVERSIONINFOW*);
    typedef BOOL (WINAPI *Aff)(HWND, DWORD);
    Ver ver = reinterpret_cast<Ver>(reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion")));
    Aff aff = reinterpret_cast<Aff>(reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowDisplayAffinity")));
    OSVERSIONINFOW v{}; v.dwOSVersionInfoSize = sizeof v;
    if (ver && aff && ver(&v) == 0 && v.dwBuildNumber >= 19041) aff(h, 0x11 /* WDA_EXCLUDEFROMCAPTURE */);
}

inline LRESULT CALLBACK cardProc(HWND hw, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    if (msg == WM_SETCURSOR) { SetCursor(LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_HAND))); return TRUE; }
    if (msg == WM_LBUTTONUP) {
        State& s = state();
        const float x = (short)LOWORD(lp) / s.scale - kPadL, y = (short)HIWORD(lp) / s.scale - kPadY;
        for (auto& w : s.wins) if (w->hwnd == hw && w->closing < 0) {
            const bool onCross = x >= 396 && y <= 38;
            const bool settings = w->card.tone == popup::Tone::New;
            w->closing = 0;
            if (!onCross && gOpen) gOpen(settings);
            break;
        }
        return 0;
    }
    return DefWindowProcW(hw, msg, wp, lp);
}

inline bool makeWindow(Win& w) {
    State& s = state();
    w.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, L"SoriqPopup", L"Soriq", WS_POPUP, 0, 0, s.w, s.h, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!w.hwnd) return false;
    BITMAPINFO bi{}; bi.bmiHeader.biSize = sizeof bi.bmiHeader; bi.bmiHeader.biWidth = s.w; bi.bmiHeader.biHeight = -s.h; bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr; w.bmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    w.dc = CreateCompatibleDC(nullptr);
    if (!w.bmp || !w.dc) return false;
    w.old = static_cast<HBITMAP>(SelectObject(w.dc, w.bmp));
    w.surface.reset(new gp::Bitmap(s.w, s.h, s.w * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(bits)));
    hideFromCapture(w.hwnd);
    return true;
}

inline void paint(Win& w, int x, int y) {
    State& s = state();
    const double i = std::max(0.0, std::min(1.0, w.age / kIn)), o = w.closing < 0 ? 0.0 : std::min(1.0, w.closing / kOut);
    const double back = 1 + 2.2 * std::pow(i - 1, 3) + 1.2 * std::pow(i - 1, 2), ease = 1 - std::pow(1 - o, 3);
    const float dx = (float)((1 - back) * 480 + ease * 480);
    {
        gp::Graphics g(w.surface.get());
        g.SetSmoothingMode(gp::SmoothingModeAntiAlias); g.SetTextRenderingHint(gp::TextRenderingHintAntiAlias); g.SetPixelOffsetMode(gp::PixelOffsetModeHalf);
        g.Clear(gp::Color(0, 0, 0, 0));
        g.ScaleTransform(s.scale, s.scale); g.TranslateTransform(kPadL + dx, kPadY);
        drawCard(g, *s.fonts, w.card, w.since, 1.0 - (w.since - 0.3) / lifeOf(w.card.tone));
    }
    GdiFlush();
    POINT pos{x, y}, src{0, 0}; SIZE size{s.w, s.h};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)(255 * std::max(0.0, std::min(1.0, i * 3) * (1 - o))), AC_SRC_ALPHA};
    UpdateLayeredWindow(w.hwnd, nullptr, &pos, &size, w.dc, &src, 0, &bf, ULW_ALPHA);
}

inline void add(const popup::Card& card) {
    State& s = state();
    for (auto& w : s.wins) {                           // même sujet : la carte change sur place (débranché → reconnecté)
        bool same = false; for (const auto& a : card.ids) for (const auto& b : w->card.ids) if (a == b) same = true;
        if (same && w->closing < 0) { w->card = card; w->since = 0; w->age = std::min(w->age, kIn); return; }
    }
    if (exclusiveFullscreen()) return;
    std::unique_ptr<Win> w(new Win); w->card = card;
    if (!makeWindow(*w)) return;
    s.wins.insert(s.wins.begin(), std::move(w));
    while (s.wins.size() > kMaxCards) s.wins.pop_back();
}

inline void tick() {
    State& s = state();
    LARGE_INTEGER now, f; QueryPerformanceCounter(&now); QueryPerformanceFrequency(&f);
    const double dt = std::min(0.1, double(now.QuadPart - s.last.QuadPart) / double(f.QuadPart)); s.last = now;
    for (size_t i = 0; i < s.later.size();) {
        s.later[i].delay -= dt;
        if (s.later[i].delay <= 0) { const popup::Card c = s.later[i].card; s.later.erase(s.later.begin() + i); add(c); } else ++i;
    }
    RECT work{}; SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    POINT mouse{}; GetCursorPos(&mouse);
    for (size_t i = 0; i < s.wins.size(); ++i) {
        Win& w = *s.wins[i];
        const float target = (float)(work.bottom - s.h) - (float)i * kStep * s.scale;
        const bool fresh = w.y < 0;
        w.y = fresh ? target : w.y + (target - w.y) * (float)std::min(1.0, dt * 14);
        const int x = work.right - s.w, y = (int)std::lround(w.y);
        const RECT card{x + (int)(kPadL * s.scale), y + (int)(kPadY * s.scale), x + (int)((kPadL + kCardW) * s.scale), y + (int)((kPadY + kCardH) * s.scale)};
        const bool hover = !fresh && PtInRect(&card, mouse);      // souris dessus : le compte à rebours s'arrête
        w.age += dt;
        if (w.closing >= 0) w.closing += dt;
        else {
            w.since += dt;
            if (hover) w.since = std::min(w.since, lifeOf(w.card.tone) * 0.7);
            if (w.since - 0.3 >= lifeOf(w.card.tone)) w.closing = 0;
        }
        paint(w, x, y);
        if (fresh) { ShowWindow(w.hwnd, SW_SHOWNOACTIVATE); SetWindowPos(w.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE); }
    }
    for (size_t i = 0; i < s.wins.size();) if (s.wins[i]->closing >= kOut) s.wins.erase(s.wins.begin() + i); else ++i;
    if (s.wins.empty() && s.later.empty()) { KillTimer(s.ctl.load(), 1); s.ticking = false; }
}

inline LRESULT CALLBACK ctlProc(HWND hw, UINT msg, WPARAM wp, LPARAM lp) {
    State& s = state();
    if (msg == WM_POPUP_NEW) {
        std::vector<Pending> in; { std::lock_guard<std::mutex> g(s.mx); in.swap(s.inbox); }
        if (!gEnabled.load()) { s.wins.clear(); s.later.clear(); return 0; }
        if (!s.ticking && !in.empty()) { QueryPerformanceCounter(&s.last); SetTimer(hw, 1, 15, nullptr); s.ticking = true; }
        for (const auto& p : in) { if (p.delay > 0) s.later.push_back(p); else add(p.card); }
        return 0;
    }
    if (msg == WM_TIMER) { tick(); return 0; }
    if (msg == WM_CLOSE) { s.wins.clear(); s.later.clear(); DestroyWindow(hw); return 0; }
    if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(hw, msg, wp, lp);
}

inline DWORD WINAPI popupThread(LPVOID) {
    State& s = state();
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);      // ouvrir la fenêtre Soriq depuis un clic (ShellExecute)
    gp::GdiplusStartupInput in; ULONG_PTR token = 0;
    if (gp::GdiplusStartup(&token, &in, nullptr) == gp::Ok) {
        WNDCLASSW card{}; card.lpfnWndProc = cardProc; card.hInstance = GetModuleHandleW(nullptr); card.lpszClassName = L"SoriqPopup"; RegisterClassW(&card);
        WNDCLASSW ctl{}; ctl.lpfnWndProc = ctlProc; ctl.hInstance = card.hInstance; ctl.lpszClassName = L"SoriqPopupCtl"; RegisterClassW(&ctl);
        HDC screen = GetDC(nullptr); const int dpi = screen ? GetDeviceCaps(screen, LOGPIXELSX) : 96; if (screen) ReleaseDC(nullptr, screen);
        s.scale = (dpi > 0 ? dpi : 96) / 96.f * 0.86f;
        s.w = (int)std::ceil(kWinW * s.scale); s.h = (int)std::ceil(kWinH * s.scale);
        s.fonts.reset(new Fonts);
        s.ctl = CreateWindowExW(0, L"SoriqPopupCtl", L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, card.hInstance, nullptr);
    }
    SetEvent(s.ready);
    if (s.ctl.load()) { MSG m; while (GetMessageW(&m, nullptr, 0, 0) > 0) { TranslateMessage(&m); DispatchMessageW(&m); } }
    s.wins.clear(); s.fonts.reset(); s.ctl = nullptr;
    if (token) gp::GdiplusShutdown(token);
    CoUninitialize();
    return 0;
}

inline void start() {
    State& s = state(); if (s.thread) return;
    s.ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    s.thread = CreateThread(nullptr, 0, popupThread, nullptr, 0, nullptr);
    if (s.thread) WaitForSingleObject(s.ready, 3000);
}
inline void post(const popup::Card& card, double delay = 0) {      // appelable depuis n'importe quel fil ; sans effet si les popups sont coupés
    State& s = state(); const HWND ctl = s.ctl.load();
    if (!ctl || !gEnabled.load()) return;
    { std::lock_guard<std::mutex> g(s.mx); s.inbox.push_back({card, delay}); }
    PostMessageW(ctl, WM_POPUP_NEW, 0, 0);
}
inline void setEnabled(bool on) {
    gEnabled = on;
    State& s = state(); const HWND ctl = s.ctl.load(); if (ctl && !on) PostMessageW(ctl, WM_POPUP_NEW, 0, 0);
}
inline void stop() {
    State& s = state(); if (!s.thread) return;
    if (const HWND ctl = s.ctl.load()) PostMessageW(ctl, WM_CLOSE, 0, 0);
    WaitForSingleObject(s.thread, 2000); CloseHandle(s.thread); s.thread = nullptr;
    if (s.ready) { CloseHandle(s.ready); s.ready = nullptr; }
}

}} // namespace soriq::popupwin
