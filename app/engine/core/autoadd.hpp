// Ajout automatique des applications qui se mettent à jouer du son.
// La politique est ici, sans rien de Windows : le moteur lui donne, une fois par seconde, la liste des applications (avec « joue du son »)
// et celle des sources déjà ajoutées ; elle répond quelle application ajouter (une seule par passage) et, si l'application a été relancée
// (nouveau numéro de processus), quelle ancienne source morte retirer d'abord (ses réglages sont retrouvés par le nom du programme).
// Portable, testé sous Linux.
#pragma once
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "api.hpp"

namespace soriq::autoadd {

struct AliveApp { std::string key, exe; bool procAlive = true; };   // une source application déjà ajoutée ; exe en minuscules ; procAlive faux = le programme s'est arrêté
struct Action { std::string key, exe, replaceKey; };               // replaceKey non vide : retirer d'abord la source morte de cette clé

// Programmes qu'on n'ajoute jamais tout seul : logiciels de stream (leur son renvoyé dans le stream ferait une boucle), mixeurs, services Windows.
// Tu peux toujours en ajouter un à la main.
inline bool excluded(const std::string& exeLower) {
    static const char* const k[] = {"audiodg.exe", "svchost.exe", "soriq_engine.exe", "obs64.exe", "obs32.exe", "obs.exe", "streamlabs desktop.exe", "streamlabs obs.exe",
                                    "tiktok live studio.exe", "twitch studio.exe", "voicemeeter.exe", "voicemeeterpro.exe", "voicemeeter8.exe", "voicemeeter8x64.exe", "ulanzistudio.exe"};
    for (const char* x : k) if (exeLower == x) return true;
    return false;
}

class Policy {
public:
    static constexpr int kStreak = 2;               // passages de suite « joue du son » avant d'ajouter : un « ding » de notification ne suffit pas
    static constexpr uint64_t kCooldown = 30;       // passages d'attente après un échec d'ajout pour ce processus
    static constexpr int kForget = 5;               // passages de suite sans aucune session audio du programme avant d'oublier « retirée à la main »
    static constexpr size_t kMaxPerRun = 16;        // ajouts automatiques depuis le lancement : les numéros de piste ne sont jamais réutilisés, une appli qui clignote ne doit pas les épuiser

    // Un passage. st.on faux : rien n'est ajouté (mais on suit quand même l'activité, pour que l'allumage soit immédiat).
    std::vector<Action> poll(api::AutoAdd& st, const std::vector<api::Candidate>& apps, const std::vector<AliveApp>& alive) {
        ++tick_;
        std::map<std::string, int> next;
        for (const api::Candidate& c : apps) if (c.active) { auto it = streak_.find(c.key); next[c.key] = (it == streak_.end() ? 0 : it->second) + 1; }
        streak_ = next;
        for (auto it = cool_.begin(); it != cool_.end();) it = it->second <= tick_ ? cool_.erase(it) : std::next(it);
        // « Retirée à la main » vaut pour CETTE vie du programme : quand il a disparu de la liste des sessions audio (fermé) pendant kForget passages de suite,
        // on l'oublie, et la prochaine fois qu'il joue du son il revient tout seul. Sans ça, une appli retirée un jour restait exclue pour toujours (réglages sauvegardés).
        for (auto it = st.ignored.begin(); it != st.ignored.end();) {
            bool seen = false; for (const api::Candidate& c : apps) if (api::lowerAscii(c.name) == *it) { seen = true; break; }
            int& n = absent_[*it]; n = seen ? 0 : n + 1;
            if (n >= kForget) { absent_.erase(*it); noticed_.erase(*it); it = st.ignored.erase(it); } else ++it;
        }
        for (auto it = absent_.begin(); it != absent_.end();) it = st.ignored.count(it->first) ? std::next(it) : absent_.erase(it);
        if (!st.on) return {};
        if (count_ >= kMaxPerRun) { st.limit = true; return {}; }
        for (const api::Candidate& c : apps) {
            if (c.added || !c.active || next[c.key] < kStreak || cool_.count(c.key)) continue;
            const std::string exe = api::lowerAscii(c.name);
            if (excluded(exe)) continue;
            if (st.ignored.count(exe)) { if (noticed_.insert(exe).second) notices_.push_back(exe); continue; }   // joue du son mais tu l'avais retirée : on le dit une fois dans la console
            std::string replace; bool blocked = false;
            for (const AliveApp& a : alive) if (a.exe == exe) { if (a.procAlive) { blocked = true; break; } replace = a.key; }
            if (blocked) continue;
            return {Action{c.key, exe, replace}};
        }
        return {};
    }
    // programmes qui jouent du son mais sont ignorés parce que retirés à la main (une fois chacun), pour que le moteur l'écrive dans sa console
    std::vector<std::string> takeNotices() { std::vector<std::string> v; v.swap(notices_); return v; }
    void added() { ++count_; }                                   // le moteur dit : l'ajout a réussi
    void failed(const std::string& key) { cool_[key] = tick_ + kCooldown; }
    size_t autoAdded() const { return count_; }
private:
    uint64_t tick_ = 0; size_t count_ = 0;
    std::map<std::string, int> streak_;
    std::map<std::string, uint64_t> cool_;
    std::map<std::string, int> absent_;
    std::set<std::string> noticed_;
    std::vector<std::string> notices_;
};

}  // namespace soriq::autoadd
