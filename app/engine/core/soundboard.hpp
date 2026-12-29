// Soundboard : des « pads » (sons courts) joués dans le casque, le vocal et/ou le live, par-dessus le reste.
// Règles produit :
//   - un pad se lance sans délai perceptible : pris en compte au bloc audio suivant (≈ 3 ms) ;
//   - arrêter ou relancer un pad passe par un fondu de 5 ms (jamais de « clic ») ; début et fin de son adoucis aussi ;
//   - le soundboard est UNE source de plus pour le mélangeur : il a ses propres envois casque / vocal (en dB, avec muet),
//     donc un fader de deck règle « les pads dans mon casque » sans toucher « les pads dans le vocal » ;
//   - chaque pad choisit ses destinations : casque, vocal, live (la 2e sortie, quand elle existe).
// Chaque chemin audio (casque, stream) a son propre curseur par pad : les deux fils tournent sur des horloges différentes
// et ne se partagent aucune donnée modifiable (seulement des atomiques).
// Pads À CHAUD (v0.38) : 64 « emplacements » fixes. Ajouter, retirer, renommer un pad ne touche jamais les fils audio autrement
// que par un pointeur atomique : un pad retiré n'est libéré que plusieurs secondes plus tard (« cimetière »), le temps que chaque
// fil audio ait forcément fini le bloc qu'il avait en cours. Le numéro d'un pad (son emplacement) ne change pas tant que Soriq tourne.
#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>
#include "mixer.hpp"

namespace soriq {

struct Pad {
    std::string name;                                     // ne se lit et ne s'écrit que par Soundboard::nameOf / rename (verrou)
    std::uint64_t uid = 0;                                // identité unique de ce pad (un emplacement réutilisé n'a jamais le même)
    std::shared_ptr<const std::vector<float>> data;       // mono, 48 kHz, immuable
    std::atomic<float> gainDb{0.f};
    std::atomic<bool> toHead{true}, toStream{true}, toObs{true}, loop{false};
    std::atomic<std::uint32_t> cmdSeq{0};                 // compteur de commandes ; la dernière est dans cmdIsPlay
    std::atomic<bool> cmdIsPlay{true};
    std::atomic<bool> activeH{false}, activeS{false};     // écrits par les fils audio, lus par l'API
    std::atomic<std::size_t> posH{0};                     // position de lecture dans le casque (échantillons), pour la barre de progression
    double seconds() const { return data ? static_cast<double>(data->size()) / 48000.0 : 0.0; }
    bool playing() const { return activeH.load() || activeS.load(); }
    double progress() const { const std::size_t n = data ? data->size() : 0; return n && playing() ? std::min(1.0, static_cast<double>(posH.load()) / static_cast<double>(n)) : 0.0; }
};

struct PadCursor {
    std::uint64_t owner = 0;     // uid du pad suivi ; différent de celui de l'emplacement → on repart de zéro
    std::uint32_t seen = 0;
    std::size_t pos = 0;
    bool active = false, stopping = false, restart = false;
    float env = 0.f;        // enveloppe de fondu 0..1 (casque, ou vocal sur le chemin stream)
    float envO = 0.f;       // idem pour le live (chemin stream avec 2e sortie seulement)
    float gain = -1.f;      // gain lissé du pad (linéaire) ; < 0 : pas encore initialisé
};
struct SoundboardPath { std::vector<PadCursor> cursors; std::vector<float> scratch, scratchO; };

class Soundboard {
public:
    static constexpr std::size_t kMaxPads = 64;

