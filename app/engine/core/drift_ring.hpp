// Rattrapage de dérive entre deux horloges audio (micro USB et casque sur deux périphériques).
// File circulaire mono-producteur / mono-consommateur + lecture à vitesse ajustée par un régulateur PI.
// Le remplissage est estimé en continu à partir des heures d'arrivée des blocs (filtre DLL), car le remplissage
// brut avance par sauts d'un bloc entier et ferait osciller un régulateur direct.
// Aucune allocation ni verrou dans read()/write() : utilisable dans un fil audio temps réel.
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <vector>

namespace soriq {

class RingBuffer {
public:
    explicit RingBuffer(std::size_t capacityFrames) : buf_(capacityFrames + 1), cap_(capacityFrames + 1) {}
    std::size_t available() const {
        const std::size_t w = w_.load(std::memory_order_acquire);
        const std::size_t r = r_.load(std::memory_order_acquire);
        return (w + cap_ - r) % cap_;
    }
    std::size_t write(const float* in, std::size_t n) {
        std::size_t w = w_.load(std::memory_order_relaxed);
        const std::size_t r = r_.load(std::memory_order_acquire);
        const std::size_t freeSpace = (r + cap_ - w - 1) % cap_;
        const std::size_t k = std::min(n, freeSpace);
        for (std::size_t i = 0; i < k; ++i) { buf_[w] = in[i]; w = (w + 1) % cap_; }
        w_.store(w, std::memory_order_release);
        return k;
    }
    std::size_t read(float* out, std::size_t n) {
        std::size_t r = r_.load(std::memory_order_relaxed);
        const std::size_t w = w_.load(std::memory_order_acquire);
        const std::size_t avail = (w + cap_ - r) % cap_;
        const std::size_t k = std::min(n, avail);
        for (std::size_t i = 0; i < k; ++i) { out[i] = buf_[r]; r = (r + 1) % cap_; }
        r_.store(r, std::memory_order_release);
        return k;
    }
    // Jette n images du côté lecture (rattrapage de retard). Réservé au consommateur.
    std::size_t skip(std::size_t n) {
        std::size_t r = r_.load(std::memory_order_relaxed);
        const std::size_t w = w_.load(std::memory_order_acquire);
        const std::size_t k = std::min(n, (w + cap_ - r) % cap_);
        r_.store((r + k) % cap_, std::memory_order_release);
        return k;
    }
private:
    std::vector<float> buf_;
    std::size_t cap_;
    std::atomic<std::size_t> w_{0}, r_{0};
};

// Estime en continu combien d'images le producteur a livrées à l'instant t (filtre DLL sur les heures de blocs).
// Les heures viennent de l'horloge de capture (QPC) : plus elles sont propres, plus la marge peut être petite.
class ProducerClock {
public:
    ProducerClock(double sampleRate, double blockFrames, double bandwidthHz = 0.2)
        : P_(blockFrames), nominal_(blockFrames / sampleRate) {
        const double w = 2.0 * 3.14159265358979323846 * bandwidthHz * nominal_;
        b_ = std::sqrt(2.0) * w;
        c_ = w * w;
    }
    // À appeler à chaque bloc écrit : tSeconds = heure d'arrivée du bloc, frames = taille du bloc.
    void onBlock(double tSeconds, double frames) {
        if (!started_) {
            t1_ = tSeconds + nominal_; e2_ = nominal_; t0_ = tSeconds;
            cumul_ = frames; started_ = true; return;
        }
        const double e = tSeconds - t1_;
        t0_ = t1_;
        t1_ += b_ * e + e2_;
        e2_ += c_ * e;
        cumul_ += frames;
    }
    // Images livrées à l'instant t, interpolées entre deux blocs.
    double producedAt(double t) const {
        if (!started_) return 0.0;
        return cumul_ + P_ * (t - t0_) / e2_ - P_;   // le bloc k est arrivé en t0 : cumul_ l'inclut déjà
    }
    double ratePerSecond() const { return started_ ? P_ / e2_ : 0.0; }
    // Total des images reçues du producteur (tous les blocs signalés, le dernier compris) : ce que la file a reçu depuis le début, à un bloc près des frames perdues par débordement.
    double delivered() const { return cumul_; }
    // Repart de zéro (le flux du producteur vient d'être rouvert) : à appeler quand le producteur ne tourne pas.
    void reset() { t0_ = t1_ = e2_ = cumul_ = 0.0; started_ = false; }
private:
    double P_, nominal_, b_ = 0, c_ = 0;
    double t0_ = 0, t1_ = 0, e2_ = 0, cumul_ = 0;
    bool started_ = false;
};

struct DriftStats {
    unsigned long underruns = 0;   // le consommateur a manqué de données
    unsigned long overruns = 0;    // le producteur a dû jeter des données (écrit par l'appelant)
    double minLeft = 1e300, maxLeft = -1e300;   // images restant dans la file après lecture (réel)
    double lastRatio = 1.0;
    unsigned long catchups = 0;    // retards jetés d'un coup après un à-coup (voir DriftReader::read)
    unsigned long droppedFrames = 0;
};

class DriftReader {
public:
    // targetFrames : remplissage estimé visé après lecture. Pour ne jamais manquer de données quand les
    //                deux horloges glissent l'une sur l'autre, il faut au moins une période du producteur
    //                plus la gigue : c'est le surcoût d'écoute quand micro et casque sont deux périphériques.
    // settleSeconds : temps visé pour se caler (régulateur PI amorti, zeta = 1).
    // catchupSeconds : au-delà de ce retard en trop (par rapport à la cible), on jette le surplus d'un coup au lieu de le rattraper à 0,1 % par seconde
    //                  (0 = jamais). Après un à-coup (un fil audio en retard de quelques centaines de ms), la file restait pleine : retard et craquements
    //                  jusqu'au redémarrage. keepSeconds : ce qu'on laisse au-dessus de la cible pour ne pas retomber à sec.
    DriftReader(RingBuffer& rb, ProducerClock& clk, double targetFrames, double sampleRate,
                double settleSeconds = 8.0, double maxPpm = 1000.0, double catchupSeconds = 0.030, double keepSeconds = 0.003)
        : rb_(rb), clk_(clk), target_(targetFrames), sr_(sampleRate), maxDev_(maxPpm * 1e-6),
          catchupFrames_(catchupSeconds * sampleRate), keepFrames_(keepSeconds * sampleRate) {
        const double wn = 5.0 / settleSeconds;   // rad/s
        kp_ = 2.0 * wn / sr_;
        ki_ = wn * wn / sr_;
    }

