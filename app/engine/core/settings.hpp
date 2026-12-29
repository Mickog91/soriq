// Sauvegarde des réglages : niveaux casque / stream, coupures, effets, noms changés, limiteur, pads du soundboard,
// et les périphériques ajoutés (rajoutés tout seuls au lancement suivant).
// Principe : le fichier ne contient que des « requêtes d'API » (les mêmes paramètres que la page envoie) ; au lancement on les
// rejoue par api::handle, donc elles passent par la MÊME validation que celles de la page (bornes, UTF-8, noms de paramètres).
// Un fichier abîmé ou modifié à la main ne peut donc rien faire que la page ne puisse déjà faire.
// Les réglages d'une source absente (clé USB débranchée, appli fermée) restent dans le fichier et reviennent quand elle revient.
// Portable, testé sous Linux.
#pragma once
#include <algorithm>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "api.hpp"

namespace soriq::settings {

inline std::string enc(const std::string& s) {
    static const char* hex = "0123456789ABCDEF"; std::string o;
    for (unsigned char c : s) { if (std::isalnum(c) || c == '.' || c == '_' || c == '-' || c == '~') o += (char)c; else { o += '%'; o += hex[c >> 4]; o += hex[c & 15]; } }
    return o;
}
inline std::string dec(const std::string& s) { return http::urlDecode(s); }
inline std::map<std::string, std::string> parseQuery(const std::string& q) {
    std::map<std::string, std::string> m; size_t i = 0;
    while (i <= q.size()) {
        size_t e = q.find('&', i); if (e == std::string::npos) e = q.size();
        const std::string kv = q.substr(i, e - i); const size_t eq = kv.find('=');
        if (!kv.empty() && eq != std::string::npos && eq > 0) m[dec(kv.substr(0, eq))] = dec(kv.substr(eq + 1));
        i = e + 1;
    }
    return m;
}

struct Entry {
    std::string key;                 // « kind|nom d'origine » (« device|identifiant Windows » pour un périphérique)
    bool active = true;              // périphérique : à rajouter au lancement ; faux après « Retirer »
    std::string kind, devKey, name;  // name : nom choisi par l'utilisateur (vide si jamais renommée)
    std::string sends, fx, teq;      // chaînes de requête (teq : égaliseur de piste, vide si la source n'en a pas)
};

inline std::string keyOf(const api::Source& s) { return s.kind + "|" + (s.kind == "device" ? s.key : (s.origName.empty() ? s.name : s.origName)); }

inline Entry entryOf(api::Source& s) {
    Entry e; e.key = keyOf(s); e.kind = s.kind; e.devKey = s.key; if (!s.origName.empty()) e.name = s.name;
    e.sends = "head_db=" + api::num(s.sends->headDb.load()) + "&stream_db=" + api::num(s.sends->streamDb.load()) +
              "&head_mute=" + (s.sends->headMute.load() ? "1" : "0") + "&stream_mute=" + (s.sends->streamMute.load() ? "1" : "0") + "&to_stream=" + (s.sends->toStream.load() ? "1" : "0") + "&to_obs=" + (s.sends->toObs.load() ? "1" : "0") + "&to_vod=" + (s.sends->toVod.load() ? "1" : "0") + "&duck=" + (s.sends->duck.load() ? "1" : "0");
    if (s.fx) {
        for (const auto& n : api::fxNums(*s.fx)) e.fx += std::string(e.fx.empty() ? "" : "&") + n.name + "=" + api::num(n.v->load());
        for (const auto& b : api::fxBools(*s.fx)) e.fx += std::string("&") + b.name + "=" + (b.v->load() ? "1" : "0");
        const int m = s.fx->marker.load(); e.fx += "&fx_marker=" + (m >= 0 ? std::to_string(m) : std::string("auto"));
    }
    if (s.teq) {
        for (const auto& b : api::teqBools(*s.teq)) e.teq += std::string(e.teq.empty() ? "" : "&") + b.name + "=" + (b.v->load() ? "1" : "0");
        for (const auto& n : api::teqNums(*s.teq)) e.teq += std::string("&") + n.name + "=" + api::num(n.v->load());
    }
    return e;
}

class Store {
public:
    std::string master;                                         // « limiter_on=1&limiter_ceiling_db=-1.000 »
    std::vector<std::pair<std::string, std::string>> pads;      // nom du pad → requête
    std::vector<Entry> entries;
    bool autoOn = false;                                        // ajout automatique des applications qui jouent du son
    std::vector<std::string> autoIgnored;                       // programmes retirés à la main (noms d'exécutable en minuscules)
    std::set<std::string> open;                                 // applications qui étaient sur le mixeur à la dernière sauvegarde (clés « app|programme.exe ») : « revenir là où on s'est arrêté »
    mutable std::set<std::string> waiting;                      // parmi elles, celles dont l'application n'est pas encore revenue : affichées « en attente », rajoutées dès que l'application a une session audio
    mutable std::set<std::string> teqDone;                      // pistes dont l'égaliseur « comme avant » a déjà été proposé : on ne le remet plus jamais par-dessus un choix

