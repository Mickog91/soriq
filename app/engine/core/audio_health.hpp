// Santé des fils audio : pour chaque sortie (casque, stream), combien de temps prend un cycle, combien de fois Windows réveille le fil en retard,
// et quelle étape (lecture, voix, effets, plugins VST3, écho/réverb, limiteur...) est la plus lente. Portable : le temps est passé en argument.
//
// Le fil audio appelle begin() / mark() / end() : que des opérations atomiques sans verrou, sans allocation, sans écriture à l'écran.
// Un autre fil (le moniteur, une fois par seconde) appelle roll() puis lit snap().
#pragma once
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <string>

namespace soriq { namespace health {

enum Stage { kPull = 0, kTrackEq, kNoise, kVoice, kChain, kVst, kAmbience, kGain, kPads, kLimiter, kOut, kStageCount };
inline const char* stageId(int s) {
    static const char* n[kStageCount] = {"pull", "teq", "noise", "voice", "chain", "vst", "ambience", "gain", "pads", "limiter", "out"};
    return s >= 0 && s < kStageCount ? n[s] : "?";
}
inline const char* stageLabel(int s) {
    static const char* n[kStageCount] = {"lecture des sources", "égaliseur de piste", "anti-bruit (réseau de neurones)", "voix changée", "gate / égaliseur / compresseur", "plugins VST3", "écho + réverb", "gain", "pads", "limiteur", "envoi à la carte son"};
    return s >= 0 && s < kStageCount ? n[s] : "?";
}

class Bus {
public:
    static constexpr int kWindow = 10;   // « récent » = les 10 dernières secondes

    struct Snap {
        double periodMs = 0;
        unsigned long cycles = 0, slow = 0, over = 0, late = 0;   // cycles / calcul > moitié de la période / calcul > période (coupure certaine) / réveil en retard
        unsigned long lateHist[4] = {};                             // réveils en retard par taille : jusqu'à 2,5 / 4 / 8 périodes, au-delà
        unsigned long underruns = 0;                                // « trous » : la carte son a manqué de données (marge négative), un trou audible à chaque fois
        bool hasLead = false; double leadRecentMs = 0, leadMinMs = 0, worstDeficitMs = 0;   // marge : données déjà écrites mais pas encore jouées, au réveil (négatif = trou)
        double computeMaxMs = 0, computeRecentMs = 0, gapMaxMs = 0, gapRecentMs = 0;
        double stageRecentMs[kStageCount] = {};
        int worstStage = -1;                                        // étape la plus lente sur la fenêtre récente (-1 : rien mesuré)
        int lastOverStage = -1; double lastOverMs = 0;              // dernier cycle trop long : sa durée et l'étape coupable
    };

    // ───── fil audio ─────
    // `periodMs` : durée de sonore que ce cycle doit produire (images / fréquence) ; le cycle doit finir avant.
    void begin(double now, double periodMs) {
        t0_ = tMark_ = now; periodMs_ = periodMs; open_ = true;
        for (double& s : stageUs_) s = 0;
        periodShown_.store(periodMs, std::memory_order_relaxed);
        const double gap = prev_ > 0 ? now - prev_ : 0; prev_ = now;
        if (gap > 0 && gap < 0.25) {   // au-delà : le moteur dormait (aucun événement), ce n'est pas un retard
            const uint32_t us = toUs(gap);
            raiseMax(maxGap_, us); raiseMax(curGap_, us);
            const double ratio = gap * 1000.0 / periodMs;
            if (ratio > 1.5) { late_.fetch_add(1, std::memory_order_relaxed); lateHist_[ratio <= 2.5 ? 0 : ratio <= 4 ? 1 : ratio <= 8 ? 2 : 3].fetch_add(1, std::memory_order_relaxed); }
        }
    }
    // Appelé par le fil audio après une pause voulue (redémarrage de l'audio) : le prochain cycle ne compte pas l'écart comme un réveil en retard.
    void forgetPrev() { prev_ = 0; open_ = false; }
    void mark(int stage, double now) {
        if (!open_) return;
        if (stage >= 0 && stage < kStageCount) stageUs_[stage] += (now - tMark_) * 1e6;
        tMark_ = now;
    }
    void end(double now) {
        if (!open_) return;
        open_ = false;
        const double busyMs = (now - t0_) * 1000.0;
        cycles_.fetch_add(1, std::memory_order_relaxed);
        const uint32_t us = toUs(now - t0_);
        raiseMax(maxCompute_, us); raiseMax(curCompute_, us);
        for (int i = 0; i < kStageCount; ++i) raiseMax(curStage_[i], static_cast<uint32_t>(stageUs_[i] < 0 ? 0 : stageUs_[i]));
        if (busyMs > periodMs_ * 0.5) slow_.fetch_add(1, std::memory_order_relaxed);
        if (busyMs > periodMs_) {
            int w = 0; for (int i = 1; i < kStageCount; ++i) if (stageUs_[i] > stageUs_[w]) w = i;
            lastOverStage_.store(w, std::memory_order_relaxed); lastOverUs_.store(us, std::memory_order_relaxed);
            over_.fetch_add(1, std::memory_order_release);   // en dernier : le moniteur lit d'abord le compteur puis les détails
        }
    }

