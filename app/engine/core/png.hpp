// Encodeur PNG minimal (RGBA 8 bits, deflate « stocké » sans compression) + base64, sans aucune dépendance.
// Sert à envoyer à la page l'icône d'une application (32×32 : ~4 Ko). Portable, testé sous Linux (aller-retour complet dans core_tests).
#pragma once
#include <algorithm>
#include <cstdint>
#include <string>

namespace soriq::img {

inline uint32_t crc32(const uint8_t* d, size_t n, uint32_t crc = 0) {
    static uint32_t table[256]; static bool ready = false;
    if (!ready) { for (uint32_t i = 0; i < 256; ++i) { uint32_t c = i; for (int k = 0; k < 8; ++k) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1; table[i] = c; } ready = true; }
    crc = ~crc; for (size_t i = 0; i < n; ++i) crc = table[(crc ^ d[i]) & 0xFF] ^ (crc >> 8);
    return ~crc;
}
inline uint32_t adler32(const uint8_t* d, size_t n) {
    uint32_t a = 1, b = 0; for (size_t i = 0; i < n; ++i) { a = (a + d[i]) % 65521; b = (b + a) % 65521; }
    return (b << 16) | a;
}
inline std::string base64(const std::string& in) {
    static const char* T = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out; out.reserve((in.size() + 2) / 3 * 4);
    size_t i = 0;
    for (; i + 2 < in.size(); i += 3) {
        const uint32_t v = ((uint8_t)in[i] << 16) | ((uint8_t)in[i + 1] << 8) | (uint8_t)in[i + 2];
        out += T[v >> 18]; out += T[(v >> 12) & 63]; out += T[(v >> 6) & 63]; out += T[v & 63];
    }
    if (i + 1 == in.size()) { const uint32_t v = (uint8_t)in[i] << 16; out += T[v >> 18]; out += T[(v >> 12) & 63]; out += "=="; }
    else if (i + 2 == in.size()) { const uint32_t v = ((uint8_t)in[i] << 16) | ((uint8_t)in[i + 1] << 8); out += T[v >> 18]; out += T[(v >> 12) & 63]; out += T[(v >> 6) & 63]; out += '='; }
    return out;
}

namespace detail {
inline void put32(std::string& s, uint32_t v) { for (int k = 24; k >= 0; k -= 8) s += (char)((v >> k) & 0xFF); }
inline void chunk(std::string& out, const char* type, const std::string& data) {
    put32(out, (uint32_t)data.size());
    std::string td(type, 4); td += data;
    out += td; put32(out, crc32(reinterpret_cast<const uint8_t*>(td.data()), td.size()));
}
}  // namespace detail

// rgba : w*h*4 octets, ligne par ligne, du haut vers le bas. Renvoie « » si les dimensions sont absurdes.
inline std::string encodePng(const uint8_t* rgba, int w, int h) {
    if (!rgba || w <= 0 || h <= 0 || w > 1024 || h > 1024) return "";
    std::string raw; raw.reserve((size_t)(1 + w * 4) * (size_t)h);
    for (int y = 0; y < h; ++y) { raw += '\0'; raw.append(reinterpret_cast<const char*>(rgba + (size_t)y * (size_t)w * 4), (size_t)w * 4); }
    std::string z = "\x78\x01";                                       // zlib : pas de compression, blocs « stockés » de 65535 octets au plus
    for (size_t pos = 0; pos < raw.size() || pos == 0;) {
        const size_t n = std::min<size_t>(65535, raw.size() - pos); const bool last = pos + n >= raw.size();
        z += (char)(last ? 1 : 0); z += (char)(n & 0xFF); z += (char)(n >> 8); z += (char)(~n & 0xFF); z += (char)((~n >> 8) & 0xFF);
        z.append(raw, pos, n); pos += n; if (last) break;
    }
    detail::put32(z, adler32(reinterpret_cast<const uint8_t*>(raw.data()), raw.size()));
    std::string out = "\x89PNG\r\n\x1a\n", ihdr;
    detail::put32(ihdr, (uint32_t)w); detail::put32(ihdr, (uint32_t)h); ihdr += std::string("\x08\x06\x00\x00\x00", 5);   // 8 bits, RGBA, sans entrelacement
    detail::chunk(out, "IHDR", ihdr); detail::chunk(out, "IDAT", z); detail::chunk(out, "IEND", "");
    return out;
}
inline std::string pngDataUri(const uint8_t* rgba, int w, int h) {
    const std::string p = encodePng(rgba, w, h); return p.empty() ? "" : "data:image/png;base64," + base64(p);
}

}  // namespace soriq::img