    void capture(std::vector<api::Source>& srcs, MasterParams* m, Soundboard* sb) {
        if (m) master = std::string("limiter_on=") + (m->limiterOn.load() ? "1" : "0") + "&limiter_ceiling_db=" + api::num(m->ceilingDb.load()) + "&out_head_db=" + api::num(m->outHeadDb.load()) + "&out_stream_db=" + api::num(m->outStreamDb.load()) + "&out_obs_db=" + api::num(m->outObsDb.load()) + "&head_bass_on=" + (m->head.bassOn.load() ? "1" : "0") + "&head_bass_db=" + api::num(m->head.bassDb.load()) + "&head_bass_hz=" + api::num(m->head.bassHz.load()) + "&head_level_on=" + (m->head.levelOn.load() ? "1" : "0") + "&head_level_pct=" + api::num(m->head.levelPct.load()) + "&duck_on=" + (m->duck.on.load() ? "1" : "0") + "&duck_head=" + (m->duck.head.load() ? "1" : "0") + "&duck_db=" + api::num(m->duck.db.load()) + "&duck_threshold_db=" + api::num(m->duck.thresholdDb.load()) + "&duck_release_ms=" + api::num(m->duck.releaseMs.load());
        if (sb) {                                                // seuls les pads présents comptent : un pad retiré ou renommé ne laisse pas de réglage orphelin
            std::vector<std::pair<std::string, std::string>> live;
            for (size_t i = 0; i < sb->size(); ++i) {
                if (!sb->has(i)) continue;
                const Pad& p = sb->pad(i);
                const std::string q = "gain_db=" + api::num(p.gainDb.load()) + "&to_head=" + (p.toHead.load() ? "1" : "0") + "&to_stream=" + (p.toStream.load() ? "1" : "0") + "&to_obs=" + (p.toObs.load() ? "1" : "0") + "&loop=" + (p.loop.load() ? "1" : "0");
                live.push_back({sb->nameOf(i), q});
            }
            pads = std::move(live);
        }
        std::set<std::string> present, presentApps;
        for (auto& s : srcs) {
            if (!s.sends) continue;
            const bool gone = s.removed && s.removed();
            Entry e = entryOf(s);
            if (gone) { for (auto& old : entries) if (old.key == e.key && !present.count(e.key)) old.active = false; continue; }   // « Retirer » : on garde les réglages, on ne la rajoute plus
            present.insert(e.key); e.active = true; if (e.kind == "app") presentApps.insert(e.key);
            bool done = false; for (auto& old : entries) if (old.key == e.key) { old = e; done = true; break; }
            if (!done) entries.push_back(e);
        }
        for (const std::string& k : presentApps) { const std::string l = api::lowerAscii(k); for (auto it = waiting.begin(); it != waiting.end();) it = api::lowerAscii(*it) == l ? waiting.erase(it) : std::next(it); }   // revenue : n'attend plus (majuscules du nom sans importance)
        open = presentApps; for (const std::string& k : waiting) open.insert(k);   // ce qui est sur le mixeur + ce qui attend encore ; une piste retirée à la main n'y est plus
        while (entries.size() > kMaxEntries) {                                  // le fichier ne grossit pas sans fin : on oublie d'abord les plus anciennes absentes
            auto it = std::find_if(entries.begin(), entries.end(), [&](const Entry& e) { return !present.count(e.key); });
            if (it == entries.end()) break;
            entries.erase(it);
        }
    }

    std::string text() const {
        std::string t = "SORIQ-REGLAGES 1\n";
        if (!master.empty()) t += "master\t" + master + "\n";
        if (autoOn) t += "auto\t1\n";
        for (const std::string& x : autoIgnored) t += "autoignore\t" + enc(x) + "\n";
        for (const std::string& x : teqDone) t += "teqdone\t" + enc(x) + "\n";
        for (const std::string& x : open) t += "open\t" + enc(x) + "\n";
        for (const auto& p : pads) t += "pad\t" + enc(p.first) + "\t" + p.second + "\n";
        for (const Entry& e : entries) t += std::string("src\t") + (e.active ? "1" : "0") + "\t" + enc(e.key) + "\t" + enc(e.kind) + "\t" + enc(e.devKey) + "\t" + enc(e.name) + "\t" + e.sends + "\t" + e.fx + "\t" + e.teq + "\n";
        return t;
    }

