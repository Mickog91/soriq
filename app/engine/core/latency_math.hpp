// Calculs de latence du retour casque. Portable (aucune dépendance Windows).
#pragma once
#include <cstdint>

namespace soriq {

inline double framesToMs(double frames, double sampleRate) {
    return frames * 1000.0 / sampleRate;
}

enum class Grade { Ok, Warn, Bad };

// Seuils par défaut = cibles de conception (tokens.json : latency.ok-max-ms / warn-max-ms).
inline Grade gradeLatency(double ms, double okMaxMs = 6.0, double warnMaxMs = 10.0) {
    if (ms <= okMaxMs) return Grade::Ok;
    if (ms <= warnMaxMs) return Grade::Warn;
    return Grade::Bad;
}

// Budget d'un chemin micro -> casque. Tout en millisecondes.
struct PathBudget {
    double captureMs = 0;   // tampon de capture (une période)
    double renderMs = 0;    // tampon de sortie (une période)
    double deviceMs = 0;    // pilote + électronique (déclaré par Windows ou mesuré)
    double crossClockMs = 0;// tampon de rattrapage entre deux horloges (0 si un seul périphérique)
    double fxMs = 0;        // effets entendus dans le casque
    double totalMs() const { return captureMs + renderMs + deviceMs + crossClockMs + fxMs; }
};

}  // namespace soriq
