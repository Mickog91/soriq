// Popups de périphériques : quoi annoncer, avec quels mots. Portable et testé sous Linux ; la fenêtre et le dessin sont dans win/popup.hpp.
#pragma once
#include <algorithm>
#include <cctype>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "device_link.hpp"
#include "lang.hpp"

namespace soriq { namespace popup {

enum class Tone { Lost, Back, New };                 // rose, turquoise, violet
enum class Glyph { Mic, Head, Output, Plug };

struct Card {
    std::vector<std::string> ids;                    // ce que la carte concerne : une carte plus récente sur le même sujet la remplace
    Tone tone = Tone::Lost; Glyph glyph = Glyph::Plug;
    std::string title, name, tail;                   // affiché : titre, puis « nom. tail » (seul le nom est raccourci s'il est trop long)
};

struct Change { std::string role, name; };           // role : mic, head, stream, obs, vod, source

// « Microphone (2- Casque USB) » → « Casque USB » : le nom du matériel, sans le numéro de prise ajouté par Windows.
inline std::string shortName(const std::string& full) {
    std::string s = full;
    while (!s.empty() && s.back() == ' ') s.pop_back();
    if (s.empty() || s.back() != ')') return s;
    int depth = 0; std::size_t open = std::string::npos;
    for (std::size_t i = s.size(); i-- > 0;) {
        if (s[i] == ')') ++depth;
        else if (s[i] == '(' && --depth == 0) { open = i; break; }
    }
    if (open == std::string::npos) return s;
    std::string in = s.substr(open + 1, s.size() - open - 2);
    std::size_t k = 0; while (k < in.size() && std::isdigit(static_cast<unsigned char>(in[k]))) ++k;
    if (k > 0 && k + 1 < in.size() && in[k] == '-' && in[k + 1] == ' ') in = in.substr(k + 2);
    return in.empty() ? s : in;
}

inline Card changeCard(const Change& c, bool back) {
    Card k; k.ids = {c.role == "source" ? "source:" + c.name : c.role};
    k.tone = back ? Tone::Back : Tone::Lost; k.name = shortName(c.name);
    if (c.role == "mic") {
        k.glyph = Glyph::Mic;
        k.title = back ? TR("Micro reconnecté", "Mic reconnected") : TR("Micro débranché", "Mic unplugged");
        k.tail = back ? TR("Ta voix est de retour.", "Your voice is back.") : TR("Soriq reprend dès qu’il revient.", "Soriq picks it up when it’s back.");
    } else if (c.role == "head") {
        k.glyph = Glyph::Head;
        k.title = back ? TR("Casque reconnecté", "Headphones reconnected") : TR("Casque débranché", "Headphones unplugged");
        k.tail = back ? TR("Ton retour est revenu.", "Your monitoring is back.") : TR("Ton live continue.", "Your stream keeps going.");
    } else if (c.role == "vod") {
        k.glyph = Glyph::Output;
        k.title = back ? TR("Sortie VOD revenue", "VOD output back") : TR("Sortie VOD introuvable", "VOD output not found");
        k.tail = back ? TR("Le son repart.", "Sound is flowing again.") : TR("Ton live continue.", "Your stream keeps going.");
    } else if (c.role == "stream" || c.role == "obs") {
        k.glyph = Glyph::Output;
        const bool voc = c.role == "stream";
        if (back) k.title = voc ? TR("Sortie Vocal revenue", "Voice output back") : TR("Sortie Live revenue", "Live output back");
        else k.title = voc ? TR("Sortie Vocal introuvable", "Voice output not found") : TR("Sortie Live introuvable", "Live output not found");
        k.tail = back ? TR("Le son repart.", "Sound is flowing again.") : TR("Soriq la rouvre toute seule.", "Soriq reopens it for you.");
    } else {
        k.glyph = Glyph::Plug;
        k.title = back ? TR("Entrée reconnectée", "Input reconnected") : TR("Entrée débranchée", "Input unplugged");
        k.tail = back ? TR("La piste a repris.", "The track is back.") : TR("La piste t’attend.", "The track is waiting.");
    }
    return k;
}

// Les changements d'un même passage. Un casque USB emporte son micro : on fait alors une seule carte.
inline std::vector<Card> changeCards(const std::vector<Change>& changes, bool back) {
    std::vector<Card> out;
    const Change* mic = nullptr; const Change* head = nullptr;
    for (const auto& c : changes) { if (c.role == "mic") mic = &c; else if (c.role == "head") head = &c; }
    const bool both = mic && head && shortName(mic->name) == shortName(head->name);
    if (both) {
        Card k; k.ids = {"mic", "head"}; k.tone = back ? Tone::Back : Tone::Lost; k.glyph = Glyph::Head; k.name = shortName(head->name);
        k.title = back ? TR("Micro et casque reconnectés", "Mic and headphones back") : TR("Micro et casque débranchés", "Mic and headphones unplugged");
        k.tail = back ? TR("Tout est revenu.", "Everything is back.") : TR("Soriq les attend.", "Soriq is waiting.");
        out.push_back(k);
    }
    for (const auto& c : changes) if (!(both && (&c == mic || &c == head))) out.push_back(changeCard(c, back));
    return out;
}

inline Card arrivalCard(const std::string& name) {
    Card k; k.ids = {"new:" + name}; k.tone = Tone::New; k.name = name;
    const std::string low = plainDeviceName(name);
    auto has = [&](const char* w) { return low.find(w) != std::string::npos; };
    k.glyph = has("casque") || has("head") || has("ecouteur") ? Glyph::Head : has("micro") || has("mic ") ? Glyph::Mic : Glyph::Plug;
    k.title = TR("Nouveau périphérique", "New device");
    k.tail = TR("Clique pour le choisir.", "Click to choose it.");
    return k;
}

inline Card exampleCard(bool back) {
    Card k = changeCard({"mic", TR("Exemple", "Example")}, back);
    k.ids = {"exemple"};
    return k;
}

// Périphériques branchés pendant que Soriq tourne (ceux qu'il utilise déjà sont annoncés par leur reconnexion, pas ici).
class ArrivalWatch {
public:
    static constexpr double kSettle = 1.0;           // un périphérique doit rester là 1 s (et laisse à la reconnexion le temps de se faire)
    static constexpr double kFlap = 8.0;             // parti puis revenu en moins de 8 s : faux contact ou pilote qui redémarre, rien à dire
    // active : entrées et sorties actives ; mine : identifiants utilisés par Soriq ; returning : noms courts du matériel perdu ou qui revient.
    // quiet : on apprend sans annoncer (démarrage). Rend les noms courts à annoncer, un par matériel (un casque USB = une entrée + une sortie).
    std::vector<std::string> poll(const std::vector<EndpointId>& active, const std::set<std::string>& mine, const std::set<std::string>& returning, double now, bool quiet) {
        std::set<std::string> ids; for (const auto& e : active) ids.insert(e.id);
        if (first_) { first_ = false; prev_ = ids; return {}; }
        for (const auto& id : prev_) if (!ids.count(id)) { goneAt_[id] = now; pending_.erase(id); }
        for (const auto& e : active) {
            if (prev_.count(e.id) || quiet) continue;
            const auto g = goneAt_.find(e.id);
            if (g != goneAt_.end() && now - g->second < kFlap) continue;
            pending_[e.id] = now;
        }
        prev_ = ids;
        std::vector<std::string> out;
        for (const auto& e : active) {
            const auto p = pending_.find(e.id);
            if (p == pending_.end() || now - p->second < kSettle) continue;
            pending_.erase(p);
            const std::string n = shortName(e.name);
            if (mine.count(e.id) || returning.count(n) || std::find(out.begin(), out.end(), n) != out.end()) continue;
            const auto told = toldAt_.find(n);
            if (told != toldAt_.end() && now - told->second < kFlap) continue;      // l'autre moitié du même matériel, arrivée un peu après
            toldAt_[n] = now; out.push_back(n);
        }
        return out;
    }

private:
    bool first_ = true;
    std::set<std::string> prev_;
    std::map<std::string, double> goneAt_, pending_, toldAt_;
};

}} // namespace soriq::popup
