// Reconnexion d'un périphérique audio débranché (micro, casque, sortie) : la décision, sans rien de Windows (testée sous Linux).
// Le moteur appelle poll() deux fois par seconde. Tant que le périphérique est là et que son flux répond, rien ne se passe.
// S'il disparaît (ou si Windows invalide son flux), il passe « perdu » ; quand il revient, on laisse Windows finir son installation,
// puis poll() demande une réouverture, avec des essais de plus en plus espacés si elle échoue (autre logiciel qui le tient, par exemple).
#pragma once
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <set>
#include <string>
#include <vector>

namespace soriq {

class LinkWatch {
public:
    static constexpr double kSettle = 0.6;      // délai entre le retour du périphérique et le premier essai (s)
    static constexpr double kFirstRetry = 0.5;  // puis 0,5 s, 1 s, 2 s, 4 s, 4 s…
    static constexpr double kMaxRetry = 4.0;

    bool lost() const { return lost_; }
    bool failedOnce() const { return failed_; }      // revenu, mais au moins une réouverture a échoué
    void markLost() { lost_ = true; failed_ = false; since_ = -1.0; delay_ = kFirstRetry; }
    // present : Windows le donne comme actif ; broken : son flux a signalé qu'il n'est plus valable. Rend vrai quand il faut tenter de le rouvrir.
    bool poll(bool present, bool broken, double now) {
        if (!lost_) { if (present && !broken) return false; markLost(); }
        if (!present) { since_ = -1.0; delay_ = kFirstRetry; failed_ = false; return false; }
        if (since_ < 0.0) { since_ = now; next_ = now + kSettle; }
        return now >= next_;
    }
    void reopened(bool ok, double now) {
        if (ok) { lost_ = false; failed_ = false; since_ = -1.0; return; }
        failed_ = true; next_ = now + delay_; delay_ = std::min(delay_ * 2.0, kMaxRetry);
    }

private:
    bool lost_ = false, failed_ = false;
    double since_ = -1.0, next_ = 0.0, delay_ = kFirstRetry;
};

struct EndpointId { std::string id, name; };

// « Microphone (2- USB Audio) » et « Microphone (USB Audio) » : Windows numérote quand on change de prise USB.
inline std::string plainDeviceName(const std::string& name) {
    std::string out; out.reserve(name.size());
    for (std::size_t i = 0; i < name.size(); ++i) {
        out += static_cast<char>(std::tolower(static_cast<unsigned char>(name[i])));
        if (name[i] != '(') continue;
        std::size_t k = i + 1;
        while (k < name.size() && std::isdigit(static_cast<unsigned char>(name[k]))) ++k;
        if (k > i + 1 && k + 1 < name.size() && name[k] == '-' && name[k + 1] == ' ') i = k + 1;
    }
    return out;
}

// Quel périphérique actif est celui qu'on a perdu ? D'abord le même identifiant. Sinon (rebranché sur une autre prise) un périphérique du même
// nom QUI N'ÉTAIT PAS LÀ avant la coupure (jamais un second micro identique déjà branché), et seulement s'il n'y en a qu'un. Rend -1 si aucun.
inline int findReturned(const std::string& id, const std::string& name, const std::set<std::string>& knownBefore, const std::vector<EndpointId>& active) {
    for (std::size_t i = 0; i < active.size(); ++i) if (active[i].id == id) return static_cast<int>(i);
    const std::string want = plainDeviceName(name);
    int found = -1;
    for (std::size_t i = 0; i < active.size(); ++i) {
        if (knownBefore.count(active[i].id) || plainDeviceName(active[i].name) != want) continue;
        if (found >= 0) return -1;
        found = static_cast<int>(i);
    }
    return found;
}

// Périphérique désigné par un réglage (nom complet, ou morceau du nom), sans identifiant : quand il n'était pas branché au lancement.
// Sans tenir compte du numéro de prise de Windows. Nom complet d'abord, sinon un morceau s'il ne désigne qu'un seul périphérique.
// Rend son rang, -1 si aucun, -2 si plusieurs.
inline int findConfigured(const std::string& wanted, const std::vector<EndpointId>& list) {
    auto lower = [](std::string s) { for (auto& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); return s; };
    if (wanted.empty()) return -1;
    const std::string exact = lower(wanted), plain = plainDeviceName(wanted);
    for (std::size_t i = 0; i < list.size(); ++i) if (lower(list[i].name) == exact) {
        for (std::size_t j = i + 1; j < list.size(); ++j) if (lower(list[j].name) == exact) return -2;
        return static_cast<int>(i);
    }
    for (int pass = 0; pass < 2; ++pass) {          // nom entier sans le numéro, puis un morceau
        int found = -1;
        for (std::size_t i = 0; i < list.size(); ++i) {
            const std::string n = plainDeviceName(list[i].name);
            if (pass == 0 ? n != plain : n.find(plain) == std::string::npos) continue;
            if (found >= 0) return -2;
            found = static_cast<int>(i);
        }
        if (found >= 0) return found;
    }
    return -1;
}

}  // namespace soriq
