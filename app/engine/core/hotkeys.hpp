// Raccourcis clavier globaux : liste, validation et fichier. Aucune dépendance à Windows (testé sous Linux) ;
// l'enregistrement auprès de Windows est dans win/hotkeys.hpp.
// Fichier « soriq-raccourcis.txt » : une ligne par raccourci, « modificateurs <tab> touche <tab> nom de la touche <tab> action ».
#pragma once
#include <cstdlib>
#include <functional>
#include <mutex>
#include <string>
#include <vector>
#include "http_lite.hpp"
#include "lang.hpp"

namespace soriq::hotkeys {

enum : unsigned { kAlt = 1, kCtrl = 2, kShift = 4, kWin = 8 };   // mêmes valeurs que MOD_ALT, MOD_CONTROL, MOD_SHIFT, MOD_WIN

constexpr size_t kMax = 200;

struct Binding { std::string action; unsigned mods = 0, vk = 0; std::string key; bool ok = true; };   // ok faux : un autre programme a déjà la combinaison

// Les actions : « mic », « talk » et « hush » (tant que la touche est enfoncée), « voice », « preset:0..3 », « fx:<effet> »,
// « hold:preset:1..3 » et « hold:fx:reverb_on|echo_on » (l’effet dure tant que la touche est enfoncée), « profile:<nom> »,
// « track:<geste>:<nom de la piste> », « cut », « out:<geste> », « sounds », « pad:<nom du son> », « show », « audio ».
inline bool oneOf(const std::string& v, std::initializer_list<const char*> l) { for (const char* x : l) if (v == x) return true; return false; }
inline bool validName(const std::string& n) {
    if (n.empty() || n.size() > 260) return false;
    for (unsigned char c : n) if (c < 32) return false;
    return true;
}
inline bool validAction(const std::string& a) {
    if (oneOf(a, {"mic", "talk", "hush", "cut", "voice", "sounds", "show", "audio", "preset:0", "preset:1", "preset:2", "preset:3"})) return true;
    if (a.rfind("hold:", 0) == 0) return oneOf(a.substr(5), {"preset:1", "preset:2", "preset:3", "fx:reverb_on", "fx:echo_on"});
    if (a.rfind("profile:", 0) == 0) return validName(a.substr(8));
    if (a.rfind("fx:", 0) == 0) return oneOf(a.substr(3), {"nr_on", "gate_on", "eq_on", "comp_on", "reverb_on", "echo_on", "fx_monitor_on", "fx_voice_monitor_on"});
    if (a.rfind("out:", 0) == 0) return oneOf(a.substr(4), {"head_up", "head_down", "stream_up", "stream_down", "obs_up", "obs_down", "limiter", "bass", "level", "duck"});
    if (a.rfind("pad:", 0) == 0) return validName(a.substr(4));
    if (a.rfind("track:", 0) != 0) return false;
    const size_t p = a.find(':', 6);
    return p != std::string::npos && oneOf(a.substr(6, p - 6), {"smute", "hmute", "sup", "sdown", "hup", "hdown", "vocal", "live", "solo", "vod", "duck"}) && validName(a.substr(p + 1));
}
inline bool isHold(const std::string& a) { return a == "talk" || a == "hush" || a.rfind("hold:", 0) == 0; }
// Les volumes avancent tant qu'on garde la touche enfoncée ; les autres actions n'agissent qu'une fois par appui.
inline bool repeats(const std::string& a) {
    if (a.rfind("out:", 0) == 0) return a.size() > 7 && (a.compare(a.size() - 3, 3, "_up") == 0 || a.compare(a.size() - 5, 5, "_down") == 0);
    return a.rfind("track:sup:", 0) == 0 || a.rfind("track:sdown:", 0) == 0 || a.rfind("track:hup:", 0) == 0 || a.rfind("track:hdown:", 0) == 0;
}
// Sans Ctrl, Alt ni Windows, seules les touches de fonction et le pavé numérique : sinon on volerait une lettre à tout l'ordinateur.
inline bool safeAlone(unsigned vk) { return (vk >= 112 && vk <= 135) || (vk >= 96 && vk <= 111); }
inline std::string comboError(unsigned mods, unsigned vk) {
    const bool modifier = (vk >= 16 && vk <= 18) || vk == 91 || vk == 92 || (vk >= 160 && vk <= 165);
    if (vk < 8 || vk > 254 || mods > 15 || modifier) return TR("Cette touche ne peut pas servir de raccourci.", "This key cannot be used as a shortcut.");
    if (vk == 27) return TR("Échap sert à annuler.", "Esc is used to cancel.");
    if (!(mods & (kAlt | kCtrl | kWin)) && !safeAlone(vk)) return TR("Ajoute Ctrl ou Alt, ou choisis une touche F ou du pavé numérique.", "Add Ctrl or Alt, or pick an F key or a numpad key.");
    return std::string();
}
inline std::string cleanKeyName(const std::string& s) {
    std::string o; for (unsigned char c : s) if (c >= 32 && c != 127) o += static_cast<char>(c);
    if (o.size() > 24) o.resize(24);
    while (!o.empty() && (static_cast<unsigned char>(o.back()) & 0xC0) == 0x80) o.pop_back();            // coupe jamais au milieu d'un caractère
    if (!o.empty() && static_cast<unsigned char>(o.back()) >= 0xC0) o.pop_back();
    return o;
}

inline std::vector<Binding> parse(const std::string& text) {
    std::vector<Binding> out; size_t i = 0;
    while (i < text.size() && out.size() < kMax) {
        size_t e = text.find('\n', i); if (e == std::string::npos) e = text.size();
        std::string line = text.substr(i, e - i); i = e + 1;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const size_t a = line.find('\t'), b = a == std::string::npos ? a : line.find('\t', a + 1), c = b == std::string::npos ? b : line.find('\t', b + 1);
        if (c == std::string::npos) continue;
        Binding k; k.mods = static_cast<unsigned>(std::atoi(line.substr(0, a).c_str())); k.vk = static_cast<unsigned>(std::atoi(line.substr(a + 1, b - a - 1).c_str()));
        k.key = cleanKeyName(line.substr(b + 1, c - b - 1)); k.action = line.substr(c + 1);
        if (!validAction(k.action) || !comboError(k.mods, k.vk).empty()) continue;
        bool dup = false; for (const auto& o : out) if (o.action == k.action || (o.mods == k.mods && o.vk == k.vk)) dup = true;
        if (!dup) out.push_back(k);
    }
    return out;
}
inline std::string serialize(const std::vector<Binding>& v) {
    std::string s; for (const auto& k : v) s += std::to_string(k.mods) + "\t" + std::to_string(k.vk) + "\t" + k.key + "\t" + k.action + "\n";
    return s;
}

// La liste vivante. registrar : enregistre la liste auprès de Windows et met ok à jour ; save : écrit le fichier.
class Store {
public:
    std::function<void(std::vector<Binding>&)> registrar;
    std::function<bool(const std::string&)> save;
    std::function<void(bool)> capture;          // vrai : on relâche les raccourcis le temps de saisir une combinaison

