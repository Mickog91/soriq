// Une application, c'est souvent plusieurs processus (OBS et son processus de page web, Discord et ses aides, un jeu et son lanceur).
// Windows n'ouvre une session audio que dans celui qui joue : si on capte celui-là, on rate le son dès que l'appli en change.
// Ici, sans rien de Windows (testé sous Linux) : retrouver le processus « racine » d'une appli, dont l'arbre contient tous les autres.
//  - on remonte d'un parent à l'autre tant que le parent est bien « la même appli » : même programme, ou un programme rangé dans le même dossier d'installation ;
//  - on ne remonte jamais dans un lanceur ou un processus système (Explorateur, Steam, console...), sinon on capterait tout ce qu'ils lancent ;
//  - un numéro de processus peut être réutilisé : le parent doit être plus ancien que l'enfant, sinon ce n'est pas lui.
#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace soriq::apptree {

struct Proc { uint32_t pid = 0, parent = 0; std::string exe, dir; uint64_t created = 0; };   // exe et dir en minuscules, dir sans « \ » final ; created : 0 = inconnu (processus protégé)
using Getter = std::function<const Proc*(uint32_t pid)>;                                        // nul si le processus n'existe pas (ou plus)

inline std::vector<std::string> splitPath(const std::string& d) {
    std::vector<std::string> v; std::string cur;
    for (char c : d) { if (c == '\\' || c == '/') { if (!cur.empty()) v.push_back(cur); cur.clear(); } else cur += c; }
    if (!cur.empty()) v.push_back(cur);
    return v;
}
// Programmes dans lesquels on ne remonte jamais : ils lancent d'autres applis sans en faire partie.
inline bool isLauncher(const std::string& exe) {
    static const char* const k[] = {"explorer.exe", "cmd.exe", "powershell.exe", "pwsh.exe", "conhost.exe", "windowsterminal.exe", "wt.exe", "services.exe", "svchost.exe", "wininit.exe",
                                    "winlogon.exe", "sihost.exe", "runtimebroker.exe", "taskhostw.exe", "userinit.exe", "csrss.exe", "smss.exe", "dllhost.exe", "system", "soriq.exe", "soriq_engine.exe",
                                    "steam.exe", "epicgameslauncher.exe", "galaxyclient.exe", "battle.net.exe", "eadesktop.exe", "ealauncher.exe", "upc.exe", "ubisoftconnect.exe", "xboxpcapp.exe", "gamingservices.exe"};
    for (const char* x : k) if (exe == x) return true;
    return false;
}
// Le dossier commun est-il un vrai dossier d'application ? Pas un dossier de base (Program Files, AppData\Local, Windows...) ni l'un de leurs parents, et pas la racine d'un disque.
inline bool isAppFolder(const std::vector<std::string>& common, const std::vector<std::string>& bases) {
    if (common.size() < 3) return false;                                                        // « c: », puis au moins deux niveaux : c:\jeux\truc
    for (const std::string& b : bases) {
        const std::vector<std::string> bp = splitPath(b);
        if (bp.empty() || common.size() > bp.size()) continue;                                  // plus profond que la base : on regarde la suivante
        bool prefix = true; for (size_t i = 0; i < common.size(); ++i) if (common[i] != bp[i]) { prefix = false; break; }
        if (prefix) return false;                                                               // égal à une base ou l'un de ses parents
    }
    return true;
}
inline std::vector<std::string> commonDir(const std::string& a, const std::string& b) {
    const std::vector<std::string> x = splitPath(a), y = splitPath(b); std::vector<std::string> out;
    for (size_t i = 0; i < x.size() && i < y.size() && x[i] == y[i]; ++i) out.push_back(x[i]);
    return out;
}
// Le parent est-il la même appli que l'enfant ?
inline bool sameApp(const Proc& child, const Proc& parent, const std::vector<std::string>& bases) {
    if (parent.exe.empty() || isLauncher(parent.exe) || isLauncher(child.exe)) return false;
    if (!parent.created || !child.created || parent.created > child.created) return false;      // numéro réutilisé, ou processus qu'on ne peut pas inspecter : on s'arrête là
    if (parent.exe == child.exe) return true;
    return !parent.dir.empty() && !child.dir.empty() && isAppFolder(commonDir(parent.dir, child.dir), bases);
}
// Processus racine de l'appli à laquelle appartient pid (pid lui-même s'il est déjà la racine ou s'il est inconnu).
inline uint32_t appRoot(uint32_t pid, const Getter& get, const std::vector<std::string>& bases) {
    const Proc* cur = get(pid); if (!cur) return pid;
    uint32_t root = pid;
    for (int step = 0; step < 32; ++step) {
        if (!cur->parent || cur->parent == cur->pid) break;
        const Proc* par = get(cur->parent);
        if (!par || !sameApp(*cur, *par, bases)) break;
        root = par->pid; cur = par;
    }
    return root;
}
// pid est-il la racine ou l'un de ses descendants ? (sans condition « même appli » : tout l'arbre, comme la capture de Windows)
inline bool inTree(uint32_t pid, uint32_t root, const Getter& get) {
    const Proc* cur = get(pid);
    for (int step = 0; cur && step < 64; ++step) {
        if (cur->pid == root) return true;
        if (!cur->parent || cur->parent == cur->pid) return false;
        const Proc* par = get(cur->parent);
        if (!par || (par->created && cur->created && par->created > cur->created)) return false;
        cur = par;
    }
    return false;
}

}  // namespace soriq::apptree