    // Marge de la sortie au réveil : images déjà écrites mais pas encore jouées, en ms (le fil casque la lit sur l'horloge de la carte son).
    // Négative = la carte a joué plus que ce qu'on lui avait donné = trou audible.
    void noteLead(double leadMs) {
        const double u = leadMs * 1000.0; const int32_t us = u < -2e9 ? -2000000000 : u > 2e9 ? 2000000000 : static_cast<int32_t>(u);
        hasLead_.store(true, std::memory_order_relaxed);
        raiseMin(minLead_, us); raiseMin(curLead_, us);
        if (leadMs < -0.5) { underruns_.fetch_add(1, std::memory_order_relaxed); raiseMax(worstDeficit_, static_cast<uint32_t>(-static_cast<int64_t>(us))); }
    }

    // ───── fil moniteur (une fois par seconde) ─────
    void roll() {
        ri_ = (ri_ + 1) % kWindow;
        ringCompute_[ri_] = curCompute_.exchange(0, std::memory_order_relaxed);
        ringGap_[ri_] = curGap_.exchange(0, std::memory_order_relaxed);
        uint32_t c = 0, g = 0;
        for (int k = 0; k < kWindow; ++k) { c = std::max(c, ringCompute_[k]); g = std::max(g, ringGap_[k]); }
        recentCompute_.store(c, std::memory_order_relaxed); recentGap_.store(g, std::memory_order_relaxed);
        ringLead_[ri_] = curLead_.exchange(INT32_MAX, std::memory_order_relaxed);
        int32_t ld = INT32_MAX; for (int k = 0; k < kWindow; ++k) ld = std::min(ld, ringLead_[k]);
        recentLead_.store(ld, std::memory_order_relaxed);
        for (int s = 0; s < kStageCount; ++s) {
            ringStage_[ri_][s] = curStage_[s].exchange(0, std::memory_order_relaxed);
            uint32_t m = 0; for (int k = 0; k < kWindow; ++k) m = std::max(m, ringStage_[k][s]);
            recentStage_[s].store(m, std::memory_order_relaxed);
        }
    }
    Snap snap() const {
        Snap o; o.periodMs = periodShown_.load(std::memory_order_relaxed);
        o.over = over_.load(std::memory_order_acquire);
        o.cycles = cycles_.load(std::memory_order_relaxed); o.slow = slow_.load(std::memory_order_relaxed); o.late = late_.load(std::memory_order_relaxed);
        o.computeMaxMs = maxCompute_.load(std::memory_order_relaxed) * 1e-3; o.computeRecentMs = recentCompute_.load(std::memory_order_relaxed) * 1e-3;
        o.gapMaxMs = maxGap_.load(std::memory_order_relaxed) * 1e-3; o.gapRecentMs = recentGap_.load(std::memory_order_relaxed) * 1e-3;
        uint32_t best = 0;
        for (int s = 0; s < kStageCount; ++s) { const uint32_t v = recentStage_[s].load(std::memory_order_relaxed); o.stageRecentMs[s] = v * 1e-3; if (v > best) { best = v; o.worstStage = s; } }
        for (int i = 0; i < 4; ++i) o.lateHist[i] = lateHist_[i].load(std::memory_order_relaxed);
        o.underruns = underruns_.load(std::memory_order_relaxed); o.hasLead = hasLead_.load(std::memory_order_relaxed);
        if (o.hasLead) { const int32_t r = recentLead_.load(std::memory_order_relaxed), m = minLead_.load(std::memory_order_relaxed);
            o.leadRecentMs = r == INT32_MAX ? 0 : r * 1e-3; o.leadMinMs = m == INT32_MAX ? 0 : m * 1e-3; o.worstDeficitMs = worstDeficit_.load(std::memory_order_relaxed) * 1e-3; }
        if (o.over > 0) { o.lastOverStage = static_cast<int>(lastOverStage_.load(std::memory_order_relaxed)); o.lastOverMs = lastOverUs_.load(std::memory_order_relaxed) * 1e-3; }
        return o;
    }
    // Remise à zéro des compteurs (bouton de la page) : ne touche pas aux mesures du fil audio en cours.
    void resetCounters() {
        cycles_ = 0; slow_ = 0; over_ = 0; late_ = 0; maxCompute_ = 0; maxGap_ = 0; underruns_ = 0; worstDeficit_ = 0; minLead_ = INT32_MAX;
        for (auto& h : lateHist_) h = 0;
        for (int k = 0; k < kWindow; ++k) { ringCompute_[k] = 0; ringGap_[k] = 0; ringLead_[k] = INT32_MAX; for (int s = 0; s < kStageCount; ++s) ringStage_[k][s] = 0; }
    }

private:
    static uint32_t toUs(double sec) { const double u = sec * 1e6; return u <= 0 ? 0u : u > 4e9 ? 4000000000u : static_cast<uint32_t>(u); }
    static void raiseMin(std::atomic<int32_t>& a, int32_t v) { int32_t p = a.load(std::memory_order_relaxed); while (v < p && !a.compare_exchange_weak(p, v, std::memory_order_relaxed)) {} }
    static void raiseMax(std::atomic<uint32_t>& a, uint32_t v) { uint32_t p = a.load(std::memory_order_relaxed); while (v > p && !a.compare_exchange_weak(p, v, std::memory_order_relaxed)) {} }

