// Pause coordonnée des fils audio (redémarrage léger de l'audio : on rouvre les flux sans relancer le programme).
// Chaque fil audio appelle checkpoint() en tête de boucle, jamais au milieu d'un cycle (aucun tampon de la carte son n'est tenu à ce moment-là).
// Le coordinateur appelle pause(n) : quand n fils sont garés, il peut fermer / rouvrir les flux sans qu'aucun fil n'y touche ; resume() les relâche.
// Sans verrou : deux compteurs atomiques. Le coût d'un checkpoint hors pause est une lecture atomique.
#pragma once
#include <atomic>
#include <chrono>
#include <thread>

namespace soriq {

class AudioGate {
public:
    // Fil audio. Retourne true si une pause a eu lieu pendant l'appel : le fil doit alors remettre son état local à zéro.
    bool checkpoint(const std::atomic<bool>& stop) {
        if (!paused_.load(std::memory_order_acquire)) return false;
        parked_.fetch_add(1, std::memory_order_acq_rel);
        while (paused_.load(std::memory_order_acquire) && !stop.load(std::memory_order_relaxed)) std::this_thread::sleep_for(std::chrono::milliseconds(1));
        parked_.fetch_sub(1, std::memory_order_acq_rel);
        return true;
    }
    // Coordinateur. Attend que `participants` fils soient garés. Faux si le délai est dépassé : la pause est alors levée.
    bool pause(int participants, int timeoutMs, const std::atomic<bool>& stop) {
        paused_.store(true, std::memory_order_release);
        const auto t0 = std::chrono::steady_clock::now();
        while (parked_.load(std::memory_order_acquire) < participants) {
            if (stop.load(std::memory_order_relaxed) || std::chrono::steady_clock::now() - t0 > std::chrono::milliseconds(timeoutMs)) { paused_.store(false, std::memory_order_release); return false; }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        return true;
    }
    void resume() { paused_.store(false, std::memory_order_release); }
    int parked() const { return parked_.load(std::memory_order_acquire); }
    bool paused() const { return paused_.load(std::memory_order_acquire); }
private:
    std::atomic<bool> paused_{false};
    std::atomic<int> parked_{0};
};

}  // namespace soriq
