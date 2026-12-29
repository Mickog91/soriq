// Profils : des jeux de réglages nommés (volumes, sorties, effets, égaliseurs, soundboard, ducking) à charger selon le live,
// à exporter dans un fichier et à importer. Un profil est le texte de settings::Store : au chargement il passe donc par la MÊME
// validation que les réglages de la page. Tous les profils tiennent dans un seul fichier (les noms n'ont pas à être des noms de fichiers).
// Deux règles : charger un profil ne touche jamais à la coupure du micro, et les pistes absentes retrouvent leurs réglages à leur retour.
// Tout se passe sous le verrou des sources. Portable, testé sous Linux.
#pragma once
#include <functional>
#include <string>
#include <utility>
#include <vector>
#include "settings.hpp"

namespace soriq::profiles {

constexpr std::size_t kMax = 16, kImportBytes = 256 * 1024;
using Reply = std::pair<int, std::string>;   // statut HTTP et corps JSON

inline Reply fail(int status, const std::string& msg) { return {status, "{\"error\":\"" + http::jsonEscape(msg) + "\"}"}; }

// Ce qu'on garde d'un jeu de réglages : ni les applications à attendre, ni l'ajout automatique.
inline void strip(settings::Store& s) { s.open.clear(); s.waiting.clear(); s.teqDone.clear(); s.autoOn = false; s.autoIgnored.clear(); }

inline std::string without(const std::string& query, std::initializer_list<const char*> keys) {
    std::string out; std::size_t i = 0;
    while (i < query.size()) {
        std::size_t e = query.find('&', i); if (e == std::string::npos) e = query.size();
        const std::string kv = query.substr(i, e - i); const std::string k = kv.substr(0, kv.find('=')); bool drop = false;
        for (const char* x : keys) if (k == x) drop = true;
        if (!drop && !kv.empty()) out += (out.empty() ? "" : "&") + kv;
        i = e + 1;
    }
    return out;
}

inline bool sameKey(const settings::Entry& a, const settings::Entry& b) {
    if (a.kind == "mic" && b.kind == "mic") return true;                    // ton micro reste ton micro, même si tu en changes
    return a.kind == b.kind && api::lowerAscii(a.key) == api::lowerAscii(b.key);
}

// Applique `p` aux pistes présentes, et le range dans `live` (les réglages enregistrés) pour les pistes absentes.
inline void apply(const settings::Store& p, std::vector<api::Source>& srcs, const std::string& token, MasterParams* m, Soundboard* sb, settings::Store& live) {
    if (m && !p.master.empty()) settings::Store::post(srcs, token, m, nullptr, "/v1/master", p.master);
    if (sb) p.applyPads(srcs, token, sb);
    std::vector<bool> used(p.entries.size(), false);
    for (std::size_t id = 0; id < srcs.size(); ++id) {
        api::Source& s = srcs[id];
        if (!s.sends || (s.removed && s.removed())) continue;
        const settings::Entry here = settings::entryOf(s);
        for (std::size_t i = 0; i < p.entries.size(); ++i) if (sameKey(p.entries[i], here)) {
            const settings::Entry& e = p.entries[i]; used[i] = true;
            const std::string base = "/v1/sources/" + std::to_string(id);
            settings::Store::post(srcs, token, m, sb, base + "/sends", here.kind == "mic" ? without(e.sends, {"head_mute", "stream_mute"}) : e.sends);
            if (s.fx && !e.fx.empty()) settings::Store::post(srcs, token, m, sb, base + "/fx", e.fx);
            if (s.teq && !e.teq.empty()) { settings::Store::post(srcs, token, m, sb, base + "/teq", e.teq); live.teqDone.insert(here.key); }
            break;
        }
    }
    for (std::size_t i = 0; i < p.entries.size(); ++i) {
        if (used[i]) continue;
        const settings::Entry& e = p.entries[i];
        if (e.kind == "mic" || e.kind == "test") continue;
        bool found = false;
        for (settings::Entry& old : live.entries) if (sameKey(old, e)) { old.sends = e.sends; old.fx = e.fx; old.teq = e.teq; found = true; if (!old.teq.empty()) live.teqDone.insert(old.key); break; }
        if (!found && live.entries.size() < settings::Store::kMaxEntries) { settings::Entry n = e; n.active = false; live.entries.push_back(n); if (!n.teq.empty()) live.teqDone.insert(n.key); }
    }
}

struct Profile { std::string name, text; };

class Book {
public:
    std::vector<Profile> list;
    std::string active;                                   // le dernier profil chargé ou enregistré
    std::function<bool(const std::string&)> write;        // enregistre le fichier des profils ; faux si impossible