    // propres au fil audio
    double t0_ = 0, tMark_ = 0, prev_ = 0, periodMs_ = 0, stageUs_[kStageCount] = {}; bool open_ = false;
    // partagés
    std::atomic<unsigned long> cycles_{0}, slow_{0}, over_{0}, late_{0};
    std::atomic<uint32_t> maxCompute_{0}, maxGap_{0}, curCompute_{0}, curGap_{0}, curStage_[kStageCount] = {};
    std::atomic<uint32_t> recentCompute_{0}, recentGap_{0}, recentStage_[kStageCount] = {};
    std::atomic<uint32_t> lastOverUs_{0}; std::atomic<int> lastOverStage_{0};
    std::atomic<double> periodShown_{0};
    std::atomic<unsigned long> lateHist_[4] = {}, underruns_{0}; std::atomic<bool> hasLead_{false};
    std::atomic<int32_t> minLead_{INT32_MAX}, curLead_{INT32_MAX}, recentLead_{INT32_MAX}; std::atomic<uint32_t> worstDeficit_{0};
    // propres au moniteur
    uint32_t ringCompute_[kWindow] = {}, ringGap_[kWindow] = {}, ringStage_[kWindow][kStageCount] = {}; int32_t ringLead_[kWindow] = {INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX}; int ri_ = 0;
};

}}  // namespace soriq::health
