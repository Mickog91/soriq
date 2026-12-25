// Repère « Écoute » : décide quels effets le casque entend.
// Règle produit : le chemin casque n'est jamais retardé ; les effets lents passent après le repère.
#pragma once
#include <cstddef>
#include <vector>

namespace soriq {

struct FxSlot {
    int  latencySamples = 0;   // latence déclarée par l'effet
    bool bypass = false;
    bool monitorOnly = false;  // effet de confort entendu seulement dans le casque
};

struct MarkerResult {
    std::size_t index = 0;               // les emplacements d'index < index sont entendus
    long        heardLatencySamples = 0; // retard ajouté dans le casque par les effets entendus
    std::vector<std::size_t> notHeard;   // effets actifs que le stream reçoit mais pas le casque
    bool overBudget = false;             // en mode manuel : les effets entendus dépassent une période
};

// Seuil par défaut : une demi-période. Un effet plus lent que ça n'est pas « rapide ».
inline long slowThresholdSamples(int periodFrames) { return periodFrames / 2; }

inline MarkerResult computeHeard(const std::vector<FxSlot>& slots, std::size_t index, int periodFrames) {
    MarkerResult r;
    r.index = index > slots.size() ? slots.size() : index;
    for (std::size_t i = 0; i < slots.size(); ++i) {
        const FxSlot& s = slots[i];
        if (s.bypass) continue;
        if (i < r.index) {
            r.heardLatencySamples += s.latencySamples;
        } else if (!s.monitorOnly) {
            r.notHeard.push_back(i);
        }
    }
    r.overBudget = r.heardLatencySamples > periodFrames;
    return r;
}

// Placement automatique : juste avant le premier effet actif plus lent que le seuil.
inline MarkerResult autoMarker(const std::vector<FxSlot>& slots, int periodFrames) {
    const long thr = slowThresholdSamples(periodFrames);
    std::size_t idx = slots.size();
    for (std::size_t i = 0; i < slots.size(); ++i) {
        if (!slots[i].bypass && slots[i].latencySamples > thr) { idx = i; break; }
    }
    return computeHeard(slots, idx, periodFrames);
}

}  // namespace soriq
