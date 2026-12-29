// Ce que fait chaque raccourci clavier. Mêmes effets que les boutons de la page ; portable (testé sous Linux).
#pragma once
#include <algorithm>
#include <functional>
#include <map>
#include <mutex>
#include <string>
#include <utility>
#include <vector>
#include "api.hpp"

namespace soriq::hotkeys {

struct Memory {
    std::map<size_t, std::pair<bool, bool>> before;   // « Tout couper » : ce qui était coupé avant, pour le rétablir
    std::map<std::string, bool> held;                 // touche tenue : l'état à retrouver au relâchement (micro, réverb, écho)
    std::vector<std::string> voices;                  // préréglages de voix tenus en ce moment, le dernier appuyé à la fin
    bool voiceOn = false; float pitch = 0.f, formant = 0.f;   // la voix d'avant le premier appui
};
constexpr float kVoicePresets[4][3] = {{0, 0, 0}, {1, 6, 3}, {1, -4, -1.5f}, {1, -8, -3}};   // mêmes valeurs que la page Voix
struct Context {
    std::vector<api::Source>& srcs;                   // srcs[0] est le micro
    Soundboard* sb = nullptr;
    MasterParams* master = nullptr;
    std::mutex* mx = nullptr;                         // protège la liste des sources (ajouts à chaud)
    std::function<void()> show, audio;                // ouvrir la fenêtre Soriq ; redémarrer l'audio
    std::function<void(const std::string&)> profile;  // charger un profil (il prend lui-même les verrous)
};

constexpr float kStepDb = 2.f;
// Un cran de volume. Ne descend pas sous -60 et ne monte pas au-delà de +12, sans jamais ramener en arrière une valeur déjà plus loin.
inline float stepDb(float cur, bool up) {
    if (up) return cur < -60.f ? -60.f : std::max(cur, std::min(cur + kStepDb, 12.f));
    return std::min(cur, std::max(cur - kStepDb, -60.f));
}
inline void flip(std::atomic<bool>& v) { v = !v.load(); }

inline void run(const std::string& action, Context& c, Memory& mem, bool released = false) {
    if (action == "show") { if (c.show) c.show(); return; }                  // sans le verrou : ouvrir une fenêtre peut prendre du temps
    if (action == "audio") { if (c.audio) c.audio(); return; }
    if (action.rfind("profile:", 0) == 0) { if (!released && c.profile) c.profile(action.substr(8)); return; }
    std::unique_lock<std::mutex> lock; if (c.mx) lock = std::unique_lock<std::mutex>(*c.mx);
    auto& srcs = c.srcs;
    auto gone = [&](size_t i) { return !srcs[i].sends || (srcs[i].removed && srcs[i].removed()); };
    const bool mic = !srcs.empty() && !gone(0);
    FxParams* fx = mic ? srcs[0].fx : nullptr;

    if (action == "talk" || action == "hush") {           // parler (ou couper) tant que la touche est enfoncée, puis comme avant
        if (!mic) return;
        auto& m = srcs[0].sends->streamMute;
        const auto it = mem.held.find(action);
        if (released) { if (it != mem.held.end()) { m = it->second; mem.held.erase(it); } return; }
        if (it == mem.held.end()) mem.held[action] = m.load();
        m = action == "hush";
        return;
    }
    if (action.rfind("hold:preset:", 0) == 0) {           // voix changée tant que la touche est enfoncée ; plusieurs touches : la dernière l'emporte
        if (!fx) return;
        auto apply = [&](const std::string& a) { const float* p = kVoicePresets[a.back() - '0']; fx->voice.pitchSt = p[1]; fx->voice.formantSt = p[2]; fx->voice.on = true; };
        const auto it = std::find(mem.voices.begin(), mem.voices.end(), action);
        if (released) {
            if (it == mem.voices.end()) return;
            mem.voices.erase(it);
            if (mem.voices.empty()) { fx->voice.pitchSt = mem.pitch; fx->voice.formantSt = mem.formant; fx->voice.on = mem.voiceOn; }
            else apply(mem.voices.back());
            return;
        }
        if (it != mem.voices.end()) return;
        if (mem.voices.empty()) { mem.voiceOn = fx->voice.on.load(); mem.pitch = fx->voice.pitchSt.load(); mem.formant = fx->voice.formantSt.load(); }
        mem.voices.push_back(action); apply(action);
        return;
    }
    if (action.rfind("hold:fx:", 0) == 0) {               // réverb ou écho tant que la touche est enfoncée
        if (!fx) return;
        for (const auto& b : api::fxBools(*fx)) if (action.compare(8, std::string::npos, b.name) == 0) {
            const auto it = mem.held.find(action);
            if (released) { if (it != mem.held.end()) { *b.v = it->second; mem.held.erase(it); } }
            else if (it == mem.held.end()) { mem.held[action] = b.v->load(); *b.v = true; }
            break;
        }
        return;
    }
    if (released) return;

    if (action == "mic") {                                // ce que les autres entendent (vocal et live) ; ton retour casque ne change pas
        if (mic) flip(srcs[0].sends->streamMute);
    } else if (action == "voice") {
        if (fx) flip(fx->voice.on);
    } else if (action.rfind("preset:", 0) == 0) {         // mêmes valeurs que la page Voix ; un second appui revient à la voix normale
        if (!fx) return;
        const float* p = kVoicePresets[action.back() - '0'];
        const bool already = p[0] != 0 && fx->voice.on.load() && fx->voice.pitchSt.load() == p[1] && fx->voice.formantSt.load() == p[2];
        if (already) { fx->voice.on = false; return; }
        fx->voice.pitchSt = p[1]; fx->voice.formantSt = p[2]; fx->voice.on = p[0] != 0;
    } else if (action.rfind("fx:", 0) == 0) {
        if (!fx) return;
        for (const auto& b : api::fxBools(*fx)) if (action.compare(3, std::string::npos, b.name) == 0) { flip(*b.v); break; }
    } else if (action.rfind("track:", 0) == 0) {
        const size_t p = action.find(':', 6); if (p == std::string::npos) return;
        const std::string op = action.substr(6, p - 6), name = action.substr(p + 1);
        for (size_t i = 0; i < srcs.size(); ++i) {
            if (gone(i) || srcs[i].name != name) continue;
            auto& s = *srcs[i].sends;
            if (op == "smute") flip(s.streamMute);
            else if (op == "hmute") flip(s.headMute);
            else if (op == "sup" || op == "sdown") s.streamDb = stepDb(s.streamDb.load(), op == "sup");
            else if (op == "hup" || op == "hdown") s.headDb = stepDb(s.headDb.load(), op == "hup");
            else if (op == "vocal") flip(s.toStream);
            else if (op == "live") flip(s.toObs);
            else if (op == "solo") flip(s.solo);
            else if (op == "vod") flip(s.toVod);
            else if (op == "duck") flip(s.duck);
            break;
        }
    } else if (action.rfind("out:", 0) == 0) {
        if (!c.master) return;
        auto& m = *c.master; const std::string op = action.substr(4);
        if (op == "head_up" || op == "head_down") m.outHeadDb = stepDb(m.outHeadDb.load(), op == "head_up");
        else if (op == "stream_up" || op == "stream_down") m.outStreamDb = stepDb(m.outStreamDb.load(), op == "stream_up");
        else if (op == "obs_up" || op == "obs_down") m.outObsDb = stepDb(m.outObsDb.load(), op == "obs_up");
        else if (op == "limiter") flip(m.limiterOn);
        else if (op == "bass") flip(m.head.bassOn);
        else if (op == "level") flip(m.head.levelOn);
        else if (op == "duck") flip(m.duck.on);
    } else if (action == "cut") {
        bool allCut = true, any = false;
        for (size_t i = 0; i < srcs.size(); ++i) if (!gone(i)) { any = true; if (!srcs[i].sends->headMute.load() || !srcs[i].sends->streamMute.load()) allCut = false; }
        if (!any) return;
        if (!allCut) mem.before.clear();
        for (size_t i = 0; i < srcs.size(); ++i) {
            if (gone(i)) continue;
            auto& s = *srcs[i].sends;
            if (!allCut) { mem.before[i] = {s.headMute.load(), s.streamMute.load()}; s.headMute = true; s.streamMute = true; }
            else { const auto it = mem.before.find(i); s.headMute = it != mem.before.end() && it->second.first; s.streamMute = it != mem.before.end() && it->second.second; }
        }
    } else if (action == "sounds") {
        if (c.sb) c.sb->stopAll();
    } else if (action.rfind("pad:", 0) == 0 && c.sb) {    // un appui joue, un second arrête
        const std::string name = action.substr(4);
        for (size_t i = 0; i < c.sb->size(); ++i) if (c.sb->has(i) && c.sb->nameOf(i) == name) { if (c.sb->pad(i).playing()) c.sb->stop(i); else c.sb->play(i); break; }
    }
}

}  // namespace soriq::hotkeys