    void load(const std::string& text) { std::lock_guard<std::mutex> g(mx_); list_ = parse(text); apply(); }
    std::vector<Binding> list() { std::lock_guard<std::mutex> g(mx_); return list_; }
    // vk nul : retirer. Renvoie « » ou le message d'erreur.
    std::string set(const std::string& action, unsigned mods, unsigned vk, const std::string& keyName) {
        std::lock_guard<std::mutex> g(mx_);
        if (!validAction(action)) return TR("Action inconnue.", "Unknown action.");
        std::vector<Binding> next; for (const auto& k : list_) if (k.action != action) next.push_back(k);
        if (vk != 0) {
            const std::string bad = comboError(mods, vk); if (!bad.empty()) return bad;
            for (const auto& k : next) if (k.mods == mods && k.vk == vk) return TR("Cette combinaison sert déjà à un autre raccourci de Soriq.", "This combination is already used by another Soriq shortcut.");
            if (next.size() >= kMax) return TR("Trop de raccourcis.", "Too many shortcuts.");
            next.push_back({action, mods, vk, cleanKeyName(keyName), true});
        }
        list_ = next; apply();
        if (save && !save(serialize(list_))) return TR("Le raccourci marche, mais il n'a pas pu être enregistré sur le disque.", "The shortcut works, but it could not be saved to disk.");
        return std::string();
    }
    void padRenamed(const std::string& from, const std::string& to) { std::lock_guard<std::mutex> g(mx_); if (edit("pad:" + from, "pad:" + to)) store(); }
    void padRemoved(const std::string& name) { std::lock_guard<std::mutex> g(mx_); if (edit("pad:" + name, std::string())) store(); }
    void trackRenamed(const std::string& from, const std::string& to) {
        std::lock_guard<std::mutex> g(mx_); bool changed = false;
        for (const char* op : {"smute", "hmute", "sup", "sdown", "hup", "hdown", "vocal", "live", "solo", "vod", "duck"})
            if (edit(std::string("track:") + op + ":" + from, std::string("track:") + op + ":" + to)) changed = true;
        if (changed) store();
    }
    void profileRemoved(const std::string& name) { std::lock_guard<std::mutex> g(mx_); if (edit("profile:" + name, std::string())) store(); }
    void setCapture(bool on) { if (capture) capture(on); }
    std::string json() {
        std::lock_guard<std::mutex> g(mx_); std::string b = "{\"items\":["; bool first = true;
        for (const auto& k : list_) { b += std::string(first ? "" : ",") + "{\"action\":\"" + http::jsonEscape(k.action) + "\",\"mods\":" + std::to_string(k.mods) + ",\"vk\":" + std::to_string(k.vk) + ",\"key\":\"" + http::jsonEscape(k.key) + "\",\"ok\":" + (k.ok ? "true" : "false") + "}"; first = false; }
        return b + "]}";
    }
private:
    void apply() { for (auto& k : list_) k.ok = true; if (registrar) registrar(list_); }
    void store() { apply(); if (save) save(serialize(list_)); }
    bool edit(const std::string& from, const std::string& to) {          // vrai si quelque chose a changé ; verrou déjà pris
        bool found = false; for (const auto& k : list_) if (k.action == from) found = true;
        if (!found || from == to) return false;
        std::vector<Binding> next;
        for (auto k : list_) {
            if (k.action == to) continue;                                   // un reste d'un ancien nom identique
            if (k.action == from) { if (to.empty() || !validAction(to)) continue; k.action = to; }
            next.push_back(k);
        }
        list_ = next; return true;
    }
    std::mutex mx_; std::vector<Binding> list_;
};

}  // namespace soriq::hotkeys
