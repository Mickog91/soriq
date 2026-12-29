// Analyse minimale d'une requête HTTP et utilitaires JSON. Portable, testé sous Linux.
#pragma once
#include <cctype>
#include <cstdlib>
#include <map>
#include <string>

namespace soriq::http {

struct Request {
    bool ok = false;
    std::string method, path;
    std::map<std::string, std::string> query;    // clés telles quelles, valeurs décodées
    std::map<std::string, std::string> headers;  // clés en minuscules
    std::string body;                            // corps de la requête : seulement lu pour l'envoi d'un son ou d'un profil (voir readRaw), vide partout ailleurs
};

inline int hexVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

inline std::string urlDecode(const std::string& s) {
    std::string out;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '+') out += ' ';
        else if (s[i] == '%' && i + 2 < s.size() + 0 && hexVal(s[i + 1]) >= 0 && hexVal(s[i + 2]) >= 0) { out += static_cast<char>(hexVal(s[i + 1]) * 16 + hexVal(s[i + 2])); i += 2; }
        else out += s[i];
    }
    return out;
}

inline std::string lower(std::string s) { for (auto& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); return s; }

// `raw` : requête complète jusqu'à la ligne vide incluse, suivie du corps s'il a été lu (l'API utilise la chaîne de requête, sauf pour l'envoi d'un son).
inline Request parse(const std::string& raw) {
    Request r;
    const size_t eol = raw.find("\r\n");
    if (eol == std::string::npos) return r;
    const std::string line = raw.substr(0, eol);
    const size_t s1 = line.find(' '), s2 = line.find(' ', s1 == std::string::npos ? 0 : s1 + 1);
    if (s1 == std::string::npos || s2 == std::string::npos) return r;
    r.method = line.substr(0, s1);
    std::string target = line.substr(s1 + 1, s2 - s1 - 1);
    const size_t q = target.find('?');
    r.path = urlDecode(target.substr(0, q));
    if (q != std::string::npos) {
        std::string qs = target.substr(q + 1);
        size_t pos = 0;
        while (pos <= qs.size()) {
            size_t amp = qs.find('&', pos); if (amp == std::string::npos) amp = qs.size();
            const std::string kv = qs.substr(pos, amp - pos);
            if (!kv.empty()) { const size_t eq = kv.find('='); r.query[urlDecode(kv.substr(0, eq))] = eq == std::string::npos ? "" : urlDecode(kv.substr(eq + 1)); }
            pos = amp + 1;
        }
    }
    size_t pos = eol + 2;
    while (pos < raw.size()) {
        size_t e = raw.find("\r\n", pos); if (e == std::string::npos) break;
        if (e == pos) { r.body = raw.substr(e + 2); break; }
        const std::string h = raw.substr(pos, e - pos); const size_t c = h.find(':');
        if (c != std::string::npos) { std::string v = h.substr(c + 1); while (!v.empty() && v.front() == ' ') v.erase(v.begin()); r.headers[lower(h.substr(0, c))] = v; }
        pos = e + 2;
    }
    r.ok = !r.method.empty() && !r.path.empty() && r.path[0] == '/';
    return r;
}

// Lit une requête sur une connexion : les en-têtes (16 Ko au plus), puis le corps SEULEMENT pour l'envoi d'un son
// (POST /v1/pads/upload, avec le bon jeton, 40 Mo au plus). Toute autre requête garde un corps ignoré : le jeton se vérifie
// avant de lire le moindre octet du corps. `recvFn(buf, taille)` renvoie le nombre d'octets reçus (<= 0 : fin ou délai dépassé).
constexpr std::size_t kMaxUploadBytes = 40u * 1024u * 1024u;
constexpr std::size_t kMaxProfileBytes = 256 * 1024;   // fichier de profil importé
template <class RecvFn>
inline std::string readRaw(RecvFn recvFn, const std::string& token) {
    std::string raw; char buf[16384];
    while (raw.size() < 16384 && raw.find("\r\n\r\n") == std::string::npos) { const int n = recvFn(buf, 2048); if (n <= 0) break; raw.append(buf, static_cast<std::size_t>(n)); }
    const std::size_t he = raw.find("\r\n\r\n");
    if (he == std::string::npos) return raw;
    const Request h = parse(raw.substr(0, he + 4));
    const bool sound = h.path == "/v1/pads/upload", profile = h.path == "/v1/profiles/import";
    if (!h.ok || h.method != "POST" || (!sound && !profile)) return raw;
    const auto t = h.headers.find("x-soriq-token");
    const bool tokenOk = !token.empty() && ((t != h.headers.end() && t->second == token) || (h.query.count("token") && h.query.at("token") == token));
    const auto cl = h.headers.find("content-length");
    if (!tokenOk || cl == h.headers.end()) return raw;
    const unsigned long long len = std::strtoull(cl->second.c_str(), nullptr, 10);
    if (len == 0 || len > (sound ? kMaxUploadBytes : kMaxProfileBytes)) return raw;
    const std::size_t want = he + 4 + static_cast<std::size_t>(len);
    while (raw.size() < want) { const int n = recvFn(buf, static_cast<std::size_t>(sizeof buf)); if (n <= 0) break; raw.append(buf, static_cast<std::size_t>(n)); }
    return raw;
}

inline std::string jsonEscape(const std::string& s) {
    std::string o;
    for (unsigned char c : s) {
        if (c == '"') o += "\\\""; else if (c == '\\') o += "\\\\";
        else if (c == '\n') o += "\\n"; else if (c == '\r') o += "\\r"; else if (c == '\t') o += "\\t";
        else if (c < 0x20) { char b[8]; std::snprintf(b, sizeof b, "\\u%04x", c); o += b; }
        else o += static_cast<char>(c);
    }
    return o;
}

}  // namespace soriq::http