    explicit Soundboard(float sr = 48000.f) : sr_(sr), gainH_(sr), gainS_(sr), gainO_(sr) {
        sends.headDb = -6.f; sends.streamDb = -6.f;
        inStep_ = 1.f / (0.001f * sr); outStep_ = 1.f / (0.005f * sr); tailN_ = static_cast<std::size_t>(0.002f * sr);
        gainH_.jumpTo(sends.headTarget()); gainS_.jumpTo(sends.streamTarget()); gainO_.jumpTo(sends.streamTarget());
        for (auto& s : slots_) s.store(nullptr);
    }
    // Ajoute un pad dans le premier emplacement libre ; renvoie son numéro, ou -1 (son vide, 64 pads déjà). Peut se faire à chaud.
    int add(const std::string& name, std::vector<float> samples) {
        if (samples.empty()) return -1;
        std::lock_guard<std::mutex> g(mx_);
        collect();
        std::size_t i = 0; while (i < kMaxPads && slots_[i].load() != nullptr) ++i;
        if (i >= kMaxPads) return -1;
        auto p = std::make_unique<Pad>();
        p->name = name; p->uid = ++lastUid_; p->data = std::make_shared<const std::vector<float>>(std::move(samples));
        Pad* raw = p.get();
        own_[i] = std::move(p);
        slots_[i].store(raw, std::memory_order_release);
        if (i + 1 > used_.load()) used_.store(i + 1);
        return static_cast<int>(i);
    }
    // Retire un pad à chaud : fondu d'arrêt de 5 ms, puis l'emplacement est libéré (le pad lui-même n'est détruit que plus tard).
    bool remove(std::size_t i) {
        { std::lock_guard<std::mutex> g(mx_); if (i >= kMaxPads || !slots_[i].load()) return false; }
        stop(i);
        std::this_thread::sleep_for(std::chrono::milliseconds(40));   // le temps du fondu d'arrêt de 5 ms, sur les deux chemins
        std::lock_guard<std::mutex> g(mx_);
        Pad* p = i < kMaxPads ? slots_[i].load() : nullptr;
        if (!p) return false;
        slots_[i].store(nullptr, std::memory_order_release);
        graveyard_.push_back({std::move(own_[i]), std::chrono::steady_clock::now()});
        collect();
        return true;
    }
    bool rename(std::size_t i, const std::string& name) {
        std::lock_guard<std::mutex> g(mx_);
        if (i >= kMaxPads || !slots_[i].load()) return false;
        slots_[i].load()->name = name;
        return true;
    }
    std::string nameOf(std::size_t i) const {
        std::lock_guard<std::mutex> g(mx_);
        return i < kMaxPads && slots_[i].load() ? slots_[i].load()->name : std::string();
    }
    // Numéro du pad portant ce nom (casse exacte), ou -1.
    int find(const std::string& name) const {
        std::lock_guard<std::mutex> g(mx_);
        for (std::size_t i = 0; i < kMaxPads; ++i) if (slots_[i].load() && slots_[i].load()->name == name) return static_cast<int>(i);
        return -1;
    }
    // Nombre d'emplacements à parcourir (le plus grand numéro utilisé + 1, certains peuvent être vides : tester has()) ; nul si aucun pad.
    std::size_t size() const { return used_.load(); }
    std::size_t count() const { std::size_t n = 0; for (std::size_t i = 0; i < kMaxPads; ++i) if (slots_[i].load()) ++n; return n; }
    bool has(std::size_t i) const { return i < kMaxPads && slots_[i].load() != nullptr; }
    Pad& pad(std::size_t i) { return *slots_[i].load(); }                  // seulement si has(i)
    const Pad& pad(std::size_t i) const { return *slots_[i].load(); }
    SoundboardPath makePath() const {
        SoundboardPath p; p.cursors.resize(kMaxPads);
        for (std::size_t i = 0; i < kMaxPads; ++i) { Pad* pd = slots_[i].load(); if (pd) { p.cursors[i].owner = pd->uid; p.cursors[i].seen = pd->cmdSeq.load(); } }
        return p;
    }

    // Commandes (depuis l'API ou le clavier, n'importe quel fil).
    void play(std::size_t i) { Pad* p = i < kMaxPads ? slots_[i].load() : nullptr; if (p) { p->cmdIsPlay.store(true); p->cmdSeq.fetch_add(1); } }
    void stop(std::size_t i) { Pad* p = i < kMaxPads ? slots_[i].load() : nullptr; if (p) { p->cmdIsPlay.store(false); p->cmdSeq.fetch_add(1); } }
    void stopAll() { for (std::size_t i = 0; i < kMaxPads; ++i) stop(i); }

    StripSends sends;                                     // « Soundboard » vu comme une source du mélangeur
    std::atomic<double> peakH{0.0}, peakS{0.0};
    double peak() const { return std::max(peakH.load(), peakS.load()); }