    std::string text() const {
        std::string t = "SORIQ-PROFILS 1\n";
        if (!active.empty()) t += "actif\t" + settings::enc(active) + "\n";
        for (const Profile& p : list) t += "profil\t" + settings::enc(p.name) + "\n" + p.text + "fin\n";
        return t;
    }
    void load(const std::string& file) {                  // tolérant : ce qui est illisible est ignoré
        list.clear(); active.clear();
        if (file.rfind("SORIQ-PROFILS 1\n", 0) != 0) return;
        std::size_t i = file.find('\n') + 1; std::string name, body; bool in = false;
        while (i < file.size()) {
            std::size_t e = file.find('\n', i); if (e == std::string::npos) e = file.size();
            const std::string line = file.substr(i, e - i); i = e + 1;
            if (!in && line.rfind("actif\t", 0) == 0) active = settings::dec(line.substr(6));
            else if (!in && line.rfind("profil\t", 0) == 0) { name = settings::dec(line.substr(7)); body.clear(); in = true; }
            else if (in && line == "fin") { in = false; if (okName(name) && find(name) == npos && list.size() < kMax) { const std::string clean = normalize(body); if (!clean.empty()) list.push_back({name, clean}); } }
            else if (in && body.size() < kImportBytes) body += line + "\n";
        }
        if (find(active) == npos) active.clear();
    }
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);
    std::size_t find(const std::string& name) const { const std::string l = api::lowerAscii(name); for (std::size_t i = 0; i < list.size(); ++i) if (api::lowerAscii(list[i].name) == l) return i; return npos; }
    static bool okName(const std::string& n) { return !n.empty() && n == api::trimSpaces(n) && api::validName(n); }
    // Relit et réécrit un jeu de réglages : seules les lignes reconnues restent. Vide si ce n'est pas un fichier de réglages.
    static std::string normalize(const std::string& in) {
        std::string t; t.reserve(in.size()); for (char c : in) if (c != '\r') t += c;
        if (t.size() >= 3 && t.compare(0, 3, "\xEF\xBB\xBF") == 0) t.erase(0, 3);   // marque UTF-8 ajoutée par certains éditeurs
        settings::Store s = settings::Store::parse(t);
        if (s.master.empty() && s.entries.empty()) return std::string();
        strip(s); return s.text();
    }
    static std::string current(std::vector<api::Source>& srcs, MasterParams* m, Soundboard* sb) { settings::Store s; s.capture(srcs, m, sb); strip(s); return s.text(); }

    std::string json() const {
        std::string b = "{\"profiles\":[";
        for (std::size_t i = 0; i < list.size(); ++i) b += std::string(i ? "," : "") + "\"" + http::jsonEscape(list[i].name) + "\"";
        return b + "],\"active\":\"" + http::jsonEscape(active) + "\",\"max\":" + std::to_string(kMax) + "}";
    }
    bool persist() { return !write || write(text()); }

    // Charge un profil (bouton de la page ou raccourci clavier). Faux s'il n'existe pas.
    bool use(const std::string& name, std::vector<api::Source>& srcs, const std::string& token, MasterParams* m, Soundboard* sb, settings::Store& live) {
        const std::size_t i = find(name); if (i == npos) return false;
        apply(settings::Store::parse(list[i].text), srcs, token, m, sb, live);
        if (active != list[i].name) { active = list[i].name; persist(); }
        return true;
    }

    // GET /v1/profiles ; POST /v1/profiles/save|load|delete?name= ; GET /v1/profiles/export?name= (vide : les réglages du moment) ;
    // POST /v1/profiles/import?name= avec le fichier dans le corps.
    Reply handle(const http::Request& r, std::vector<api::Source>& srcs, const std::string& token, MasterParams* m, Soundboard* sb, settings::Store& live, hotkeys::Store* hot) {
        const std::string name = r.query.count("name") ? api::trimSpaces(r.query.at("name")) : std::string();
        const bool get = r.method == "GET", post = r.method == "POST";
        if (r.path == "/v1/profiles") return get ? Reply{200, json()} : fail(405, TR("GET seulement", "GET only"));
        if (r.path == "/v1/profiles/export") {
            if (!get) return fail(405, TR("GET seulement", "GET only"));
            const std::size_t i = name.empty() ? npos : find(name);
            if (!name.empty() && i == npos) return fail(404, TR("profil introuvable", "profile not found"));
            return {200, "{\"name\":\"" + http::jsonEscape(i == npos ? std::string() : list[i].name) + "\",\"file\":\"" + http::jsonEscape(i == npos ? current(srcs, m, sb) : list[i].text) + "\"}"};
        }
        if (r.path != "/v1/profiles/save" && r.path != "/v1/profiles/load" && r.path != "/v1/profiles/delete" && r.path != "/v1/profiles/import") return fail(404, TR("inconnu", "unknown"));
        if (!post) return fail(405, TR("POST seulement", "POST only"));
        if (!okName(name)) return fail(400, TR("donne un nom au profil (64 caractères au plus)", "give the profile a name (64 characters max)"));
        const std::size_t i = find(name);
        if (r.path == "/v1/profiles/load") return use(name, srcs, token, m, sb, live) ? Reply{200, json()} : fail(404, TR("profil introuvable", "profile not found"));
        if (r.path == "/v1/profiles/delete") {
            if (i == npos) return fail(404, TR("profil introuvable", "profile not found"));
            const std::string gone = list[i].name; list.erase(list.begin() + static_cast<std::ptrdiff_t>(i)); if (active == gone) active.clear();
            if (hot) hot->profileRemoved(gone);
        } else {
            std::string body;
            if (r.path == "/v1/profiles/import") {
                if (r.body.empty() || r.body.size() > kImportBytes) return fail(400, TR("fichier manquant ou trop gros", "file missing or too large"));
                body = normalize(r.body);
                if (body.empty()) return fail(400, TR("ce fichier ne contient pas de réglages Soriq", "this file does not contain Soriq settings"));
                if (i != npos) return fail(409, TR("un profil porte déjà ce nom", "a profile already has this name"));
            } else body = current(srcs, m, sb);
            if (i == npos && list.size() >= kMax) return fail(400, TR("16 profils au plus : supprimes-en un", "16 profiles max: delete one first"));
            if (i == npos) list.push_back({name, body}); else list[i].text = body;
            if (r.path == "/v1/profiles/save") active = i == npos ? name : list[i].name;
        }
        if (!persist()) return fail(500, TR("impossible d'écrire le fichier des profils (dossier protégé ?)", "cannot write the profiles file (read-only folder?)"));
        return {200, json()};
    }
};

}  // namespace soriq::profiles
