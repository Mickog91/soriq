// Garde anti-boucle : un câble virtuel a deux bouts (« CABLE In » où le moteur écrit le stream, « CABLE Output » d'où les autres programmes lisent).
// Ajouter comme SOURCE le bout « sortie » du câble où part le stream renverrait le stream dans lui-même : écho qui s'emballe.
// Fonction pure, testée sous Linux. Même logique pour tous les câbles virtuels qui suivent la convention Input/Output (VB-Cable, Voicemeeter VAIO…).
#pragma once
#include <cctype>
#include <string>
#include <vector>

namespace soriq {

namespace detail {
struct SplitName { std::vector<std::string> words; std::string driver; bool hasIn = false, hasOut = false; };
inline SplitName splitName(const std::string& name) {
    SplitName r; std::string head = name;
    const size_t p = name.rfind('(');
    if (p != std::string::npos) {
        head = name.substr(0, p);
        for (size_t i = p + 1; i < name.size() && name[i] != ')'; ++i) r.driver += (char)std::tolower((unsigned char)name[i]);
    }
    std::string w;
    auto flush = [&] {
        if (w.empty()) return;
        bool digitsCh = w.size() > 2 && w.compare(w.size() - 2, 2, "ch") == 0 && w.find_first_not_of("0123456789", 0) == w.size() - 2;   // « 16ch »
        if (w == "in" || w == "input") r.hasIn = true;
        else if (w == "out" || w == "output") r.hasOut = true;
        else if (!digitsCh) r.words.push_back(w);
        w.clear();
    };
    for (unsigned char c : head) { if (std::isalnum(c)) w += (char)std::tolower(c); else flush(); }
    flush();
    return r;
}
}  // namespace detail

// vrai si `captureName` est le bout « sortie » du câble dont `streamName` est le bout « entrée »
inline bool isStreamLoopback(const std::string& streamName, const std::string& captureName) {
    const detail::SplitName s = detail::splitName(streamName), c = detail::splitName(captureName);
    if (!s.hasIn || !c.hasOut || s.hasOut || c.hasIn) return false;
    if (s.driver.empty() || s.driver != c.driver) return false;
    return !s.words.empty() && s.words == c.words;
}

// Le nom que les autres programmes (OBS, Discord) voient pour le bout « sortie » du câble où part le stream : « CABLE Input (VB-Audio Virtual Cable) » → « CABLE Output (VB-Audio Virtual Cable) ».
// Remplace le mot « In » ou « Input » (avant la parenthèse du pilote) par « Output ». Vide si le nom ne suit pas la convention Input/Output : la page dit alors « cherche le même câble côté entrées ».
inline std::string cableOtherEnd(const std::string& streamName) {
    const size_t paren = streamName.rfind('(');
    const size_t end = paren == std::string::npos ? streamName.size() : paren;
    size_t i = 0;
    while (i < end) {
        while (i < end && !std::isalnum((unsigned char)streamName[i])) ++i;
        const size_t b = i;
        while (i < end && std::isalnum((unsigned char)streamName[i])) ++i;
        if (i == b) break;
        std::string w; for (size_t k = b; k < i; ++k) w += (char)std::tolower((unsigned char)streamName[k]);
        if (w == "out" || w == "output") return "";                                  // c'est déjà le bout « sortie » : rien à convertir
        if (w == "in" || w == "input") {
            std::string head = streamName.substr(0, b) + "Output", tail = streamName.substr(i);
            // « CABLE In 16ch » : le câble 16 canaux s'écoute sous « CABLE Output » tout court
            size_t k = 0; while (k < tail.size() && tail[k] == ' ') ++k;
            size_t e = k; while (e < tail.size() && std::isdigit((unsigned char)tail[e])) ++e;
            if (e > k && e + 1 < tail.size() + 1 && tail.compare(e, 2, "ch") == 0 && (e + 2 == tail.size() || !std::isalnum((unsigned char)tail[e + 2]))) tail.erase(0, e + 2);
            return head + tail;
        }
    }
    return "";
}

}  // namespace soriq