    // Tolérant : une ligne illisible est ignorée, jamais une raison de refuser le lancement.
    static Store parse(const std::string& text) {
        Store st; if (text.size() > kMaxBytes) return st;
        static const std::string hNew = "SORIQ-REGLAGES 1\n", hOld = "KANALO-REGLAGES 1\n";   // hOld : fichier d'une version installée sous le premier nom de travail
        size_t i;
        if (text.compare(0, hNew.size(), hNew) == 0) i = hNew.size();
        else if (text.compare(0, hOld.size(), hOld) == 0) i = hOld.size();
        else return st;
        while (i < text.size() && st.entries.size() < kMaxEntries * 2) {
            size_t e = text.find('\n', i); if (e == std::string::npos) e = text.size();
            std::vector<std::string> f; size_t a = i;
            while (true) { const size_t t = text.find('\t', a); if (t == std::string::npos || t >= e) { f.push_back(text.substr(a, e - a)); break; } f.push_back(text.substr(a, t - a)); a = t + 1; }
            i = e + 1;
            auto sane = [](const std::string& q) { return q.size() <= 4096 && q.find_first_of("\r\n\t") == std::string::npos; };
            if (f[0] == "master" && f.size() == 2 && sane(f[1])) st.master = f[1];
            else if (f[0] == "auto" && f.size() == 2 && (f[1] == "1" || f[1] == "0")) st.autoOn = f[1] == "1";
            else if (f[0] == "autoignore" && f.size() == 2 && st.autoIgnored.size() < api::AutoAdd::kMaxIgnored) { const std::string x = dec(f[1]); if (!x.empty() && api::validName(x) && x == api::lowerAscii(x)) st.autoIgnored.push_back(x); }
            else if (f[0] == "open" && f.size() == 2 && st.open.size() < kMaxEntries) { const std::string x = dec(f[1]); if (x.size() > 4 && x.size() <= 300 && x.compare(0, 4, "app|") == 0 && x.find_first_of("\r\n\t") == std::string::npos) st.open.insert(x); }
            else if (f[0] == "teqdone" && f.size() == 2 && st.teqDone.size() < kMaxEntries * 2) { const std::string x = dec(f[1]); if (!x.empty() && x.size() <= 300) st.teqDone.insert(x); }
            else if (f[0] == "pad" && f.size() == 3 && sane(f[2]) && st.pads.size() < 64) st.pads.push_back({dec(f[1]), f[2]});
            else if (f[0] == "src" && (f.size() == 8 || f.size() == 9) && (f[1] == "0" || f[1] == "1") && sane(f[6]) && sane(f[7]) && (f.size() == 8 || sane(f[8]))) {
                Entry en; en.active = f[1] == "1"; en.key = dec(f[2]); en.kind = dec(f[3]); en.devKey = dec(f[4]); en.name = dec(f[5]); en.sends = f[6]; en.fx = f[7]; if (f.size() == 9) en.teq = f[8];
                if ((en.kind == "mic" || en.kind == "test" || en.kind == "device" || en.kind == "app") && !en.key.empty() && en.key.size() <= 300 && en.devKey.size() <= 300) st.entries.push_back(en);
            }
        }
        return st;
    }

    // Périphériques à rajouter au lancement (kind, identifiant Windows, nom choisi).
    std::vector<const Entry*> devicesToRestore() const {
        std::vector<const Entry*> v; for (const Entry& e : entries) if (e.kind == "device" && e.active && !e.devKey.empty()) v.push_back(&e); return v;
    }

    // Ajout automatique : le moteur recopie l'état avant d'enregistrer, et le relit au lancement.
    void captureAuto(const api::AutoAdd& a) { autoOn = a.on; autoIgnored.assign(a.ignored.begin(), a.ignored.end()); }
    void applyAuto(api::AutoAdd& a) const { a.on = autoOn; a.ignored.clear(); for (const std::string& x : autoIgnored) a.ignored.insert(x); }

