// Côté Windows de la mise à jour (core/update.hpp) : téléchargement HTTPS par WinHTTP, écriture de l'installeur dans le
// dossier temporaire de l'utilisateur, lancement silencieux. L'installeur attend que Soriq soit fermé, puis le relance.
#pragma once
#include <windows.h>
#include <winhttp.h>
#include <cstdint>
#include <functional>
#include <string>
#include "../core/update.hpp"

namespace soriq { namespace updatewin {

inline std::wstring wide(const std::string& s) {
    if (s.empty()) return L"";
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    std::wstring w(static_cast<size_t>(n > 0 ? n : 0), L'\0'); if (n > 0) MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), &w[0], n);
    return w;
}

struct Handle { HINTERNET h = nullptr; ~Handle() { if (h) WinHttpCloseHandle(h); } operator HINTERNET() const { return h; } };

inline bool fetch(const std::string& url, uint64_t max, std::string& out, const std::function<bool(uint64_t, uint64_t)>& progress) {
    out.clear();
    const std::wstring w = wide(url);
    URL_COMPONENTS u{}; u.dwStructSize = sizeof u; wchar_t host[256] = {0}, path[2048] = {0};
    u.lpszHostName = host; u.dwHostNameLength = 255; u.lpszUrlPath = path; u.dwUrlPathLength = 2047;
    if (!WinHttpCrackUrl(w.c_str(), 0, 0, &u)) return false;
    Handle ses; ses.h = WinHttpOpen(L"Soriq", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!ses.h) return false;
    WinHttpSetTimeouts(ses, 15000, 15000, 30000, 30000);
    Handle con; con.h = WinHttpConnect(ses, host, u.nPort, 0); if (!con.h) return false;
    // les redirections de GitHub vers son serveur de fichiers sont suivies ; WinHTTP refuse de retomber de HTTPS à HTTP
    Handle req; req.h = WinHttpOpenRequest(con, L"GET", path, nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, u.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0);
    if (!req.h || !WinHttpSendRequest(req, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) || !WinHttpReceiveResponse(req, nullptr)) return false;
    DWORD status = 0, len = sizeof status;
    if (!WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &len, WINHTTP_NO_HEADER_INDEX) || status != 200) return false;
    DWORD total = 0; len = sizeof total;
    if (!WinHttpQueryHeaders(req, WINHTTP_QUERY_CONTENT_LENGTH | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &total, &len, WINHTTP_NO_HEADER_INDEX)) total = 0;
    if (total > max) return false;
    char buf[32 * 1024];
    for (;;) {
        DWORD got = 0;
        if (!WinHttpReadData(req, buf, sizeof buf, &got)) return false;
        if (!got) break;
        if (out.size() + got > max) return false;
        out.append(buf, got);
        if (progress && !progress(out.size(), total)) return false;
    }
    return !out.empty() && (!total || out.size() == total);   // une coupure en route ne passe pas pour un fichier complet
}

// Écrit l'installeur dans %TEMP%\Soriq-maj et le lance en mode mise à jour (silencieux, puis relance de Soriq).
inline bool install(const std::string& name, const std::string& data) {
    wchar_t tmp[MAX_PATH + 1] = {0}; const DWORD n = GetTempPathW(MAX_PATH, tmp); if (!n || n > MAX_PATH) return false;
    const std::wstring dir = std::wstring(tmp) + L"Soriq-maj";
    CreateDirectoryW(dir.c_str(), nullptr);
    const std::wstring file = dir + L"\\" + wide(name);
    const HANDLE f = CreateFileW(file.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    DWORD wrote = 0; const bool ok = WriteFile(f, data.data(), static_cast<DWORD>(data.size()), &wrote, nullptr) && wrote == data.size();
    CloseHandle(f);
    if (!ok) return false;
    SetEnvironmentVariableW(L"SORIQ_RESTARTED", nullptr);   // le Soriq relancé par l'installeur démarre comme un lancement normal
    std::wstring cmd = L"\"" + file + L"\" /S /UPDATE";
    STARTUPINFOW si{}; si.cb = sizeof si; PROCESS_INFORMATION pi{};
    if (!CreateProcessW(file.c_str(), &cmd[0], nullptr, nullptr, FALSE, 0, nullptr, dir.c_str(), &si, &pi)) return false;
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    return true;
}

}}  // namespace soriq::updatewin
