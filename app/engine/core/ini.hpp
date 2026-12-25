// soriq.ini : « clé=valeur », une par ligne ; # ou ; en début de ligne = commentaire ; une clé peut être répétée (source=…).
// Portable (pas de Windows ici) pour pouvoir être testé sous Linux.
#pragma once
#include <cctype>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace soriq { namespace ini {

inline std::string lower(std::string x) { for (auto& c : x) c = (char)std::tolower((unsigned char)c); return x; }
inline std::string trim(const std::string& x) {
    size_t a = 0, b = x.size();
    while (a < b && (x[a] == ' ' || x[a] == '\t' || x[a] == '\r' || x[a] == '\n')) ++a;
    while (b > a && (x[b - 1] == ' ' || x[b - 1] == '\t' || x[b - 1] == '\r' || x[b - 1] == '\n')) --b;
    return x.substr(a, b - a);
}

struct Ini {
    bool exists = false;
    std::map<std::string, std::vector<std::string>> kv;
    std::string first(const char* k) const { auto it = kv.find(k); return it == kv.end() || it->second.empty() ? std::string() : it->second.front(); }
};

inline Ini parse(const std::string& text) {
    Ini out; out.exists = true;
    std::istringstream in(text); std::string line; bool firstLine = true;
    while (std::getline(in, line)) {
        if (firstLine && line.size() >= 3 && (unsigned char)line[0] == 0xEF && (unsigned char)line[1] == 0xBB && (unsigned char)line[2] == 0xBF) line = line.substr(3);   // BOM UTF-8 (Bloc-notes)
        firstLine = false;
        line = trim(line);
        if (line.empty() || line[0] == '#' || line[0] == ';') continue;
        const size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        const std::string k = lower(trim(line.substr(0, eq))), v = trim(line.substr(eq + 1));
        if (!k.empty() && !v.empty()) out.kv[k].push_back(v);
    }
    return out;
}

// Remplace la valeur de la première ligne active « clé=… » (commentaires et autres lignes intacts) ; ajoute « clé=valeur » à la fin si la clé n'existe pas.
// Les fins de ligne du fichier (\n ou \r\n) sont conservées.
inline std::string setKey(const std::string& text0, const std::string& key, const std::string& value) {
    const std::string want = lower(key);
    const bool hasBom = text0.size() >= 3 && (unsigned char)text0[0] == 0xEF && (unsigned char)text0[1] == 0xBB && (unsigned char)text0[2] == 0xBF;   // BOM du Bloc-notes : gardé, mais jamais confondu avec la clé
    const std::string text = hasBom ? text0.substr(3) : text0;
    std::string out; size_t pos = 0; bool done = false; const bool crlf = text.find("\r\n") != std::string::npos;
    while (pos < text.size()) {
        size_t nl = text.find('\n', pos); const bool hasNl = nl != std::string::npos; if (!hasNl) nl = text.size();
        std::string line = text.substr(pos, nl - pos); std::string eol;
        if (!line.empty() && line.back() == '\r') { line.pop_back(); eol = "\r"; }
        if (hasNl) eol += "\n";
        const std::string t = trim(line);
        if (!done && !t.empty() && t[0] != '#' && t[0] != ';') {
            const size_t eq = t.find('=');
            if (eq != std::string::npos && lower(trim(t.substr(0, eq))) == want) { out += key + "=" + value + eol; done = true; pos = hasNl ? nl + 1 : nl; if (!hasNl) pos = text.size(); continue; }
        }
        out += line + eol; pos = hasNl ? nl + 1 : text.size();
    }
    if (!done) { if (!out.empty() && out.back() != '\n') out += crlf ? "\r\n" : "\n"; out += key + "=" + value + (crlf ? "\r\n" : "\n"); }
    return (hasBom ? std::string("\xEF\xBB\xBF") : std::string()) + out;
}

}}  // namespace soriq::ini
