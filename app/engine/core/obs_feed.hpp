// File entre le fil « stream » (producteur) et le fil de la 2e sortie stream (OBS, consommateur) : deux horloges de carte son différentes,
// donc une petite réserve pour absorber leurs écarts. Portable : testée sous Linux dans tests/core_tests.cpp.
//  - démarrage : on attend `preroll` images avant de jouer (sinon le moindre retard donne un trou) ;
//  - panne de courant (moins d'images que demandé) : silence, puis on rattend la réserve ;
//  - trop d'avance (> maxFill) : on saute au plus récent (le retard ne s'accumule jamais).
#pragma once
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace soriq {

class ObsFeed {
public:
    static constexpr std::size_t kCap = 1u << 15, kMask = kCap - 1;
    explicit ObsFeed(std::size_t preroll = 960, std::size_t maxFill = 9600) : buf_(kCap, 0.f), preroll_(preroll), maxFill_(maxFill) {}
    // Producteur : écrit n images.
    void push(const float* in, std::size_t n) {
        std::uint64_t w = wr_.load(std::memory_order_relaxed);
        for (std::size_t i = 0; i < n; ++i) buf_[(w + i) & kMask] = in[i];
        wr_.store(w + n, std::memory_order_release);
    }
    // Consommateur : remplit toujours n images (silence si la réserve n'est pas prête).
    void pull(float* out, std::size_t n) {
        const std::uint64_t w = wr_.load(std::memory_order_acquire);
        std::uint64_t r = rd_.load(std::memory_order_relaxed);
        std::size_t avail = static_cast<std::size_t>(w - r);
        if (avail > maxFill_) { r = w - (preroll_ + n); avail = preroll_ + n; ++drops_; }
        if (!playing_) {
            if (avail >= preroll_ + n) playing_ = true;
            else { for (std::size_t i = 0; i < n; ++i) out[i] = 0.f; rd_.store(r, std::memory_order_relaxed); return; }
        }
        if (avail < n) { playing_ = false; ++under_; for (std::size_t i = 0; i < n; ++i) out[i] = 0.f; return; }
        for (std::size_t i = 0; i < n; ++i) out[i] = buf_[(r + i) & kMask];
        rd_.store(r + n, std::memory_order_relaxed);
    }
    // Consommateur : repart de zéro (après un redémarrage léger de l'audio).
    void reset() { rd_.store(wr_.load(std::memory_order_acquire), std::memory_order_relaxed); playing_ = false; }
    unsigned long underruns() const { return under_; }
    unsigned long drops() const { return drops_; }
    bool playing() const { return playing_; }
private:
    std::vector<float> buf_;
    std::atomic<std::uint64_t> wr_{0}, rd_{0};
    std::size_t preroll_, maxFill_;
    bool playing_ = false;                       // état du consommateur seulement
    unsigned long under_ = 0, drops_ = 0;        // idem
};

}  // namespace soriq