    static int post(std::vector<api::Source>& srcs, const std::string& token, MasterParams* m, Soundboard* sb, const std::string& path, const std::string& query) {
        http::Request r; r.ok = true; r.method = "POST"; r.path = path; r.query = parseQuery(query); r.headers["x-soriq-token"] = token;
        return api::handle(r, srcs, token, 0, 0, m, sb).status;      // sans verrou : l'appelant tient déjà celui des sources s'il le faut
    }
    // Réapplique ce qui est sauvegardé pour la source n° id (retrouvée par sa clé). Faux s'il n'y a rien pour elle.
    bool applyTo(size_t id, std::vector<api::Source>& srcs, const std::string& token, MasterParams* m = nullptr, Soundboard* sb = nullptr) const {
        if (id >= srcs.size() || !srcs[id].sends) return false;
        const std::string k = keyOf(srcs[id]);
        bool found = false;
        for (const Entry& e : entries) if (e.key == k) {
            const std::string base = "/v1/sources/" + std::to_string(id);
            if (!e.name.empty()) post(srcs, token, m, sb, base + "/rename", "name=" + enc(e.name));
            post(srcs, token, m, sb, base + "/sends", e.sends);
            if (srcs[id].fx && !e.fx.empty()) post(srcs, token, m, sb, base + "/fx", e.fx);
            if (srcs[id].teq && !e.teq.empty()) post(srcs, token, m, sb, base + "/teq", e.teq);
            found = true; break;
        }
        applyTeqDefaultOnce(id, srcs);
        return found;
    }
    // Égaliseur « comme avant » : une seule fois par piste, et seulement si elle est encore éteinte et à plat (jamais par-dessus un réglage choisi).
    void applyTeqDefaultOnce(size_t id, std::vector<api::Source>& srcs) const {
        if (id >= srcs.size() || !srcs[id].teq) return;
        const std::string k = keyOf(srcs[id]);
        if (teqDone.count(k)) return;
        const TeqDefault d = teqDefaultFor(srcs[id].kind, srcs[id].origName.empty() ? srcs[id].name : srcs[id].origName);
        if (d == TeqDefault::None) return;                       // périphérique ou appli de discussion : on ne la marque pas, rien n'a été proposé
        if (teqIsPlain(*srcs[id].teq)) teqApplyDefault(*srcs[id].teq, d);
        if (teqDone.size() < kMaxEntries * 2) teqDone.insert(k);
    }
    // Au lancement : les applications qui étaient sur le mixeur attendent d'être rouvertes.
    void beginWaiting() {
        if (open.empty()) for (const Entry& e : entries) if (e.kind == "app" && e.active) open.insert(e.key);   // fichier d'avant cette fonction : on reprend les applications qui étaient actives
        waiting = open;
    }
    std::vector<std::string> waitingKeys() const { return std::vector<std::string>(waiting.begin(), waiting.end()); }
    static std::string exeOf(const std::string& key) { return key.size() > 4 ? key.substr(4) : std::string(); }
    // L'application est revenue (même nom de programme, sans tenir compte des majuscules) : elle n'attend plus. Faux si rien n'attendait.
    bool resolve(const std::string& exe) const { const std::string l = api::lowerAscii(exe); for (auto it = waiting.begin(); it != waiting.end(); ++it) if (api::lowerAscii(exeOf(*it)) == l) { waiting.erase(it); return true; } return false; }
    bool hasWaiting(const std::string& exe) const { const std::string l = api::lowerAscii(exe); for (const std::string& k : waiting) if (api::lowerAscii(exeOf(k)) == l) return true; return false; }
    std::vector<std::string> waitingNames() const { std::vector<std::string> v; for (const std::string& k : waiting) v.push_back(exeOf(k)); return v; }
    bool forgetByName(const std::string& exe) { const std::string l = api::lowerAscii(exe); for (const std::string& k : waiting) if (api::lowerAscii(exeOf(k)) == l) { const std::string kk = k; return forget(kk); } return false; }
    bool forget(const std::string& key) { const bool had = waiting.erase(key) > 0; open.erase(key); return had; }
    void applyMaster(std::vector<api::Source>& srcs, const std::string& token, MasterParams* m) const { if (m && !master.empty()) post(srcs, token, m, nullptr, "/v1/master", master); }
    void applyPads(std::vector<api::Source>& srcs, const std::string& token, Soundboard* sb) const {
        if (!sb) return;
        for (size_t i = 0; i < sb->size(); ++i) if (sb->has(i)) { const std::string nm = sb->nameOf(i); for (const auto& p : pads) if (p.first == nm) post(srcs, token, nullptr, sb, "/v1/pads/" + std::to_string(i) + "/settings", p.second); }
    }
    static constexpr size_t kMaxEntries = 128, kMaxBytes = 512 * 1024;
};

}  // namespace soriq::settings