    // Ajoute la somme des pads (avec les envois du soundboard) dans `out`. À appeler depuis le fil du chemin concerné.
    // Chemin stream à deux sorties : `out2` (live) non nul → la somme va dans `out` si sends.toStream, dans `out2` si sends.toObs ;
    // chaque pad choisit en plus (toStream / toObs) dans laquelle il est entendu.
    void renderStrip(SoundboardPath& p, bool head, float* out, std::size_t n, bool anySolo = false, float* out2 = nullptr, float* vod = nullptr) {
        const std::size_t used = used_.load();
        if (used == 0) return;
        if (p.cursors.size() < kMaxPads) p.cursors.resize(kMaxPads);
        p.scratch.assign(n, 0.f);
        float* sc2 = nullptr;
        if (out2) { p.scratchO.assign(n, 0.f); sc2 = p.scratchO.data(); }
        for (std::size_t i = 0; i < used; ++i) renderPad(slots_[i].load(std::memory_order_acquire), p.cursors[i], head, p.scratch.data(), sc2, n);
        double pk = 0; for (std::size_t i = 0; i < n; ++i) pk = std::max(pk, static_cast<double>(std::fabs(p.scratch[i])));
        if (sc2) for (std::size_t i = 0; i < n; ++i) pk = std::max(pk, static_cast<double>(std::fabs(sc2[i])));
        std::atomic<double>& peak = head ? peakH : peakS;
        const double cur = peak.load(); peak.store(pk > cur ? pk : cur * 0.9);   // jauge : monte tout de suite, redescend en ≈ 30 ms
        SmoothGain& g = head ? gainH_ : gainS_;
        g.process(p.scratch.data(), p.scratch.data(), n, head ? sends.headTargetSolo(anySolo) : sends.streamTarget());
        if (out2) {
            gainO_.process(sc2, sc2, n, sends.streamTarget());
            addRouted(out, p.scratch.data(), n, routeS_, sends.toStream.load()); addRouted(out2, sc2, n, routeO_, sends.toObs.load());
            if (vod) addRouted(vod, sc2, n, routeV_, sends.toObs.load() && sends.toVod.load());   // la VOD suit le live
            return;
        }
        if (vod) addRouted(vod, p.scratch.data(), n, routeV_, sends.toVod.load());
        for (std::size_t i = 0; i < n; ++i) out[i] += p.scratch[i];
    }

private:
    // Un pad (nul = emplacement vide) pour un bloc. `outB` non nul : chemin stream avec 2e sortie (A = vocal, B = live).
    void renderPad(Pad* pp, PadCursor& c, bool head, float* outA, float* outB, std::size_t n) {
        if (!pp) { c.active = false; c.owner = 0; c.env = c.envO = 0.f; return; }
        Pad& pad = *pp;
        if (c.owner != pad.uid) { c = PadCursor{}; c.owner = pad.uid; c.seen = pad.cmdSeq.load(); }   // nouveau pad dans cet emplacement
        std::atomic<bool>& activeFlag = head ? pad.activeH : pad.activeS;
        const std::uint32_t seq = pad.cmdSeq.load();
        if (seq != c.seen) {                               // nouvelle commande : seule la dernière compte
            c.seen = seq;
            if (pad.cmdIsPlay.load()) {
                if (c.active) c.restart = true;            // déjà en cours : on le coupe en fondu puis on repart du début
                else { c.active = true; c.pos = 0; c.env = 0.f; c.envO = 0.f; c.stopping = false; c.restart = false; }
            } else if (c.active) c.stopping = true;
        }
        if (!c.active) { activeFlag.store(false); return; }
        const std::vector<float>& d = *pad.data;
        if (c.pos >= d.size()) { c.active = false; c.env = c.envO = 0.f; activeFlag.store(false); return; }   // garde-fou : jamais hors du son
        const bool audibleA = head ? pad.toHead.load() : pad.toStream.load();
        const bool audibleB = outB != nullptr && pad.toObs.load();
        const bool loop = pad.loop.load();
        const float gTarget = dbToLin(std::min(12.f, std::max(-90.f, pad.gainDb.load())));   // borné ici aussi : un mauvais appelant ne doit jamais faire exploser la sortie
        if (c.gain < 0.f) c.gain = gTarget;
        const float gAlpha = 1.f - std::exp(-1.f / (0.005f * sr_));
        for (std::size_t i = 0; i < n; ++i) {
            if (c.restart && std::max(c.env, c.envO) <= 0.f) { c.pos = 0; c.restart = false; c.stopping = false; }
            const bool want = !c.stopping && !c.restart;
            if (want && audibleA) c.env = std::min(1.f, c.env + inStep_); else c.env = std::max(0.f, c.env - outStep_);
            if (want && audibleB) c.envO = std::min(1.f, c.envO + inStep_); else c.envO = std::max(0.f, c.envO - outStep_);
            if (c.stopping && std::max(c.env, c.envO) <= 0.f) { c.active = false; break; }
            c.gain += (gTarget - c.gain) * gAlpha;
            float tail = 1.f;
            if (!loop && d.size() - c.pos < tailN_) tail = static_cast<float>(d.size() - c.pos) / static_cast<float>(tailN_ ? tailN_ : 1);
            const float v = d[c.pos] * c.gain * tail;
            outA[i] += v * c.env;
            if (outB) outB[i] += v * c.envO;
            if (++c.pos >= d.size()) { if (loop) c.pos = 0; else { c.active = false; break; } }   // fin du son (la queue a été adoucie)
        }
        if (!c.active) { c.env = 0.f; c.envO = 0.f; }
        if (head) pad.posH.store(c.active ? c.pos : 0);
        activeFlag.store(c.active);
    }

    // Libère les pads retirés depuis plus de 3 s (verrou déjà pris).
    void collect() {
        const auto now = std::chrono::steady_clock::now();
        graveyard_.erase(std::remove_if(graveyard_.begin(), graveyard_.end(), [&](const std::pair<std::unique_ptr<Pad>, std::chrono::steady_clock::time_point>& e) { return now - e.second > std::chrono::seconds(3); }), graveyard_.end());
    }

    float sr_, inStep_, outStep_; std::size_t tailN_;
    mutable std::mutex mx_;                                           // ajouts, retraits, noms (jamais pris par un fil audio)
    std::array<std::atomic<Pad*>, kMaxPads> slots_;
    std::array<std::unique_ptr<Pad>, kMaxPads> own_;
    std::vector<std::pair<std::unique_ptr<Pad>, std::chrono::steady_clock::time_point>> graveyard_;
    std::atomic<std::size_t> used_{0};
    std::uint64_t lastUid_ = 0;
    SmoothGain gainH_, gainS_, gainO_;
    float routeS_ = 1.f, routeO_ = 1.f, routeV_ = 1.f;   // rampes de routage vers les deux sorties stream (fil stream seulement)
};

}  // namespace soriq
