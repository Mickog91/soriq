// API locale du moteur : décide quoi répondre à une requête. Portable (aucun réseau ici), testé sous Linux.
// Règles : écoute sur 127.0.0.1 seulement (côté Windows), jeton obligatoire sauf /v1/health,
// une requête venant d'une page web est refusée : en-tête Origin, Host ou Sec-Fetch-Site qui ne viennent pas de la page du moteur lui-même.
// v0.7 : le moteur sert aussi sa propre page (GET /) ; seule cette page, chargée depuis 127.0.0.1 ou localhost, a le droit d'avoir un Origin.
#pragma once
#include "hotkeys.hpp"
#include "lang.hpp"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <utility>
#include <functional>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <vector>
#include "http_lite.hpp"
#include "mixer.hpp"
#include "fx.hpp"
#include "head_boost.hpp"
#include "trackeq.hpp"
#include "soundboard.hpp"
#include "pad_library.hpp"
#include "feedback_guard.hpp"

namespace soriq::api {

struct Source { std::string name; StripSends* sends; std::function<double()> peak; FxParams* fx = nullptr; std::function<double()> level = nullptr;   // level : niveau d'entrée qui retombe tout seul (≈150 ms), lisible par n'importe quel client sans rien effacer ; peak : crête mémorisée, remise à zéro par la console
    std::string kind = "mic";                      // « mic » | « device » | « app » | « test » : ce que la page affiche
    bool removable = false;                        // vrai pour les sources ajoutées à chaud (périphérique ou application)
    std::function<bool()> removed = nullptr;
    std::string key;                               // identifiant du périphérique (kind = device), pour le retrouver au lancement suivant
    std::string origName;                          // nom d'avant le premier renommage (la page en déduit le pictogramme : un micro renommé reste un micro)
    bool hasIcon = false;                          // vrai si la page peut demander l'icône de l'application (GET /v1/sources/N/icon)
    std::function<std::string()> icon = nullptr;
    std::function<std::string()> other = nullptr;  // application muette alors qu'un autre processus du même programme joue du son : « clé de processus|nom » (texte vide : rien à signaler) ; la page propose « Basculer »
    std::function<bool()> lost = nullptr;          // périphérique d'entrée débranché : la piste reste là, silencieuse, et reprend toute seule
    std::function<bool()> offline = nullptr;       // application dont le programme est fermé : la piste reste là (historique), silencieuse, et se rebranche toute seule à son retour
    TrackEqParams* teq = nullptr;
    std::function<std::string()> drift = nullptr; };   // diagnostic : état des lecteurs de cette source, objet JSON {"head":{...},"stream":{...}} (rattrapages, retard, trous) ; nul pour le soundboard et le test                // égaliseur de la piste (applications et périphériques) ; nul pour le micro, la piste de test et le soundboard  // « data:image/png;base64,… » ou « »    // vrai quand la source a été retirée : elle disparaît de l'état, son numéro n'est jamais réutilisé
// Sources ajoutables à chaud. Les fonctions sont fournies par le moteur (Windows) ou par le serveur de test (Linux) ; ce fichier ne fait que
// vérifier les requêtes et formater les réponses. Elles sont appelées avec le verrou des sources pris : elles n'ont pas à le reprendre.
struct Candidate { std::string key, name; bool added = false, active = false; std::string icon; };   // icon : « data:image/png;base64,… » ou « » (applications)
   // key : identifiant du périphérique, ou numéro de processus (texte) pour une application
// Ajout automatique des applications qui se mettent à jouer du son (la politique est dans autoadd.hpp ; ici seulement l'état que l'API lit et écrit).
// ignored : programmes (nom d'exécutable en minuscules) que l'utilisateur a retirés à la main : on ne les rajoute plus tout seuls.
struct AutoAdd { bool on = false; bool limit = false; std::set<std::string> ignored; static constexpr size_t kMaxIgnored = 64; };
inline std::string lowerAscii(std::string t) { for (char& c : t) if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a'); return t; }
// Plugins VST3 du micro : l'interface que le moteur (rack VST3, vstrack.hpp) remplit. Ici seulement ce que l'API valide et formate ; les erreurs sont des phrases pour l'utilisateur (« » = fait).
struct VstControl {
    virtual ~VstControl() = default;
    static constexpr int kSlots = 4;
    virtual std::string stateJson() = 0;                                                   // {"max":4,"notice":"","dirs":[…],"slots":[…]}
    virtual std::string pluginsJson(bool rescan) = 0;                                      // {"plugins":[{"path":"…","name":"…"}]}
    virtual std::string classesJson(const std::string& path, std::string& err) = 0;        // {"classes":[{"index":0,"name":"…","vendor":"…"}]} : les effets d'un fichier (WaveShell, mda…)
    virtual std::string load(int slot, const std::string& path, int effect, const std::string& effectName) = 0;   // « » = accepté, le chargement continue en arrière-plan (état « loading »)
    virtual std::string clear(int slot) = 0;
    virtual std::string retry(int slot) = 0;                                               // recharge un plugin désactivé après un plantage
    virtual std::string setOn(int slot, int v) = 0;                                        // 0, 1, 2 = bascule
    virtual std::string setHead(int slot, int v) = 0;                                      // « l'entendre dans le casque aussi » : 0, 1, 2 = bascule
    virtual std::string paramsJson(int slot, std::string& err) = 0;                        // {"params":[{"id":…,"title":"…","units":"…","v":0.5,"text":"…","steps":0}]}
    virtual std::string setParam(int slot, unsigned id, double normalized) = 0;
    virtual std::string editor(int slot, bool open) = 0;                                   // fenêtre du plugin (Windows seulement)
    virtual std::string folder(const std::string& path, bool add) = 0;
    virtual void dismiss() = 0;                                                            // efface l'avis affiché (plantage au dernier lancement)
};
// Périphérique ouvert par le moteur et actuellement débranché. role : mic | head | stream | obs | source. stuck : il est revenu mais Windows refuse encore de le rouvrir.
struct LostDevice { std::string role, name; bool stuck = false; };
struct Directory {
    std::function<std::vector<LostDevice>()> lostDevices;   // nul : pas de surveillance dans ce moteur
    hotkeys::Store* hot = nullptr;                           // nul : pas de raccourcis clavier dans ce moteur
    std::function<std::pair<int, std::string>(const http::Request&)> profiles;   // profils (voir profiles.hpp) : statut et JSON ; vide : pas de profils
    std::function<std::pair<int,std::string>(const http::Request&)> update;     // mise à jour depuis l'application (update.hpp) ; vide : la page renvoie vers GitHub
    std::function<std::string()> nav;                        // « » ou {"id":N,"ms":âge} : un clic sur un popup demande les Réglages
    std::function<std::vector<Candidate>()> devices, apps;
    std::function<std::string(const std::string& kind, const std::string& key, const std::string& name)> add;   // « » = fait (la source est AJOUTÉE à la fin de la liste), sinon le message d'erreur
    std::function<std::string(size_t id, const std::string& key)> retarget;                                      // « » = fait : la source application capte désormais ce processus (réglages intacts), sinon le message d'erreur
    std::function<std::string(size_t id)> remove;                                                              // « » = fait, sinon le message d'erreur
    size_t maxAdded = 24;
    AutoAdd* autoAdd = nullptr;                       // nul : pas d'ajout automatique dans ce moteur
    std::function<std::vector<std::string>()> waitingApps;   // nul : pas de mémoire des pistes ; sinon les programmes (nom d'exécutable) qui étaient sur le mixeur à la fermeture et ne sont pas encore revenus
    std::function<bool(const std::string& exe)> forgetWaiting;   // oublie l'une d'elles (vrai si elle attendait)
    std::function<bool()> windowMaximize;                        // agrandit la fenêtre de l'interface (vrai si elle a été trouvée)
    VstControl* vst = nullptr;                        // nul : pas d'hébergement VST3 dans ce moteur
    std::function<void(bool english)> saveLanguage;   // nul : le choix de langue ne vaut que jusqu’à l’arrêt du moteur ; sinon il est enregistré (soriq.ini)
    std::function<void()> quitEngine;                 // nul : pas de bouton « Quitter » (moteur lancé en ligne de commande) ; sinon demande l'arrêt complet de Soriq
    std::function<std::string()> appConfig;           // nul : réglages de démarrage non modifiables ; sinon JSON (périphériques choisis et disponibles, port, options de démarrage)
    std::function<std::string(const std::map<std::string, std::string>&)> appConfigSet;   // « » = enregistré ; sinon le message d'erreur (rien n'est modifié)
    std::function<void()> restartEngine;              // nul : pas de redémarrage possible ; sinon demande à relancer le moteur (bouton « Redémarrer le moteur audio » de la page)
    std::function<void()> restartAudio;               // nul : pas de redémarrage léger ; sinon demande de fermer puis rouvrir les flux audio sans relancer le programme (le travail se fait ailleurs, la requête rend la main tout de suite)
    std::function<std::string()> audioRestartStatus;  // JSON {"state":"idle|running|done|failed","count":N,"last_ms":N,"message":"…"} (lu par la page et le deck pour suivre le redémarrage léger)
    std::string obsError;                             // 2e sortie configurée mais impossible à ouvrir : la raison (vide sinon)
    std::string padsDir;                              // dossier des sons du soundboard (vide : on ne peut pas ajouter de son depuis la page)
    std::string obsName;                              // 2e sortie stream (OBS) : nom Windows réel, vide si non configurée
    std::string vodName, vodError;                    // sortie VOD : nom Windows réel (vide si non configurée), ou pourquoi elle n'a pas pu s'ouvrir
    std::string micName, headName, streamName;        // noms Windows réels du micro, du casque et de la sortie stream (vides : pas de bloc « routing » dans l'état)
};
struct Response {
    int status = 200; std::string body; std::string type = "application/json; charset=utf-8"; std::string csp;
    Response() = default;
    Response(int st, std::string b, std::string t = "application/json; charset=utf-8", std::string c = "") : status(st), body(std::move(b)), type(std::move(t)), csp(std::move(c)) {}
};   // csp non vide = c'est la page (en-têtes anti-incrustation)
struct UiPage { const char* html; const char* csp; const char* htmlEn = nullptr; const char* cspEn = nullptr; };   // html contient %%SORIQ_TOKEN%% ; csp calculée à la fabrication (empreintes du script et du style)

inline const char* statusText(int s) { return s == 200 ? "OK" : s == 400 ? "Bad Request" : s == 401 ? "Unauthorized" : s == 403 ? "Forbidden" : s == 404 ? "Not Found" : s == 405 ? "Method Not Allowed" : "Error"; }

// La réponse HTTP complète (identique pour le moteur Windows et le serveur de test Linux).
inline std::string serialize(const Response& r) {
    std::string h = "HTTP/1.1 " + std::to_string(r.status) + " " + statusText(r.status) + "\r\nContent-Type: " + r.type + "\r\nContent-Length: " + std::to_string(r.body.size()) +
                    "\r\nCache-Control: no-store\r\nX-Content-Type-Options: nosniff\r\nReferrer-Policy: no-referrer\r\nCross-Origin-Resource-Policy: same-origin\r\n";
    if (!r.csp.empty()) h += "Content-Security-Policy: " + r.csp + "\r\nX-Frame-Options: DENY\r\n";
    return h + "Connection: close\r\n\r\n" + r.body;
}

// « 127.0.0.1:17900 », « localhost:17900 » ou « [::1]:17900 » : le seul nom sous lequel la page du moteur est atteinte. Un site pirate qui
// ferait pointer son nom vers 127.0.0.1 (DNS rebinding) envoie son propre nom dans Host et est refusé.
inline bool loopbackHost(const std::string& host) {
    std::string name = http::lower(host), port;
    const size_t close = name.find(']');
    const size_t c = name.rfind(':');
    if (c != std::string::npos && (close == std::string::npos || c > close)) { port = name.substr(c + 1); name = name.substr(0, c); }
    if (c != std::string::npos && port.empty()) return false;
    if (port.size() > 5) return false;
    for (char ch : port) if (ch < '0' || ch > '9') return false;
    if (!port.empty()) { const int p = std::atoi(port.c_str()); if (p < 1 || p > 65535) return false; }
    return name == "127.0.0.1" || name == "localhost" || name == "[::1]";
}

inline std::string num(double v) { char b[32]; std::snprintf(b, sizeof b, "%.3f", v); return b; }
// niveau en dBFS avec 1 décimale (−120 = silence) : « peak » n'a que 3 décimales en linéaire, donc −55 dBFS y devient −54 : trop grossier pour régler un gate
inline std::string dbfs(double lin) { return num(lin > 1e-6 ? std::round(20.0 * std::log10(lin) * 10.0) / 10.0 : -120.0).substr(0, std::string::npos); }
inline std::string boolean(bool v) { return v ? "true" : "false"; }


// ── effets : une seule table décrit les réglages (noms de l'API, bornes) ; elle sert au JSON ET à la validation ──
struct NumSpec { const char* name; double lo, hi; std::atomic<float>* v; };
struct BoolSpec { const char* name; std::atomic<bool>* v; };
inline std::vector<NumSpec> fxNums(FxParams& f) {
    return {{"gate_threshold_db", -90, 0, &f.gate.thresholdDb}, {"gate_attack_ms", 0.1, 100, &f.gate.attackMs},
            {"gate_release_ms", 5, 2000, &f.gate.releaseMs}, {"gate_range_db", -90, 0, &f.gate.rangeDb},
            {"eq_low_db", -18, 18, &f.eq.lowDb}, {"eq_mid_db", -18, 18, &f.eq.midDb}, {"eq_mid_hz", 200, 8000, &f.eq.midHz}, {"eq_high_db", -18, 18, &f.eq.highDb},
            {"comp_threshold_db", -60, 0, &f.comp.thresholdDb}, {"comp_ratio", 1, 20, &f.comp.ratio}, {"comp_attack_ms", 0.1, 200, &f.comp.attackMs},
            {"comp_release_ms", 5, 2000, &f.comp.releaseMs}, {"comp_makeup_db", 0, 24, &f.comp.makeupDb}, {"nr_amount_pct", 0, 100, &f.nr.amountPct},
            {"reverb_mix_pct", 0, 100, &f.rev.mixPct}, {"reverb_size_pct", 0, 100, &f.rev.sizePct}, {"reverb_damp_pct", 0, 100, &f.rev.dampPct}, {"reverb_predelay_ms", 0, 200, &f.rev.predelayMs},
            {"echo_time_ms", 20, 1000, &f.echo.timeMs}, {"echo_feedback_pct", 0, 90, &f.echo.feedbackPct}, {"echo_mix_pct", 0, 100, &f.echo.mixPct}, {"echo_damp_pct", 0, 100, &f.echo.dampPct},
            {"voice_pitch_st", -12, 12, &f.voice.pitchSt}, {"voice_formant_st", -6, 6, &f.voice.formantSt}};
}
inline std::vector<BoolSpec> fxBools(FxParams& f) { return {{"gate_on", &f.gate.on}, {"eq_on", &f.eq.on}, {"comp_on", &f.comp.on}, {"nr_on", &f.nr.on}, {"reverb_on", &f.rev.on}, {"echo_on", &f.echo.on}, {"voice_on", &f.voice.on}, {"fx_monitor_on", &f.monitorFx}, {"fx_voice_monitor_on", &f.monitorVoice}}; }

// ── égaliseur de piste (applications, périphériques) : même principe, une table pour le JSON et la validation ──
inline std::vector<NumSpec> teqNums(TrackEqParams& t) {
    return {{"teq_preamp_db", kTeqPreMinDb, kTeqPreMaxDb, &t.preampDb},
            {"teq_b1_db", -kTeqMaxDb, kTeqMaxDb, &t.db[0]}, {"teq_b2_db", -kTeqMaxDb, kTeqMaxDb, &t.db[1]}, {"teq_b3_db", -kTeqMaxDb, kTeqMaxDb, &t.db[2]}, {"teq_b4_db", -kTeqMaxDb, kTeqMaxDb, &t.db[3]}, {"teq_b5_db", -kTeqMaxDb, kTeqMaxDb, &t.db[4]},
            {"teq_b1_hz", kTeqSpec[0].loHz, kTeqSpec[0].hiHz, &t.hz[0]}, {"teq_b2_hz", kTeqSpec[1].loHz, kTeqSpec[1].hiHz, &t.hz[1]}, {"teq_b3_hz", kTeqSpec[2].loHz, kTeqSpec[2].hiHz, &t.hz[2]},
            {"teq_b4_hz", kTeqSpec[3].loHz, kTeqSpec[3].hiHz, &t.hz[3]}, {"teq_b5_hz", kTeqSpec[4].loHz, kTeqSpec[4].hiHz, &t.hz[4]}};
}
inline std::vector<BoolSpec> teqBools(TrackEqParams& t) { return {{"teq_on", &t.on}}; }
inline std::string teqJson(TrackEqParams& t) {
    std::string j = "{";
    for (const auto& b : teqBools(t)) j += "\"" + std::string(b.name) + "\":" + boolean(b.v->load()) + ",";
    const auto n = teqNums(t);
    for (size_t i = 0; i < n.size(); ++i) j += (i ? "," : "") + std::string("\"") + n[i].name + "\":" + num(n[i].v->load());
    return j + "}";
}

inline std::string fxJson(FxParams& f) {
    std::string j = "{";
    for (const auto& b : fxBools(f)) j += "\"" + std::string(b.name) + "\":" + boolean(b.v->load()) + ",";
    for (const auto& n : fxNums(f)) j += "\"" + std::string(n.name) + "\":" + num(n.v->load()) + ",";
    const int m = f.marker.load();
    const auto slots = fxSlots(f);
    const MarkerResult heard = computeHeard({slots.begin(), slots.end()}, m >= 0 ? (size_t)m : (size_t)heardCount(f, f.periodFrames.load()), f.periodFrames.load());
    j += "\"fx_marker\":" + (m >= 0 ? std::to_string(m) : std::string("\"auto\"")) + ",\"heard_count\":" + std::to_string(heard.index) +
         ",\"heard_latency_samples\":" + std::to_string(heard.heardLatencySamples) + ",\"not_heard\":[";
    for (size_t i = 0; i < heard.notHeard.size(); ++i) j += (i ? "," : "") + std::to_string(heard.notHeard[i]);
    return j + "]}";
}
inline std::string padJson(size_t i, const Pad& p, const std::string& name) {
    return "{\"id\":" + std::to_string(i) + ",\"name\":\"" + http::jsonEscape(name) + "\",\"seconds\":" + num(p.seconds()) + ",\"playing\":" + boolean(p.playing()) + ",\"progress\":" + num(p.progress()) +
           ",\"gain_db\":" + num(p.gainDb.load()) + ",\"to_head\":" + boolean(p.toHead.load()) + ",\"to_stream\":" + boolean(p.toStream.load()) + ",\"to_obs\":" + boolean(p.toObs.load()) + ",\"loop\":" + boolean(p.loop.load()) + "}";
}
inline std::string healthBusJson(const health::Bus& b) {
    const health::Bus::Snap s = b.snap();
    std::string o = "{\"period_ms\":" + num(s.periodMs) + ",\"cycles\":" + std::to_string(s.cycles) + ",\"slow\":" + std::to_string(s.slow) + ",\"over\":" + std::to_string(s.over) + ",\"late\":" + std::to_string(s.late)
        + ",\"compute_max_ms\":" + num(s.computeMaxMs) + ",\"compute_recent_ms\":" + num(s.computeRecentMs) + ",\"gap_max_ms\":" + num(s.gapMaxMs) + ",\"gap_recent_ms\":" + num(s.gapRecentMs)
        + ",\"underruns\":" + std::to_string(s.underruns) + ",\"lead_recent_ms\":" + (s.hasLead ? num(s.leadRecentMs) : std::string("null")) + ",\"lead_min_ms\":" + (s.hasLead ? num(s.leadMinMs) : std::string("null")) + ",\"worst_deficit_ms\":" + num(s.worstDeficitMs)
        + ",\"late_hist\":[" + std::to_string(s.lateHist[0]) + "," + std::to_string(s.lateHist[1]) + "," + std::to_string(s.lateHist[2]) + "," + std::to_string(s.lateHist[3]) + "]"
        + ",\"worst\":" + (s.worstStage >= 0 ? "\"" + std::string(health::stageId(s.worstStage)) + "\"" : std::string("null"))
        + ",\"last_over\":" + (s.lastOverStage >= 0 ? "{\"stage\":\"" + std::string(health::stageId(s.lastOverStage)) + "\",\"ms\":" + num(s.lastOverMs) + "}" : std::string("null")) + ",\"stages_ms\":{";
    for (int i = 0; i < health::kStageCount; ++i) o += (i ? ",\"" : "\"") + std::string(health::stageId(i)) + "\":" + num(s.stageRecentMs[i]);
    return o + "}}";
}
// État des lecteurs de chaque source (rattrapages, retard en file, trous) : pour comprendre d'où viennent les craquements. Seulement les sources qui le fournissent.
template <class Gone> inline std::string driftJson(const std::vector<Source>& srcs, Gone gone) {
    std::string o = "["; bool first = true;
    for (size_t i = 0; i < srcs.size(); ++i) {
        if (gone(i) || !srcs[i].drift) continue;
        o += std::string(first ? "" : ",") + "{\"id\":" + std::to_string(i) + ",\"name\":\"" + http::jsonEscape(srcs[i].name) + "\",\"readers\":" + srcs[i].drift() + "}"; first = false;
    }
    return o + "]";
}
inline std::string audioHealthJson(MasterParams& m) { return "{\"head\":" + healthBusJson(m.healthHead) + ",\"stream\":" + healthBusJson(m.healthStream) + "}"; }
inline std::string masterJson(MasterParams& m) { return "{\"limiter_on\":" + boolean(m.limiterOn.load()) + ",\"limiter_ceiling_db\":" + num(m.ceilingDb.load()) + ",\"out_head_db\":" + num(m.outHeadDb.load()) + ",\"out_stream_db\":" + num(m.outStreamDb.load()) + ",\"out_obs_db\":" + num(m.outObsDb.load()) + ",\"obs_on\":" + boolean(m.obsOn.load()) + ",\"vod_on\":" + boolean(m.vodOn.load()) + ",\"duck_on\":" + boolean(m.duck.on.load()) + ",\"duck_head\":" + boolean(m.duck.head.load()) + ",\"duck_db\":" + num(m.duck.db.load()) + ",\"duck_threshold_db\":" + num(m.duck.thresholdDb.load()) + ",\"duck_release_ms\":" + num(m.duck.releaseMs.load()) + ",\"duck_gain\":" + num(m.duck.gain.load()) + ",\"mic_out\":" + num(m.micOut.load()) + ",\"head_bass_on\":" + boolean(m.head.bassOn.load()) + ",\"head_bass_db\":" + num(m.head.bassDb.load()) + ",\"head_bass_hz\":" + num(m.head.bassHz.load()) + ",\"head_level_on\":" + boolean(m.head.levelOn.load()) + ",\"head_level_pct\":" + num(m.head.levelPct.load()) + "}"; }

// Où chaque bout du moteur est branché, avec le nom que OBS verra pour récupérer le stream (« obs_device », vide si le câble ne suit pas la convention Input/Output).
inline std::string lostJson(const std::vector<LostDevice>& v) {
    std::string j = "[";
    for (size_t i = 0; i < v.size(); ++i) j += std::string(i ? "," : "") + "{\"role\":\"" + http::jsonEscape(v[i].role) + "\",\"name\":\"" + http::jsonEscape(v[i].name) + "\",\"stuck\":" + (v[i].stuck ? "true" : "false") + "}";
    return j + "]";
}
inline std::string routingJson(const Directory& d) {
    return "{\"mic\":\"" + http::jsonEscape(d.micName) + "\",\"head\":\"" + http::jsonEscape(d.headName) + "\",\"stream\":\"" + http::jsonEscape(d.streamName) + "\",\"obs_device\":\"" + http::jsonEscape(cableOtherEnd(d.streamName)) + "\",\"obs\":\"" + http::jsonEscape(d.obsName) + "\",\"obs_other_end\":\"" + http::jsonEscape(cableOtherEnd(d.obsName)) + "\",\"obs_error\":\"" + http::jsonEscape(d.obsError) + "\",\"vod\":\"" + http::jsonEscape(d.vodName) + "\",\"vod_other_end\":\"" + http::jsonEscape(cableOtherEnd(d.vodName)) + "\",\"vod_error\":\"" + http::jsonEscape(d.vodError) + "\"}";
}

inline std::string waitingJson(const std::vector<std::string>& v) {
    std::string o = "["; for (size_t i = 0; i < v.size(); ++i) o += std::string(i ? "," : "") + "\"" + http::jsonEscape(v[i]) + "\""; return o + "]";
}
inline std::string autoAddJson(const AutoAdd& a) {
    std::string j = std::string("{\"on\":") + boolean(a.on) + ",\"limit\":" + boolean(a.limit) + ",\"ignored\":[";
    bool first = true; for (const std::string& x : a.ignored) { j += (first ? "" : ",") + std::string("\"") + http::jsonEscape(x) + "\""; first = false; }
    return j + "]}";
}

inline std::string otherJson(const Source& s) {          // ,"other":{"key":"…","name":"…"} quand l'appli joue ailleurs, sinon rien
    const std::string o = s.other ? s.other() : std::string(); const size_t k = o.find('|');
    if (k == std::string::npos || k == 0) return "";
    return ",\"other\":{\"key\":\"" + http::jsonEscape(o.substr(0, k)) + "\",\"name\":\"" + http::jsonEscape(o.substr(k + 1)) + "\"}";
}
inline std::string sourceJson(size_t i, const Source& s) {
    return "{\"id\":" + std::to_string(i) + ",\"name\":\"" + http::jsonEscape(s.name) + "\",\"orig_name\":\"" + http::jsonEscape(s.origName.empty() ? s.name : s.origName) + "\",\"kind\":\"" + s.kind + "\",\"removable\":" + boolean(s.removable) + ",\"has_icon\":" + boolean(s.hasIcon) + ",\"offline\":" + boolean(s.offline && s.offline()) + ",\"lost\":" + boolean(s.lost && s.lost()) + otherJson(s) + ",\"head_db\":" + num(s.sends->headDb.load()) +
           ",\"stream_db\":" + num(s.sends->streamDb.load()) + ",\"head_mute\":" + boolean(s.sends->headMute.load()) +
           ",\"stream_mute\":" + boolean(s.sends->streamMute.load()) + ",\"to_stream\":" + boolean(s.sends->toStream.load()) + ",\"to_obs\":" + boolean(s.sends->toObs.load()) + ",\"to_vod\":" + boolean(s.sends->toVod.load()) + ",\"duck\":" + boolean(s.sends->duck.load()) + ",\"solo\":" + boolean(s.sends->solo.load()) + ",\"peak\":" + num(s.peak ? s.peak() : 0.0) + ",\"level\":" + num(s.level ? s.level() : (s.peak ? s.peak() : 0.0)) + ",\"level_db\":" + dbfs(s.level ? s.level() : (s.peak ? s.peak() : 0.0)) + (s.fx ? ",\"fx\":" + fxJson(*s.fx) : std::string()) + (s.teq ? ",\"teq\":" + teqJson(*s.teq) : std::string()) + "}";
}

// Un nom affiché : UTF-8 valide, sans caractère de contrôle, 64 octets au plus.
inline bool validUtf8(const std::string& t) {
    for (size_t i = 0; i < t.size();) {
        const unsigned char c = (unsigned char)t[i]; size_t n = 0;
        if (c < 0x80) n = 0; else if (c >= 0xC2 && c <= 0xDF) n = 1; else if (c >= 0xE0 && c <= 0xEF) n = 2; else if (c >= 0xF0 && c <= 0xF4) n = 3; else return false;
        for (size_t k = 1; k <= n; ++k) if (i + k >= t.size() || ((unsigned char)t[i + k] & 0xC0) != 0x80) return false;
        if (n == 2) { const unsigned char c1 = (unsigned char)t[i + 1]; if ((c == 0xE0 && c1 < 0xA0) || (c == 0xED && c1 > 0x9F)) return false; }   // trop long / moitié de paire
        if (n == 3) { const unsigned char c1 = (unsigned char)t[i + 1]; if ((c == 0xF0 && c1 < 0x90) || (c == 0xF4 && c1 > 0x8F)) return false; }
        i += n + 1;
    }
    return true;
}
inline bool validName(const std::string& t) {
    if (t.size() > 64 || !validUtf8(t)) return false;
    for (unsigned char ch : t) if (ch < 0x20 || ch == 0x7f) return false;
    return true;
}
inline std::string trimSpaces(const std::string& t) { size_t a = 0, b = t.size(); while (a < b && t[a] == ' ') ++a; while (b > a && t[b - 1] == ' ') --b; return t.substr(a, b - a); }
inline bool endsWith(const std::string& s, const std::string& suf) { return s.size() >= suf.size() && s.compare(s.size() - suf.size(), suf.size(), suf) == 0; }

inline Response err(int status, const std::string& msg) { return {status, "{\"error\":\"" + http::jsonEscape(msg) + "\"}"}; }

inline bool parseDouble(const std::string& s, double& out) {
    if (s.empty()) return false;
    char* end = nullptr; out = std::strtod(s.c_str(), &end);
    return end && *end == '\0' && std::isfinite(out);
}

// mute : « 1 », « 0 » ou « toggle »
inline bool applyMute(const std::string& v, std::atomic<bool>& flag) {
    if (v == "1" || v == "true") flag = true; else if (v == "0" || v == "false") flag = false;
    else if (v == "toggle") flag = !flag.load(); else return false;
    return true;
}

inline bool sourceId(const std::string& idStr, size_t count, size_t& out) {
    double idv = 0;
    if (!parseDouble(idStr, idv) || idv < 0 || idv >= (double)count || idv != (double)(size_t)idv) return false;
    out = (size_t)idv; return true;
}

inline Response handle(const http::Request& r, std::vector<Source>& srcs, const std::string& token, double outHead, double outStream, MasterParams* master = nullptr, Soundboard* sb = nullptr, const UiPage* ui = nullptr, Directory* dir = nullptr, std::mutex* lock = nullptr) {
    if (!r.ok) return err(400, TR("requête illisible", "unreadable request"));
    // 1) d'où vient la requête ? Un programme local (curl, PowerShell, plugin de deck) n'envoie ni Origin ni Sec-Fetch-Site.
    const auto hostIt = r.headers.find("host"), originIt = r.headers.find("origin"), fetchIt = r.headers.find("sec-fetch-site");
    const bool hostOk = hostIt != r.headers.end() && loopbackHost(hostIt->second);
    if (hostIt != r.headers.end() && !hostOk) return err(403, TR("nom d'hôte refusé", "host name refused"));
    if (originIt != r.headers.end() && !(hostOk && http::lower(originIt->second) == "http://" + http::lower(hostIt->second))) return err(403, TR("requêtes venant d'une page web refusées", "requests coming from a web page are refused"));
    if (fetchIt != r.headers.end() && fetchIt->second != "same-origin" && fetchIt->second != "none") return err(403, TR("requêtes venant d'une page web refusées", "requests coming from a web page are refused"));
    // 2) la page du moteur : sans jeton (elle le reçoit dedans), mais seulement par un nom de la machine locale
    if (r.path == "/" || r.path == "/ui") {
        if (!ui) return err(404, TR("interface non disponible", "interface not available"));
        if (r.method != "GET") return err(405, TR("GET seulement", "GET only"));
        if (!hostOk) return err(403, TR("nom d'hôte refusé", "host name refused"));
        if (token.empty() || token.find_first_not_of("0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ") != std::string::npos) return err(500, TR("jeton inutilisable", "unusable token"));
        const bool en = lang::gEnglish.load() && ui->htmlEn && ui->cspEn;
        std::string html = en ? ui->htmlEn : ui->html; const std::string mark = "%%SORIQ_TOKEN%%";
        for (size_t at = html.find(mark); at != std::string::npos; at = html.find(mark, at + token.size())) html.replace(at, mark.size(), token);
        Response p{200, html, "text/html; charset=utf-8", en ? ui->cspEn : ui->csp}; return p;
    }
    if (r.path == "/v1/health") return r.method == "GET" ? Response{200, "{\"ok\":true,\"version\":\"0.7\"}"} : err(405, TR("GET seulement", "GET only"));
    auto it = r.headers.find("x-soriq-token");
    const std::string given = it != r.headers.end() ? it->second : (r.query.count("token") ? r.query.at("token") : "");
    if (token.empty() || given != token) return err(401, TR("jeton manquant ou faux", "missing or wrong token"));
    std::unique_lock<std::mutex> guard; if (lock) guard = std::unique_lock<std::mutex>(*lock);   // la liste des sources peut changer pendant une requête (ajout / retrait)
    auto gone = [&](size_t id) { return srcs[id].removed && srcs[id].removed(); };

    // sources ajoutables : listes, ajout, retrait. Tout est vérifié AVANT d'appeler le moteur ; une requête invalide ne change rien.
    if (r.path == "/v1/devices" || r.path == "/v1/apps") {
        if (r.method != "GET") return err(405, TR("GET seulement", "GET only"));
        const bool dev = r.path == "/v1/devices";
        if (!dir || !(dev ? dir->devices : dir->apps)) return err(404, TR("liste non disponible", "list not available"));
        std::string b = dev ? "{\"devices\":[" : "{\"apps\":[";
        bool first = true;
        for (const Candidate& c : (dev ? dir->devices : dir->apps)()) {
            b += std::string(first ? "" : ",") + "{\"key\":\"" + http::jsonEscape(c.key) + "\",\"name\":\"" + http::jsonEscape(c.name) + "\",\"added\":" + boolean(c.added) + ",\"active\":" + boolean(c.active) + (c.icon.empty() ? "" : ",\"icon\":\"" + http::jsonEscape(c.icon) + "\"") + "}"; first = false;
        }
        return {200, b + "]}"};
    }
    // plugins VST3 du micro : GET /v1/vst ; GET /v1/vst/plugins?rescan=1 ; GET /v1/vst/classes?path=… ; POST /v1/vst/slots/N?path=…&effect=…&effect_name=…|clear=1|retry=1|on=1|0|toggle|head=1|0|toggle ;
    // GET /v1/vst/slots/N/params ; POST /v1/vst/slots/N/param?id=…&v=0..1 ; POST /v1/vst/slots/N/editor?open=1|0 ; POST /v1/vst/folders?add=…|remove=… ; POST /v1/vst/dismiss. Tout est vérifié AVANT d'appeler le moteur.
    if (r.path == "/v1/vst" || r.path.rfind("/v1/vst/", 0) == 0) {
        if (!dir || !dir->vst) return err(404, TR("plugins VST3 non disponibles", "VST3 plugins not available"));
        if (guard.owns_lock()) guard.unlock();                    // un chargement de plugin peut durer plusieurs secondes : les jauges de la page (/v1/state) ne doivent pas attendre
        VstControl& v = *dir->vst;
        auto cleanText = [](const std::string& t) { for (unsigned char ch : t) if (ch < 0x20 || ch == 0x7f) return false; return true; };
        auto okPath = [&](const std::string& t) { return !t.empty() && t.size() <= 520 && cleanText(t) && validUtf8(t); };
        auto flag = [&](const std::string& k, int& out) -> int { if (!r.query.count(k)) return 0; const std::string& x = r.query.at(k); if (x == "1" || x == "true") out = 1; else if (x == "0" || x == "false") out = 0; else if (x == "toggle") out = 2; else return -1; return 1; };
        if (r.path == "/v1/vst") { if (r.method != "GET") return err(405, TR("GET seulement", "GET only")); return {200, v.stateJson()}; }
        if (r.path == "/v1/vst/plugins") {
            if (r.method != "GET") return err(405, TR("GET seulement", "GET only"));
            int rs = 0; const int f = flag("rescan", rs); if (f < 0 || rs == 2) return err(400, TR("rescan invalide (1 ou 0)", "invalid rescan (1 or 0)"));
            return {200, v.pluginsJson(rs == 1)};
        }
        if (r.path == "/v1/vst/classes") {
            if (r.method != "GET") return err(405, TR("GET seulement", "GET only"));
            const std::string p = r.query.count("path") ? r.query.at("path") : "";
            if (!okPath(p)) return err(400, TR("path invalide", "invalid path"));
            std::string e; const std::string j = v.classesJson(p, e); if (!e.empty()) return err(400, e); return {200, j};
        }
        if (r.path == "/v1/vst/dismiss") { if (r.method != "POST") return err(405, TR("POST seulement", "POST only")); v.dismiss(); return {200, v.stateJson()}; }
        if (r.path == "/v1/vst/folders") {
            if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
            const bool hasA = r.query.count("add"), hasR = r.query.count("remove");
            if (hasA == hasR) return err(400, TR("add ou remove (un seul des deux)", "add or remove (only one of them)"));
            const std::string p = r.query.at(hasA ? "add" : "remove");
            if (!okPath(p)) return err(400, TR("dossier invalide", "invalid folder"));
            const std::string e = v.folder(p, hasA); if (!e.empty()) return err(400, e); return {200, v.stateJson()};
        }
        const std::string sp = "/v1/vst/slots/";
        if (r.path.rfind(sp, 0) == 0) {
            std::string rest = r.path.substr(sp.size()), action; const size_t sl = rest.find('/');
            if (sl != std::string::npos) { action = rest.substr(sl + 1); rest = rest.substr(0, sl); }
            double iv = 0; if (!parseDouble(rest, iv) || iv < 0 || iv >= (double)VstControl::kSlots || iv != (double)(int)iv) return err(404, TR("emplacement inconnu (0 à 3)", "unknown slot (0 to 3)"));
            const int slot = (int)iv;
            if (action == "params") { if (r.method != "GET") return err(405, TR("GET seulement", "GET only")); std::string e; const std::string j = v.paramsJson(slot, e); if (!e.empty()) return err(400, e); return {200, j}; }
            if (action == "param") {
                if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
                double idv = 0, val = 0;
                if (!r.query.count("id") || !parseDouble(r.query.at("id"), idv) || idv < 0 || idv > 4294967294.0 || idv != (double)(unsigned long long)idv) return err(400, "id invalide");
                if (!r.query.count("v") || !parseDouble(r.query.at("v"), val)) return err(400, TR("v invalide (0 à 1)", "invalid v (0 to 1)"));
                const std::string e = v.setParam(slot, (unsigned)idv, std::min(1.0, std::max(0.0, val))); if (!e.empty()) return err(400, e); return {200, v.stateJson()};
            }
            if (action == "editor") {
                if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
                int o = 0; const int f = flag("open", o); if (f != 1 || o == 2) return err(400, TR("open invalide (1 ou 0)", "invalid open (1 or 0)"));
                const std::string e = v.editor(slot, o == 1); if (!e.empty()) return err(400, e); return {200, v.stateJson()};
            }
            if (!action.empty()) return err(404, TR("route inconnue", "unknown route"));
            if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
            // tout vérifier d'abord
            int on = -1, head = -1; int f1 = flag("on", on), f2 = flag("head", head);
            if (f1 < 0) return err(400, TR("on invalide (1, 0 ou toggle)", "invalid on (1, 0 or toggle)"));
            if (f2 < 0) return err(400, TR("head invalide (1, 0 ou toggle)", "invalid head (1, 0 or toggle)"));
            std::string path, effName; int effect = 0; const bool hasPath = r.query.count("path"), clear = r.query.count("clear"), retry = r.query.count("retry");
            if (clear && r.query.at("clear") != "1") return err(400, TR("clear invalide (1)", "invalid clear (1)"));
            if (retry && r.query.at("retry") != "1") return err(400, TR("retry invalide (1)", "invalid retry (1)"));
            if (hasPath) {
                path = r.query.at("path"); if (!okPath(path)) return err(400, TR("path invalide", "invalid path"));
                if (r.query.count("effect")) { double d = 0; if (!parseDouble(r.query.at("effect"), d) || d < 0 || d > 999 || d != (double)(int)d) return err(400, TR("effect invalide", "invalid effect")); effect = (int)d; }
                if (r.query.count("effect_name")) { effName = r.query.at("effect_name"); if (!validName(effName)) return err(400, TR("effect_name invalide", "invalid effect_name")); }
            }
            if (!hasPath && !clear && !retry && f1 == 0 && f2 == 0) return err(400, TR("rien à faire (path, clear, retry, on ou head)", "nothing to do (path, clear, retry, on or head)"));
            if ((hasPath ? 1 : 0) + (clear ? 1 : 0) + (retry ? 1 : 0) > 1) return err(400, TR("une seule action à la fois : path, clear ou retry", "one action at a time: path, clear or retry"));
            std::string e;
            if (clear) e = v.clear(slot); else if (retry) e = v.retry(slot); else if (hasPath) e = v.load(slot, path, effect, effName);
            if (e.empty() && f1 == 1) e = v.setOn(slot, on);
            if (e.empty() && f2 == 1) e = v.setHead(slot, head);
            if (!e.empty()) return err(400, e);
            return {200, v.stateJson()};
        }
        return err(404, TR("route inconnue", "unknown route"));
    }
    // ajout automatique : GET /v1/auto_add   POST /v1/auto_add?on=1|0|toggle&forget=firefox.exe|all   (tout est vérifié avant de changer quoi que ce soit)
    if (r.path == "/v1/auto_add") {
        if (!dir || !dir->autoAdd) return err(404, TR("ajout automatique non disponible", "auto-add not available"));
        AutoAdd& a = *dir->autoAdd;
        if (r.method == "GET") return {200, autoAddJson(a)};
        if (r.method != "POST") return err(405, TR("GET ou POST seulement", "GET or POST only"));
        int newOn = -1;
        if (r.query.count("on")) {
            const std::string& v = r.query.at("on");
            if (v == "1" || v == "true") newOn = 1; else if (v == "0" || v == "false") newOn = 0; else if (v == "toggle") newOn = a.on ? 0 : 1; else return err(400, TR("on invalide (1, 0 ou toggle)", "invalid on (1, 0 or toggle)"));
        }
        std::string forget;
        if (r.query.count("forget")) {
            forget = lowerAscii(trimSpaces(r.query.at("forget")));
            if (forget.empty() || !validName(forget)) return err(400, TR("forget invalide", "invalid forget"));
            if (forget != "all" && !a.ignored.count(forget)) return err(404, TR("ce programme n'est pas dans la liste des ignorés", "this program is not in the ignored list"));
        }
        if (newOn >= 0) { a.on = newOn == 1; if (!a.on) a.limit = false; }
        if (forget == "all") a.ignored.clear(); else if (!forget.empty()) a.ignored.erase(forget);
        return {200, autoAddJson(a)};
    }
    // pistes en attente (applications présentes à la fermeture, pas encore revenues) : POST /v1/waiting/forget?name=Spotify.exe
    // fenêtre de l'interface : POST /v1/window/maximize (appelé par la page quand l'animation d'ouverture est finie)
    if (r.path == "/v1/window/maximize") {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        if (!dir || !dir->windowMaximize) return err(404, TR("fenêtre non disponible", "window not available"));
        return {200, std::string("{\"ok\":") + (dir->windowMaximize() ? "true" : "false") + "}"};
    }
    if (r.path == "/v1/waiting/forget") {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        if (!dir || !dir->forgetWaiting || !dir->waitingApps) return err(404, TR("mémoire des pistes non disponible", "track memory not available"));
        const std::string nm = r.query.count("name") ? r.query.at("name") : "";
        if (nm.empty() || !validName(nm)) return err(400, TR("name invalide", "invalid name"));
        if (!dir->forgetWaiting(nm)) return err(404, TR("cette piste n'est pas en attente", "this track is not waiting"));
        return {200, "{\"waiting\":" + waitingJson(dir->waitingApps()) + "}"};
    }
    if (r.path == "/v1/sources/add") {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        if (!dir || !dir->add) return err(404, TR("ajout de source non disponible", "adding sources is not available"));
        const std::string kind = r.query.count("kind") ? r.query.at("kind") : "", key = r.query.count("key") ? r.query.at("key") : "", name = r.query.count("name") ? r.query.at("name") : "";
        if (kind != "device" && kind != "app") return err(400, TR("kind doit valoir device ou app", "kind must be device or app"));
        auto clean = [](const std::string& t) { for (unsigned char ch : t) if (ch < 0x20 || ch == 0x7f) return false; return true; };
        if (key.empty() || key.size() > 300 || !clean(key)) return err(400, TR("key invalide", "invalid key"));
        if (!validName(name)) return err(400, TR("name invalide (64 caractères au plus, sans caractère de contrôle)", "invalid name (64 characters max, no control characters)"));
        if (kind == "app") {
            double pid = 0;
            if (key.size() > 9 || key.find_first_not_of("0123456789") != std::string::npos || !parseDouble(key, pid) || pid <= 4) return err(400, TR("numéro de processus invalide", "invalid process number"));
        }
        size_t alive = 0; for (size_t i = 0; i < srcs.size(); ++i) if (srcs[i].removable && !gone(i)) ++alive;
        if (alive >= dir->maxAdded) return err(400, TR("trop de sources ajoutées (maximum ", "too many sources added (maximum ") + std::to_string(dir->maxAdded) + TR(") : retire-en une d'abord", "): remove one first"));
        const size_t before = srcs.size();
        const std::string e = dir->add(kind, key, name);
        if (!e.empty()) return err(400, e);
        if (srcs.size() != before + 1) return err(500, TR("ajout incohérent", "inconsistent add"));
        if (kind == "app" && dir->autoAdd && dir->apps) for (const Candidate& c : dir->apps()) if (c.key == key) dir->autoAdd->ignored.erase(lowerAscii(c.name));   // tu l'as ajoutée toi-même : elle n'est plus « ignorée »
        return {200, sourceJson(srcs.size() - 1, srcs.back())};
    }
    // renommer une source : POST /v1/sources/N/rename?name=…    icône d'une application : GET /v1/sources/N/icon
    for (const char* suf : {"/rename", "/icon"}) {
        const std::string sf = suf;
        if (r.path.rfind("/v1/sources/", 0) != 0 || r.path.size() <= 12 + sf.size() || !endsWith(r.path, sf)) continue;
        const bool rename = sf == "/rename";
        if (r.method != (rename ? "POST" : "GET")) return err(405, rename ? TR("POST seulement", "POST only") : TR("GET seulement", "GET only"));
        size_t id = 0;
        if (!sourceId(r.path.substr(12, r.path.size() - 12 - sf.size()), srcs.size(), id) || gone(id)) return err(404, TR("source inconnue", "unknown source"));
        if (!rename) {
            const std::string ic = srcs[id].icon ? srcs[id].icon() : "";
            if (ic.empty()) return err(404, TR("pas d'icône", "no icon"));
            return {200, "{\"icon\":\"" + http::jsonEscape(ic) + "\"}"};
        }
        const std::string nm = trimSpaces(r.query.count("name") ? r.query.at("name") : "");
        if (nm.empty() || !validName(nm)) return err(400, TR("nom invalide (1 à 64 caractères, sans caractère de contrôle)", "invalid name (1 to 64 characters, no control characters)"));
        if (srcs[id].origName.empty()) srcs[id].origName = srcs[id].name;
        if (dir && dir->hot) dir->hot->trackRenamed(srcs[id].name, nm);
        srcs[id].name = nm;
        return {200, sourceJson(id, srcs[id])};
    }
    // POST /v1/sources/{id}/switch?key=PROCESSUS : une application qui joue sur un autre processus de son programme (clé donnée par « other » dans /v1/state)
    const std::string swSuffix = "/switch";
    if (r.path.rfind("/v1/sources/", 0) == 0 && r.path.size() > 12 + swSuffix.size() && r.path.compare(r.path.size() - swSuffix.size(), swSuffix.size(), swSuffix) == 0) {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        size_t id = 0;
        if (!sourceId(r.path.substr(12, r.path.size() - 12 - swSuffix.size()), srcs.size(), id) || gone(id)) return err(404, TR("source inconnue", "unknown source"));
        if (!srcs[id].removable || srcs[id].kind != "app") return err(400, TR("seule une application peut changer de processus", "only an app can change process"));
        if (!r.query.count("key")) return err(400, TR("key manquant", "missing key"));
        const std::string k = r.query.at("key");
        if (k.empty() || k.size() > 10 || k.find_first_not_of("0123456789") != std::string::npos) return err(400, TR("key invalide : un numéro de processus", "invalid key: a process number"));
        if (!dir || !dir->retarget) return err(404, TR("changement de processus non disponible", "changing process is not available"));
        const std::string e = dir->retarget(id, k);
        if (!e.empty()) return err(400, e);
        return {200, sourceJson(id, srcs[id])};
    }
    const std::string rmSuffix = "/remove";
    if (r.path.rfind("/v1/sources/", 0) == 0 && r.path.size() > 12 + rmSuffix.size() && r.path.compare(r.path.size() - rmSuffix.size(), rmSuffix.size(), rmSuffix) == 0) {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        size_t id = 0;
        if (!sourceId(r.path.substr(12, r.path.size() - 12 - rmSuffix.size()), srcs.size(), id) || gone(id)) return err(404, TR("source inconnue", "unknown source"));
        if (!srcs[id].removable) return err(400, TR("cette source ne peut pas être retirée", "this source cannot be removed"));
        if (!dir || !dir->remove) return err(404, TR("retrait non disponible", "removal not available"));
        const std::string e = dir->remove(id);
        if (!e.empty()) return err(400, e);
        if (dir->autoAdd && srcs[id].kind == "app" && dir->autoAdd->ignored.size() < AutoAdd::kMaxIgnored)   // retirée à la main : l'ajout automatique ne la rajoute pas tout de suite (elle joue encore !)
            dir->autoAdd->ignored.insert(lowerAscii(srcs[id].origName.empty() ? srcs[id].name : srcs[id].origName));
        return {200, "{\"ok\":true}"};
    }

    if (r.path == "/v1/state") {
        if (r.method != "GET") return err(405, TR("GET seulement", "GET only"));
        std::string b = "{\"sources\":[";
        { bool first = true; for (size_t i = 0; i < srcs.size(); ++i) { if (gone(i)) continue; b += (first ? "" : ",") + sourceJson(i, srcs[i]); first = false; } }
        b += "],\"written_peak\":{\"head\":" + num(outHead) + ",\"stream\":" + num(outStream) + ",\"obs\":" + num(master ? master->obsPeak.load() : 0.0) + "}" + (master ? ",\"master\":" + masterJson(*master) + ",\"load\":{\"head_pct\":" + num(master->loadHeadPct.load()) + ",\"stream_pct\":" + num(master->loadStreamPct.load()) + ",\"process_pct\":" + num(master->loadProcessPct.load()) + ",\"catchups\":" + std::to_string(master->catchups.load()) + "},\"audio_health\":" + audioHealthJson(*master) + ",\"drift\":" + driftJson(srcs, gone) : std::string()) + (dir && dir->lostDevices ? ",\"lost\":" + lostJson(dir->lostDevices()) : std::string()) + (dir && dir->nav && !dir->nav().empty() ? ",\"nav\":" + dir->nav() : std::string()) + (dir && dir->autoAdd ? ",\"auto_add\":" + autoAddJson(*dir->autoAdd) : std::string()) + (dir && dir->waitingApps ? ",\"waiting\":" + waitingJson(dir->waitingApps()) : std::string()) + (dir && dir->vst ? ",\"vst\":" + dir->vst->stateJson() : std::string()) + (dir && !dir->streamName.empty() ? ",\"routing\":" + routingJson(*dir) : std::string()) + (dir && dir->appConfig ? ",\"app_mode\":true" : std::string()) + "}";
        return {200, b};
    }
    const std::string prefix = "/v1/sources/", suffix = "/sends";
    if (r.path.rfind(prefix, 0) == 0 && r.path.size() > prefix.size() + suffix.size() && r.path.compare(r.path.size() - suffix.size(), suffix.size(), suffix) == 0) {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        const std::string idStr = r.path.substr(prefix.size(), r.path.size() - prefix.size() - suffix.size());
        double idv = 0; if (!parseDouble(idStr, idv) || idv < 0 || idv >= (double)srcs.size() || idv != (double)(size_t)idv || gone((size_t)idv)) return err(404, TR("source inconnue", "unknown source"));
        Source& s = srcs[(size_t)idv];
        // on vérifie TOUT avant de modifier quoi que ce soit : une requête invalide ne change rien
        double hd = 0, sd = 0; const bool hasH = r.query.count("head_db"), hasS = r.query.count("stream_db");
        if (hasH && !parseDouble(r.query.at("head_db"), hd)) return err(400, "head_db invalide");
        if (hasS && !parseDouble(r.query.at("stream_db"), sd)) return err(400, "stream_db invalide");
        for (const char* k : {"head_mute", "stream_mute", "solo", "to_stream", "to_obs", "to_vod", "duck"}) if (r.query.count(k)) { const std::string& v = r.query.at(k); if (v != "1" && v != "0" && v != "true" && v != "false" && v != "toggle") return err(400, std::string(k) + TR(" invalide (1, 0 ou toggle)", " invalid (1, 0 or toggle)")); }
        if (hasH) s.sends->headDb = StripSends::clampDb(static_cast<float>(hd));
        if (hasS) s.sends->streamDb = StripSends::clampDb(static_cast<float>(sd));
        if (r.query.count("head_mute")) applyMute(r.query.at("head_mute"), s.sends->headMute);
        if (r.query.count("stream_mute")) applyMute(r.query.at("stream_mute"), s.sends->streamMute);
        if (r.query.count("solo")) applyMute(r.query.at("solo"), s.sends->solo);
        if (r.query.count("to_stream")) applyMute(r.query.at("to_stream"), s.sends->toStream);
        if (r.query.count("to_obs")) applyMute(r.query.at("to_obs"), s.sends->toObs);
        if (r.query.count("to_vod")) applyMute(r.query.at("to_vod"), s.sends->toVod);
        if (r.query.count("duck")) applyMute(r.query.at("duck"), s.sends->duck);
        return {200, sourceJson((size_t)idv, s)};
    }

    // effets d'une source : /v1/sources/{id}/fx?gate_on=1&gate_threshold_db=-45&fx_marker=auto ...
    const std::string fxSuffix = "/fx";
    if (r.path.rfind(prefix, 0) == 0 && r.path.size() > prefix.size() + fxSuffix.size() && r.path.compare(r.path.size() - fxSuffix.size(), fxSuffix.size(), fxSuffix) == 0) {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        size_t id = 0;
        if (!sourceId(r.path.substr(prefix.size(), r.path.size() - prefix.size() - fxSuffix.size()), srcs.size(), id) || gone(id)) return err(404, TR("source inconnue", "unknown source"));
        FxParams* fx = srcs[id].fx;
        if (!fx) return err(404, TR("cette source n'a pas d'effets", "this source has no effects"));
        // tout est vérifié AVANT d'appliquer quoi que ce soit
        std::vector<std::pair<NumSpec, float>> nums; std::vector<std::pair<BoolSpec, std::string>> bools; int marker = 0; bool setMarker = false;
        for (const auto& n : fxNums(*fx)) if (r.query.count(n.name)) {
            double v = 0; if (!parseDouble(r.query.at(n.name), v)) return err(400, std::string(n.name) + " invalide");
            nums.push_back({n, static_cast<float>(std::clamp(v, n.lo, n.hi))});
        }
        for (const auto& b : fxBools(*fx)) if (r.query.count(b.name)) {
            const std::string& v = r.query.at(b.name);
            if (v != "1" && v != "0" && v != "true" && v != "false" && v != "toggle") return err(400, std::string(b.name) + TR(" invalide (1, 0 ou toggle)", " invalid (1, 0 or toggle)"));
            bools.push_back({b, v});
        }
        if (r.query.count("fx_marker")) {
            const std::string& v = r.query.at("fx_marker"); double d = 0;
            if (v == "auto") marker = -1;
            else if (parseDouble(v, d) && d >= 0 && d <= kFxCount && d == (double)(int)d) marker = (int)d;
            else return err(400, TR("fx_marker invalide (auto ou 0 à 3)", "invalid fx_marker (auto or 0 to 3)"));
            setMarker = true;
        }
        for (auto& p : nums) p.first.v->store(p.second);
        for (auto& p : bools) applyMute(p.second, *p.first.v);
        if (setMarker) fx->marker = marker;
        return {200, sourceJson(id, srcs[id])};
    }
    // égaliseur d'une piste : /v1/sources/{id}/teq?teq_on=1&teq_b1_db=6&teq_b1_hz=90 ...  (tout est vérifié avant d'appliquer, comme /fx)
    const std::string teqSuffix = "/teq";
    if (r.path.rfind(prefix, 0) == 0 && r.path.size() > prefix.size() + teqSuffix.size() && r.path.compare(r.path.size() - teqSuffix.size(), teqSuffix.size(), teqSuffix) == 0) {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        size_t id = 0;
        if (!sourceId(r.path.substr(prefix.size(), r.path.size() - prefix.size() - teqSuffix.size()), srcs.size(), id) || gone(id)) return err(404, TR("source inconnue", "unknown source"));
        TrackEqParams* t = srcs[id].teq;
        if (!t) return err(404, TR("cette source n'a pas d'égaliseur", "this source has no equalizer"));
        std::vector<std::pair<NumSpec, float>> nums; std::vector<std::pair<BoolSpec, std::string>> bools;
        for (const auto& n : teqNums(*t)) if (r.query.count(n.name)) {
            double v = 0; if (!parseDouble(r.query.at(n.name), v)) return err(400, std::string(n.name) + " invalide");
            nums.push_back({n, static_cast<float>(std::clamp(v, n.lo, n.hi))});
        }
        for (const auto& b : teqBools(*t)) if (r.query.count(b.name)) {
            const std::string& v = r.query.at(b.name);
            if (v != "1" && v != "0" && v != "true" && v != "false" && v != "toggle") return err(400, std::string(b.name) + TR(" invalide (1, 0 ou toggle)", " invalid (1, 0 or toggle)"));
            bools.push_back({b, v});
        }
        for (auto& p : nums) p.first.v->store(p.second);
        for (auto& p : bools) applyMute(p.second, *p.first.v);
        return {200, sourceJson(id, srcs[id])};
    }
    // redémarrage LÉGER de l'audio (sans relancer le programme) : les flux audio sont fermés puis rouverts, le programme, la page et le jeton restent.
    // POST /v1/audio/restart lance (la réponse arrive tout de suite) ; GET /v1/audio/restart donne l'état.
    if (r.path == "/v1/audio/restart") {
        if (!dir || !dir->restartAudio || !dir->audioRestartStatus) return err(404, TR("redémarrage léger non disponible dans ce moteur", "light restart is not available in this engine"));
        if (r.method == "GET") return {200, dir->audioRestartStatus()};
        if (r.method != "POST") return err(405, TR("GET ou POST seulement", "GET or POST only"));
        dir->restartAudio();
        return {200, "{\"restarting\":true,\"mode\":\"audio\"}"};
    }
    // redémarrage du moteur (même effet que fermer puis relancer à la main : flux audio, priorités et mémoires tout neufs ; réglages et pistes retrouvés) : POST /v1/engine/restart
    if (r.path == "/v1/engine/restart") {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        if (!dir || !dir->restartEngine) return err(404, TR("redémarrage non disponible dans ce moteur", "restart is not available in this engine"));
        dir->restartEngine();
        return {200, "{\"restarting\":true}"};
    }
    // arrêt complet de Soriq (bouton « Quitter Soriq » de la page, comme dans le menu de la zone de notification) : POST /v1/engine/quit
    // langue de la page, des messages et du menu : POST /v1/settings/lang?v=fr|en
    if (r.path == "/v1/settings/lang") {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        const auto v = r.query.find("v");
        if (v == r.query.end() || (v->second != "fr" && v->second != "en")) return err(400, TR("v doit valoir fr ou en", "v must be fr or en"));
        lang::gEnglish = v->second == "en";
        if (dir && dir->saveLanguage) dir->saveLanguage(v->second == "en");
        return {200, std::string("{\"lang\":\"") + v->second + "\"}"};
    }
    if (r.path == "/v1/app/update") {
        if (!dir || !dir->update) return err(404, TR("mise à jour automatique non disponible dans ce moteur", "automatic update is not available in this engine"));
        const auto u = dir->update(r); return {u.first, u.second};
    }
    if (r.path == "/v1/profiles" || r.path.rfind("/v1/profiles/", 0) == 0) {
        if (!dir || !dir->profiles) return err(404, TR("profils non disponibles dans ce moteur", "profiles are not available in this engine"));
        const auto p = dir->profiles(r); return {p.first, p.second};
    }
    if (r.path == "/v1/hotkeys") {           // Réglages > Raccourcis : GET la liste ; POST ?action=&mods=&vk=&key= (vk=0 : retirer)
        if (!dir || !dir->hot) return err(404, TR("raccourcis non disponibles dans ce moteur", "shortcuts are not available in this engine"));
        if (r.method == "GET") return {200, dir->hot->json()};
        if (r.method != "POST") return err(405, TR("GET ou POST seulement", "GET or POST only"));
        double mods = 0, vk = 0;
        if (!r.query.count("action") || !r.query.count("vk") || !parseDouble(r.query.at("vk"), vk) || vk < 0 || vk > 254 || (r.query.count("mods") && (!parseDouble(r.query.at("mods"), mods) || mods < 0 || mods > 15))) return err(400, TR("raccourci invalide", "invalid shortcut"));
        const std::string bad = dir->hot->set(r.query.at("action"), static_cast<unsigned>(mods), static_cast<unsigned>(vk), r.query.count("key") ? r.query.at("key") : std::string());
        if (!bad.empty()) return err(400, bad);
        return {200, dir->hot->json()};
    }
    if (r.path == "/v1/hotkeys/capture") {   // la page saisit une combinaison : on relâche les raccourcis (repris seuls après 15 s)
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        if (!dir || !dir->hot) return err(404, TR("raccourcis non disponibles dans ce moteur", "shortcuts are not available in this engine"));
        const bool on = r.query.count("on") && r.query.at("on") == "1";
        dir->hot->setCapture(on);
        return {200, std::string("{\"capture\":") + (on ? "true" : "false") + "}"};
    }
    if (r.path == "/v1/engine/quit") {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        if (!dir || !dir->quitEngine) return err(404, TR("arrêt non disponible dans ce moteur", "quit is not available in this engine"));
        dir->quitEngine();
        return {200, "{\"quitting\":true}"};
    }
    // réglages de démarrage (soriq.ini) : GET /v1/app/config ; POST /v1/app/config?micro=…&casque=…&stream=…&port=…&auto_open=0|1&autostart=0|1 (les changements de périphérique ou de port prennent effet au redémarrage du moteur)
    if (r.path == "/v1/app/config") {
        if (!dir || !dir->appConfig) return err(404, TR("réglages de démarrage non disponibles dans ce moteur", "startup settings are not available in this engine"));
        if (r.method == "GET") return {200, dir->appConfig()};
        if (r.method != "POST") return err(405, TR("GET ou POST seulement", "GET or POST only"));
        if (!dir->appConfigSet) return err(404, TR("réglages de démarrage non modifiables", "startup settings cannot be changed"));
        const std::string e = dir->appConfigSet(r.query);
        if (!e.empty()) return err(400, e);
        return {200, dir->appConfig()};
    }
    // remise à zéro des compteurs de santé audio (bouton de la page) : POST /v1/audio_health/reset
    if (r.path == "/v1/audio_health/reset") {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        if (!master) return err(404, TR("pas de réglages généraux", "no general settings"));
        master->healthHead.resetCounters(); master->healthStream.resetCounters(); master->catchups = 0;
        return {200, audioHealthJson(*master)};
    }
    // limiteur et volume général des sorties : /v1/master?limiter_on=1&limiter_ceiling_db=-1&out_head_db=0&out_stream_db=0
    if (r.path == "/v1/master") {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        if (!master) return err(404, TR("pas de réglages généraux", "no general settings"));
        double c = 0, oh = 0, os = 0, oo = 0; const bool hasC = r.query.count("limiter_ceiling_db"), hasOH = r.query.count("out_head_db"), hasOS = r.query.count("out_stream_db"), hasOO = r.query.count("out_obs_db");
        if (hasC && !parseDouble(r.query.at("limiter_ceiling_db"), c)) return err(400, "limiter_ceiling_db invalide");
        if (hasOH && !parseDouble(r.query.at("out_head_db"), oh)) return err(400, "out_head_db invalide");
        if (hasOS && !parseDouble(r.query.at("out_stream_db"), os)) return err(400, "out_stream_db invalide");
        if (hasOO && !parseDouble(r.query.at("out_obs_db"), oo)) return err(400, "out_obs_db invalide");
        if (r.query.count("limiter_on")) { const std::string& v = r.query.at("limiter_on"); if (v != "1" && v != "0" && v != "true" && v != "false" && v != "toggle") return err(400, TR("limiter_on invalide (1, 0 ou toggle)", "invalid limiter_on (1, 0 or toggle)")); }
        double hbd = 0, hbh = 0, hlp = 0; const bool hasHbd = r.query.count("head_bass_db"), hasHbh = r.query.count("head_bass_hz"), hasHlp = r.query.count("head_level_pct");
        if (hasHbd && !parseDouble(r.query.at("head_bass_db"), hbd)) return err(400, "head_bass_db invalide");
        if (hasHbh && !parseDouble(r.query.at("head_bass_hz"), hbh)) return err(400, "head_bass_hz invalide");
        if (hasHlp && !parseDouble(r.query.at("head_level_pct"), hlp)) return err(400, TR("head_level_pct invalide", "invalid head_level_pct"));
        for (const char* k : {"head_bass_on", "head_level_on"}) if (r.query.count(k)) { const std::string& v = r.query.at(k); if (v != "1" && v != "0" && v != "true" && v != "false" && v != "toggle") return err(400, std::string(k) + TR(" invalide (1, 0 ou toggle)", " invalid (1, 0 or toggle)")); }
        double dd = 0, dt = 0, dr = 0; const bool hasDd = r.query.count("duck_db"), hasDt = r.query.count("duck_threshold_db"), hasDr = r.query.count("duck_release_ms");
        if (hasDd && !parseDouble(r.query.at("duck_db"), dd)) return err(400, "duck_db invalide");
        if (hasDt && !parseDouble(r.query.at("duck_threshold_db"), dt)) return err(400, "duck_threshold_db invalide");
        if (hasDr && !parseDouble(r.query.at("duck_release_ms"), dr)) return err(400, "duck_release_ms invalide");
        for (const char* k : {"duck_on", "duck_head"}) if (r.query.count(k)) { const std::string& v = r.query.at(k); if (v != "1" && v != "0" && v != "true" && v != "false" && v != "toggle") return err(400, std::string(k) + TR(" invalide (1, 0 ou toggle)", " invalid (1, 0 or toggle)")); }
        if (hasDd) master->duck.db = static_cast<float>(std::clamp(dd, 3.0, 30.0));
        if (hasDt) master->duck.thresholdDb = static_cast<float>(std::clamp(dt, -60.0, -10.0));
        if (hasDr) master->duck.releaseMs = static_cast<float>(std::clamp(dr, 100.0, 3000.0));
        if (r.query.count("duck_on")) applyMute(r.query.at("duck_on"), master->duck.on);
        if (r.query.count("duck_head")) applyMute(r.query.at("duck_head"), master->duck.head);
        if (hasC) master->ceilingDb = static_cast<float>(std::clamp(c, -12.0, 0.0));
        if (hasOH) master->outHeadDb = static_cast<float>(std::clamp(oh, -60.0, 12.0));
        if (hasOS) master->outStreamDb = static_cast<float>(std::clamp(os, -60.0, 12.0));
        if (hasOO) master->outObsDb = static_cast<float>(std::clamp(oo, -60.0, 12.0));
        if (r.query.count("limiter_on")) applyMute(r.query.at("limiter_on"), master->limiterOn);
        if (hasHbd) master->head.bassDb = static_cast<float>(std::clamp(hbd, 0.0, static_cast<double>(kHbBassMaxDb)));
        if (hasHbh) master->head.bassHz = static_cast<float>(std::clamp(hbh, static_cast<double>(kHbBassMinHz), static_cast<double>(kHbBassMaxHz)));
        if (hasHlp) master->head.levelPct = static_cast<float>(std::clamp(hlp, 0.0, 100.0));
        if (r.query.count("head_bass_on")) applyMute(r.query.at("head_bass_on"), master->head.bassOn);
        if (r.query.count("head_level_on")) applyMute(r.query.at("head_level_on"), master->head.levelOn);
        return {200, masterJson(*master)};
    }

    // soundboard : GET /v1/pads ; POST /v1/pads/{id}/play?mode=restart|toggle|ignore ; /stop ; /settings?gain_db=&to_head=&to_stream=&to_obs=&loop= ; POST /v1/pads/{id}/rename?name= ; /remove ; POST /v1/pads/upload?name= (corps = WAV) ; POST /v1/pads/stop_all
    if (r.path == "/v1/pads") {
        if (r.method != "GET") return err(405, TR("GET seulement", "GET only"));
        std::string b = "{\"pads\":["; bool first = true;
        if (sb) for (size_t i = 0; i < sb->size(); ++i) if (sb->has(i)) { b += (first ? "" : ",") + padJson(i, sb->pad(i), sb->nameOf(i)); first = false; }
        b += "]";
        b += std::string(",\"obs_on\":") + boolean(master && master->obsOn.load());   // la sortie Live existe : les touches de deck savent s'il faut proposer « Live »
        if (sb && dir && !dir->padsDir.empty()) b += ",\"can_add\":true,\"max\":" + std::to_string(Soundboard::kMaxPads);
        return {200, b + "}"};
    }
    if (r.path == "/v1/pads/stop_all") {
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        if (!sb) return err(404, TR("pas de soundboard", "no soundboard"));
        sb->stopAll();
        return {200, "{\"command\":\"stop_all\"}"};
    }
    if (r.path == "/v1/pads/upload") {                      // POST /v1/pads/upload?name=…  (corps = un fichier WAV) : ajoute un son à chaud
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        if (!sb || !dir || dir->padsDir.empty()) return err(404, TR("pas de dossier de sons", "no sounds folder"));
        if (r.body.empty()) return err(400, TR("son manquant ou trop gros (40 Mo au plus)", "sound missing or too large (40 MB max)"));
        const PadOp op = addPadFromWav(*sb, dir->padsDir, r.query.count("name") ? r.query.at("name") : "Son", r.body);
        if (!op.ok) return err(400, op.error);
        return {200, "{\"pad\":" + padJson(static_cast<size_t>(op.id), sb->pad(static_cast<size_t>(op.id)), op.name) + "}"};
    }
    const std::string padPrefix = "/v1/pads/";
    if (r.path.rfind(padPrefix, 0) == 0) {
        const std::string rest = r.path.substr(padPrefix.size());
        const size_t slash = rest.find('/');
        if (slash == std::string::npos) return err(404, TR("route inconnue", "unknown route"));
        const std::string action = rest.substr(slash + 1);
        if (action != "play" && action != "stop" && action != "settings" && action != "rename" && action != "remove") return err(404, TR("route inconnue", "unknown route"));
        if (r.method != "POST") return err(405, TR("POST seulement", "POST only"));
        size_t id = 0;
        if (!sb || !sourceId(rest.substr(0, slash), sb->size(), id) || !sb->has(id)) return err(404, TR("pad inconnu", "unknown pad"));
        const std::string padsDir = dir ? dir->padsDir : std::string();
        if (action == "rename") {
            if (!r.query.count("name")) return err(400, TR("name manquant", "missing name"));
            const std::string before = sb->nameOf(id);
            const PadOp op = renamePad(*sb, padsDir, id, r.query.at("name"));
            if (!op.ok) return err(400, op.error);
            if (dir && dir->hot) dir->hot->padRenamed(before, op.name);
            return {200, "{\"pad\":" + padJson(id, sb->pad(id), op.name) + "}"};
        }
        if (action == "remove") {
            const PadOp op = removePad(*sb, padsDir, id);
            if (!op.ok) return err(400, op.error);
            if (dir && dir->hot) dir->hot->padRemoved(op.name);
            return {200, "{\"command\":\"remove\",\"id\":" + std::to_string(id) + ",\"name\":\"" + http::jsonEscape(op.name) + "\"}"};
        }
        Pad& pad = sb->pad(id);
        if (action == "settings") {
            double g = 0; const bool hasG = r.query.count("gain_db");
            if (hasG && !parseDouble(r.query.at("gain_db"), g)) return err(400, "gain_db invalide");
            for (const char* k : {"to_head", "to_stream", "to_obs", "loop"}) if (r.query.count(k)) { const std::string& v = r.query.at(k); if (v != "1" && v != "0" && v != "true" && v != "false" && v != "toggle") return err(400, std::string(k) + TR(" invalide (1, 0 ou toggle)", " invalid (1, 0 or toggle)")); }
            if (hasG) pad.gainDb = static_cast<float>(std::clamp(g, -90.0, 60.0));
            if (r.query.count("to_head")) applyMute(r.query.at("to_head"), pad.toHead);
            if (r.query.count("to_stream")) applyMute(r.query.at("to_stream"), pad.toStream);
            if (r.query.count("to_obs")) applyMute(r.query.at("to_obs"), pad.toObs);
            if (r.query.count("loop")) applyMute(r.query.at("loop"), pad.loop);
            return {200, padJson(id, pad, sb->nameOf(id))};
        }
        std::string cmd = action;
        if (action == "play") {
            const std::string mode = r.query.count("mode") ? r.query.at("mode") : "restart";
            if (mode != "restart" && mode != "toggle" && mode != "ignore") return err(400, TR("mode invalide (restart, toggle ou ignore)", "invalid mode (restart, toggle or ignore)"));
            const bool playing = pad.playing();
            if (mode == "toggle" && playing) { sb->stop(id); cmd = "stop"; }
            else if (mode == "ignore" && playing) cmd = "none";
            else sb->play(id);
        } else sb->stop(id);
        return {200, "{\"command\":\"" + cmd + "\",\"pad\":" + padJson(id, pad, sb->nameOf(id)) + "}"};
    }
    return err(404, TR("route inconnue", "unknown route"));
}

}  // namespace soriq::api