    // Lit n images à l'heure nowSeconds, avec un rééchantillonnage linéaire très léger (rapport proche de 1).
    void read(float* out, std::size_t n, double nowSeconds) {
        if (catchupFrames_ > 0) {
            const double left = static_cast<double>(rb_.available()) - static_cast<double>(n);   // ce qui resterait après cette lecture (exact)
            if (left > target_ + catchupFrames_) {
                const std::size_t dropped = rb_.skip(static_cast<std::size_t>(left - target_ - keepFrames_));
                popped_ += dropped; integ_ = 0.0; fade_ = kFade;
                ++stats_.catchups; stats_.droppedFrames += dropped;
                if (counter_) counter_->fetch_add(1, std::memory_order_relaxed);
            }
        }
        const double fillEst = clk_.producedAt(nowSeconds) - static_cast<double>(popped_);
        const double leftEst = fillEst - static_cast<double>(n);
        const double err = leftEst - target_;                    // > 0 : trop plein -> lire plus vite
        const double dt = static_cast<double>(n) / sr_;
        integ_ = std::clamp(integ_ + err * dt, -maxDev_ / ki_, maxDev_ / ki_);   // anti-emballement
        double dev = std::clamp(kp_ * err + ki_ * integ_, -maxDev_, maxDev_);
        const double ratio = 1.0 + dev;
        stats_.lastRatio = ratio;
        for (std::size_t i = 0; i < n; ++i) {
            frac_ += ratio;
            while (frac_ >= 1.0) {
                prev_ = cur_;
                if (rb_.read(&cur_, 1) == 0) { cur_ = prev_; ++stats_.underruns; } else { ++popped_; }
                frac_ -= 1.0;
            }
            out[i] = prev_ + (cur_ - prev_) * static_cast<float>(frac_);
            if (fade_ > 0) { out[i] *= static_cast<float>(kFade - fade_) / static_cast<float>(kFade); --fade_; }   // pas de « clic » à l'endroit du saut
        }
        const double left = static_cast<double>(rb_.available());
        stats_.minLeft = std::min(stats_.minLeft, left);
        stats_.maxLeft = std::max(stats_.maxLeft, left);
    }
    // Remise en phase après une pause du consommateur (redémarrage de l'audio) : jette tout ce que la file contient,
    // fait coïncider le compte « images lues » avec ce que le producteur a livré (pas la valeur interpolée : celle-ci retarde d'un bloc sur le contenu réel de la file), remet régulateur et rééchantillonneur à zéro
    // et entre en fondu (pas de clic). À appeler depuis le consommateur, ou quand il est à l'arrêt.
    void resync(double nowSeconds) {
        rb_.skip(rb_.available());
        (void)nowSeconds;
        popped_ = static_cast<unsigned long>(clk_.delivered());   // tout ce que la file a reçu est considéré lu : l'estimation repart de « file vide »
        integ_ = 0.0; frac_ = 0.0; prev_ = cur_ = 0.f; fade_ = kFade;
        stats_ = DriftStats{};
    }
    void setCatchupCounter(std::atomic<unsigned long>* c) { counter_ = c; }   // compteur partagé (affiché dans la page : combien de fois le moteur a rattrapé du retard)
    const DriftStats& stats() const { return stats_; }
    void clearStats() { stats_ = DriftStats{}; }   // à appeler après la mise en régime
private:
    RingBuffer& rb_;
    ProducerClock& clk_;
    static constexpr int kFade = 64;
    double target_, sr_, kp_ = 0, ki_ = 0, maxDev_, catchupFrames_, keepFrames_;
    double integ_ = 0.0, frac_ = 0.0;
    int fade_ = 0;
    std::atomic<unsigned long>* counter_ = nullptr;
    unsigned long popped_ = 0;
    float prev_ = 0.f, cur_ = 0.f;
    DriftStats stats_;
};

}  // namespace soriq
