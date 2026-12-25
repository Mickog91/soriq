// Le « rack » VST3 du micro (v0.18) : 4 emplacements en série, entre les effets natifs (gate, égaliseur, compresseur) et l'écho / la réverb.
//   - STREAM : toujours (si l'emplacement est allumé) ;  CASQUE : seulement si « l'entendre dans le casque aussi » est coché (une 2e instance du plugin,
//     avec la latence que le plugin annonce). Le casque normal reste direct, sans plugin, à latence nulle.
//   - Un seul « fil principal VST3 » fait tout ce qui touche à la vie d'un plugin (chargement, état, fenêtre, déchargement) ; le fil audio ne fait que traiter.
//     Sous Windows c'est le fil qui tourne la boucle de messages (les plugins qui ont une fenêtre l'exigent).
//   - Un plugin n'est jamais chargé « à l'aveugle » : un processus à part l'examine d'abord (prober) ; s'il plante, le moteur et le stream continuent.
//     Si un plugin plante quand même le moteur, un repère écrit avant le chargement l'indique au lancement suivant : il n'est PAS rechargé tout seul.
// Portable : testé sous Linux avec de vrais plugins VST3 (compilés depuis le SDK de Steinberg).
#pragma once
#include "lang.hpp"
#include <chrono>
#include <condition_variable>
#include <deque>
#include <fstream>
#include <future>
#include <memory>
#include <mutex>
#include <thread>
#include "api.hpp"
#include "settings.hpp"
#include "vst3host.hpp"

namespace soriq::vst {

inline std::string cleanLine(std::string t) { for (char& c : t) if (c == '\t' || c == '\n' || c == '\r') c = ' '; return t; }
inline int selectEffect(const std::vector<ClassInfo>& fx, int idx, const std::string& name) {
    if (!name.empty()) for (size_t i = 0; i < fx.size(); ++i) if (fx[i].name == name) return (int)i;
    return idx >= 0 && idx < (int)fx.size() ? idx : 0;
}
inline bool writeFileAtomic(const std::string& path, const std::string& data) {
    const std::string tmp = path + ".tmp";
    { std::ofstream f(pathFromUtf8(tmp), std::ios::binary | std::ios::trunc); if (!f) return false; f.write(data.data(), (std::streamsize)data.size()); if (!f) return false; }
    std::error_code ec; fs::rename(pathFromUtf8(tmp), pathFromUtf8(path), ec);
    if (ec) { fs::remove(pathFromUtf8(path), ec); ec.clear(); fs::rename(pathFromUtf8(tmp), pathFromUtf8(path), ec); }
    return !ec;
}
inline bool readFile(const std::string& path, std::string& out, size_t maxBytes = 64u << 20) {
    std::ifstream f(pathFromUtf8(path), std::ios::binary); if (!f) return false;
    out.assign((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    return out.size() <= maxBytes;
}

// Corps du processus « examen » (soriq_engine --vst-probe …) : charge le fichier, écrit le résultat dans outFile. Un plantage ici ne touche pas le moteur.
//   mode 0 : crée le plugin et dit s'il est utilisable → « OK<TAB>nom<TAB>éditeur<TAB>latence<TAB>entrées<TAB>sorties<TAB>réglages<TAB>fenêtre » ou « ERR<TAB>message »
//   mode 1 : liste les effets du fichier → une ligne « E<TAB>n°<TAB>nom<TAB>éditeur<TAB>catégories » par effet
inline int probeMain(const std::string& path, int mode, int effect, const std::string& effName, double sr, const std::string& outFile) {
    std::string txt, err;
    auto m = Module::load(path, err);
    if (!m) txt = "ERR\t" + cleanLine(err) + "\n";
    else {
        const auto fx = m->effects();
        if (fx.empty()) txt = TR("ERR\taucun effet audio dans ce fichier\n", "ERR\tno audio effect in this file\n");
        else if (mode == 1) { for (size_t i = 0; i < fx.size(); ++i) txt += "E\t" + std::to_string(i) + "\t" + cleanLine(fx[i].name) + "\t" + cleanLine(fx[i].vendor) + "\t" + cleanLine(fx[i].sub) + "\n"; }
        else {
            auto in = Instance::create(m, selectEffect(fx, effect, effName), sr, "", err);
            if (!in) txt = "ERR\t" + cleanLine(err) + "\n";
            else txt = "OK\t" + cleanLine(in->info().name) + "\t" + cleanLine(in->info().vendor) + "\t" + std::to_string(in->latencySamples()) + "\t" + std::to_string(in->inChannels()) + "\t" + std::to_string(in->outChannels()) + "\t" + std::to_string(in->params().size()) + "\t" + (in->hasEditor() ? "1" : "0") + "\n";
        }
    }
    return writeFileAtomic(outFile, txt) ? 0 : 3;
}

struct RackOptions {
    double sampleRate = 48000;
    std::string dir;                                // dossier des fichiers soriq-vst*.txt / .bin, avec le séparateur final
    std::vector<std::string> defaultDirs;           // dossiers de plugins habituels de la machine
    // Examine un fichier dans un processus à part. mode 0 : « peut-il se charger ? » ; mode 1 : liste de ses effets. Renvoie « » si tout va bien (out = le résultat), sinon le message d'erreur.
    std::function<std::string(const std::string& path, int mode, int effect, const std::string& effectName, std::string& out)> prober;
};

class Rack : public api::VstControl {
public:
    static constexpr int kN = api::VstControl::kSlots;
    explicit Rack(RackOptions o) : o_(std::move(o)) {}
    ~Rack() override { shutdown(); }

    // ── l'hôte (moteur Windows, serveur de test) : sa boucle appelle drain() et tick() sur LE fil principal VST3, et wake() la réveille.
    std::function<void()> wake;
    std::function<std::string(int slot, Instance* inst, bool open)> editorHook;   // ouvre / ferme la fenêtre du plugin ; appelé sur le fil principal ; « » = fait
    std::function<void(int slot)> closeEditorHook;                                // ferme la fenêtre si elle est ouverte (avant de décharger le plugin)

    void post(std::function<void()> f) {
        { std::lock_guard<std::mutex> l(qMx_); if (stopping_) return; q_.push_back(std::move(f)); }
        cv_.notify_one(); if (wake) wake();
    }
    void drain() {
        for (;;) { std::function<void()> f; { std::lock_guard<std::mutex> l(qMx_); if (q_.empty()) return; f = std::move(q_.front()); q_.pop_front(); } f(); }
    }
    // Exécute fn sur le fil principal et attend son résultat (au plus ms) ; faux si le fil est occupé (chargement long) : fn s'exécutera quand même plus tard.
    template <class R> bool call(std::function<R()> fn, R& out, int ms = 8000) {
        auto pr = std::make_shared<std::promise<R>>(); auto fu = pr->get_future();
        post([pr, fn] { try { pr->set_value(fn()); } catch (...) { try { pr->set_exception(std::current_exception()); } catch (...) {} } });
        if (fu.wait_for(std::chrono::milliseconds(ms)) != std::future_status::ready) return false;
        try { out = fu.get(); } catch (...) { return false; }
        return true;
    }
    // Fil principal « simple » (tests, serveur Linux). Le moteur Windows n'en lance pas : il fait tourner drain() / tick() dans sa boucle de messages.
    void startThread() {
        if (th_.joinable()) return;
        stopThread_ = false;
        th_ = std::thread([this] {
            while (!stopThread_) { { std::unique_lock<std::mutex> l(qMx_); cv_.wait_for(l, std::chrono::milliseconds(150), [&] { return stopThread_.load() || !q_.empty(); }); } drain(); tick(); }
            drain();
        });
    }
    void stopThread() { stopThread_ = true; cv_.notify_all(); if (th_.joinable()) th_.join(); }

    // ── fil AUDIO : path 0 = stream, 1 = casque. Rien à faire (aucun verrou pris) tant qu'aucun plugin n'est allumé.
    void process(int path, float* mono, int n) {
        for (int i = 0; i < kN; ++i) {
            Slot& s = slots_[i];
            if (!s.active[path].load(std::memory_order_acquire)) continue;
            std::unique_lock<std::mutex> lk(s.mx[path], std::try_to_lock);
            if (!lk.owns_lock()) continue;                  // plugin en cours de remplacement : ce bloc reste tel quel
            if (s.inst[path]) s.inst[path]->process(mono, n);
        }
    }

    // ── lecture de la sauvegarde au lancement : remet les emplacements ; les chargements se font en arrière-plan sur le fil principal.
    void loadConfig() {
        std::string txt, marker;
        const bool has = !o_.dir.empty() && readFile(configPath(), txt, 1 << 20);
        if (!o_.dir.empty() && readFile(markerPath(), marker, 4096)) {
            std::error_code ec; fs::remove(pathFromUtf8(markerPath()), ec);
            const size_t t = marker.find('\t'); crashSlot_ = t == std::string::npos ? -1 : std::atoi(marker.substr(0, t).c_str()); crashPath_ = t == std::string::npos ? marker : marker.substr(t + 1);
            while (!crashPath_.empty() && (crashPath_.back() == '\n' || crashPath_.back() == '\r')) crashPath_.pop_back();
            std::lock_guard<std::mutex> l(ctlMx_); notice_ = TR("Le plugin « ", "The plugin “ ") + stemOf(crashPath_) + TR(" » a fait planter le moteur au dernier lancement : il n'a pas été rechargé. Tu peux réessayer ou le retirer.", " ” crashed the engine at the last launch: it was not reloaded. You can try again or remove it.");
        }
        struct Todo { int slot; uint64_t gen; std::string path, effName; int eff; std::string state; };
        std::vector<Todo> todo;
        static const std::string hNew = "SORIQ-VST 1\n", hOld = "KANALO-VST 1\n";   // hOld : fichier d'une version installée sous le premier nom de travail
        const size_t hLen = !has ? 0 : txt.compare(0, hNew.size(), hNew) == 0 ? hNew.size() : txt.compare(0, hOld.size(), hOld) == 0 ? hOld.size() : 0;
        if (hLen > 0) {
            size_t i = hLen; int dirs = 0;
            while (i < txt.size()) {
                size_t e = txt.find('\n', i); if (e == std::string::npos) e = txt.size();
                std::vector<std::string> f; size_t a = i;
                while (true) { const size_t t = txt.find('\t', a); if (t == std::string::npos || t >= e) { f.push_back(txt.substr(a, e - a)); break; } f.push_back(txt.substr(a, t - a)); a = t + 1; }
                i = e + 1;
                if (f[0] == "dir" && f.size() == 2 && dirs < kMaxUserDirs) { const std::string d = settings::dec(f[1]); if (!d.empty() && d.size() <= 520) { std::lock_guard<std::mutex> l(ctlMx_); userDirs_.push_back(d); ++dirs; } }
                else if (f[0] == "slot" && f.size() == 7) {
                    const int n = std::atoi(f[1].c_str()); if (n < 0 || n >= kN || (f[2] != "0" && f[2] != "1") || (f[3] != "0" && f[3] != "1")) continue;
                    Slot& s = slots_[n]; const std::string path = settings::dec(f[4]); if (path.empty() || path.size() > 520) continue;
                    s.on = f[2] == "1"; s.head = f[3] == "1";
                    std::lock_guard<std::mutex> l(ctlMx_);
                    s.path = path; s.effName = settings::dec(f[5]); s.effIndex = std::max(0, std::min(999, std::atoi(f[6].c_str()))); s.file = stemOf(path); s.name = s.effName.empty() ? s.file : s.effName;
                    if (n == crashSlot_ || path == crashPath_) { s.state = "error"; s.error = TR("a fait planter le moteur au dernier lancement : pas rechargé", "crashed the engine at the last launch: not reloaded"); s.crashed = true; }
                    else { s.state = "loading"; s.gen++; Todo t{n, s.gen, path, s.effName, s.effIndex, ""}; std::string bin; if (readFile(statePath(n), bin)) t.state = bin; todo.push_back(t); }
                }
            }
        }
        for (const Todo& t : todo) post([this, t] { doLoad(t.slot, t.gen, t.path, t.eff, t.effName, t.state); });
    }

    // ── fil principal : appelé souvent (toutes les ~150 ms). Surveille les plugins et sauvegarde leur état quand l'utilisateur l'a changé.
    void tick() {
        if (stopping_) return;
        for (int i = 0; i < kN; ++i) {
            Slot& s = slots_[i]; Instance* in = s.inst[0].get(); if (!in) continue;
            if (in->handler().latencyChanged.exchange(false)) { in->refreshLatency(); std::lock_guard<std::mutex> l(ctlMx_); s.latency = in->latencySamples(); }
            if (in->handler().valuesChanged.exchange(false)) { in->syncFromController(); if (s.inst[1]) for (const auto& p : in->params()) { double v; if (in->getParam(p.id, v)) s.inst[1]->setParam(p.id, v); } }
            if (in->handler().dirty.exchange(false)) stateDirty_ = true;
        }
        const auto now = std::chrono::steady_clock::now();
        if (stateDirty_ && now - lastSave_ > std::chrono::seconds(2)) { stateDirty_ = false; lastSave_ = now; saveStates(); }
    }

    // Décharge tout, enregistre, arrête le fil. Sûr à appeler plusieurs fois.
    void shutdown() {
        if (down_.exchange(true)) return;
        auto work = [this] { saveStates(); saveConfig(); for (int i = 0; i < kN; ++i) unloadSlot(i); };
        if (th_.joinable()) { bool d = false; call<bool>([&work] { work(); return true; }, d, 20000); stopping_ = true; stopThread(); }
        else { drain(); stopping_ = true; work(); }
    }

    // ═════════════ api::VstControl (appelé par les fils HTTP) ═════════════
    std::string stateJson() override {
        std::lock_guard<std::mutex> l(ctlMx_);
        std::string j = "{\"max\":" + std::to_string(kN) + ",\"notice\":\"" + http::jsonEscape(notice_) + "\",\"dirs\":[";
        bool first = true;
        for (const std::string& d : o_.defaultDirs) { j += (first ? "" : ",") + std::string("{\"path\":\"") + http::jsonEscape(d) + "\",\"user\":false}"; first = false; }
        for (const std::string& d : userDirs_) { j += (first ? "" : ",") + std::string("{\"path\":\"") + http::jsonEscape(d) + "\",\"user\":true}"; first = false; }
        j += "],\"slots\":[";
        for (int i = 0; i < kN; ++i) j += (i ? "," : "") + slotJson(i);
        return j + "]}";
    }
    std::string pluginsJson(bool rescan) override {
        const auto list = scan(rescan);
        std::string j = "{\"plugins\":[";
        for (size_t i = 0; i < list.size(); ++i) j += (i ? "," : "") + std::string("{\"path\":\"") + http::jsonEscape(list[i].path) + "\",\"name\":\"" + http::jsonEscape(list[i].name) + "\"}";
        return j + "]}";
    }
    std::string classesJson(const std::string& path, std::string& err) override {
        const std::string p = known(path); if (p.empty()) { err = TR("ce fichier n'est pas dans la liste des plugins", "this file is not in the plugin list"); return ""; }
        std::string out, e;
        if (o_.prober) e = o_.prober(p, 1, 0, "", out);
        else { bool ok = call<std::string>([this, p, &out]() -> std::string { std::string er; auto m = Module::load(p, er); if (!m) return er; const auto fx = m->effects(); for (size_t i = 0; i < fx.size(); ++i) out += "E\t" + std::to_string(i) + "\t" + cleanLine(fx[i].name) + "\t" + cleanLine(fx[i].vendor) + "\t" + cleanLine(fx[i].sub) + "\n"; return ""; }, e); if (!ok) e = TR("le moteur VST3 est occupé, réessaie dans un instant", "the VST3 engine is busy, try again in a moment"); }
        if (!e.empty()) { err = e; return ""; }
        std::string j = "{\"classes\":["; bool first = true; size_t at = 0;
        while (at < out.size()) {
            size_t nl = out.find('\n', at); if (nl == std::string::npos) nl = out.size();
            std::vector<std::string> f; size_t a = at; while (true) { const size_t t = out.find('\t', a); if (t == std::string::npos || t >= nl) { f.push_back(out.substr(a, nl - a)); break; } f.push_back(out.substr(a, t - a)); a = t + 1; }
            at = nl + 1;
            if (f.size() >= 3 && f[0] == "E") { j += (first ? "" : ",") + std::string("{\"index\":") + f[1] + ",\"name\":\"" + http::jsonEscape(f[2]) + "\",\"vendor\":\"" + http::jsonEscape(f.size() > 3 ? f[3] : "") + "\",\"sub\":\"" + http::jsonEscape(f.size() > 4 ? f[4] : "") + "\"}"; first = false; }
            else if (f[0] == "ERR" && f.size() >= 2) { err = f[1]; return ""; }
        }
        return j + "]}";
    }
    std::string load(int slot, const std::string& path, int effect, const std::string& effectName) override {
        if (slot < 0 || slot >= kN) return TR("emplacement inconnu", "unknown slot");
        const std::string p = known(path); if (p.empty()) return TR("ce plugin n'est pas dans la liste (ajoute son dossier, ou actualise la liste)", "this plugin is not in the list (add its folder, or refresh the list)");
        uint64_t g;
        { std::lock_guard<std::mutex> l(ctlMx_); Slot& s = slots_[slot]; g = ++s.gen; s.state = "loading"; s.error.clear(); s.crashed = false; s.path = p; s.effIndex = effect; s.effName = effectName; s.file = stemOf(p); s.name = effectName.empty() ? s.file : effectName; s.vendor.clear(); s.hasEditor = false; s.nParams = 0; s.latency = 0; s.headReady = false; notice_.clear(); }
        post([this, slot, g, p, effect, effectName] { doLoad(slot, g, p, effect, effectName, ""); });
        return "";
    }
    std::string clear(int slot) override {
        if (slot < 0 || slot >= kN) return TR("emplacement inconnu", "unknown slot");
        { std::lock_guard<std::mutex> l(ctlMx_); Slot& s = slots_[slot]; ++s.gen; s.state = "empty"; s.error.clear(); s.path.clear(); s.name.clear(); s.file.clear(); s.vendor.clear(); s.effName.clear(); s.effIndex = 0; s.crashed = false; s.hasEditor = false; s.nParams = 0; s.latency = 0; s.headReady = false; s.editorOpen = false; notice_.clear(); }
        post([this, slot] { unloadSlot(slot); std::error_code ec; fs::remove(pathFromUtf8(statePath(slot)), ec); slots_[slot].savedState.clear(); saveConfig(); });
        return "";
    }
    std::string retry(int slot) override {
        if (slot < 0 || slot >= kN) return TR("emplacement inconnu", "unknown slot");
        std::string p, en; int ei; uint64_t g;
        { std::lock_guard<std::mutex> l(ctlMx_); Slot& s = slots_[slot]; if (s.path.empty()) return TR("emplacement vide", "empty slot"); if (s.state == "loading") return ""; p = s.path; en = s.effName; ei = s.effIndex; g = ++s.gen; s.state = "loading"; s.error.clear(); s.crashed = false; notice_.clear(); }
        post([this, slot, g, p, ei, en] { std::string st; readFile(statePath(slot), st); doLoad(slot, g, p, ei, en, st); });
        return "";
    }
    std::string setOn(int slot, int v) override {
        if (slot < 0 || slot >= kN) return TR("emplacement inconnu", "unknown slot");
        Slot& s = slots_[slot]; s.on = v == 2 ? !s.on.load() : v == 1;
        post([this, slot] { updateActive(slot); saveConfig(); });
        return "";
    }
    std::string setHead(int slot, int v) override {
        if (slot < 0 || slot >= kN) return TR("emplacement inconnu", "unknown slot");
        Slot& s = slots_[slot]; s.head = v == 2 ? !s.head.load() : v == 1;
        post([this, slot] { if (slots_[slot].head.load()) ensureHead(slot); else dropHead(slot); updateActive(slot); saveConfig(); });
        return "";
    }
    std::string paramsJson(int slot, std::string& err) override {
        if (slot < 0 || slot >= kN) { err = TR("emplacement inconnu", "unknown slot"); return ""; }
        struct R { std::string err, json; } r;
        const bool ok = call<R>([this, slot]() -> R {
            R o; Instance* in = slots_[slot].inst[0].get(); if (!in) { o.err = TR("aucun plugin chargé dans cet emplacement", "no plugin loaded in this slot"); return o; }
            o.json = "{\"params\":[";
            size_t n = 0;
            for (const ParamDesc& p : in->params()) {
                if (n >= 400) break;
                double v = 0; in->getParam(p.id, v);
                o.json += (n ? "," : "") + std::string("{\"id\":") + std::to_string(p.id) + ",\"title\":\"" + http::jsonEscape(p.title) + "\",\"units\":\"" + http::jsonEscape(p.units) + "\",\"v\":" + api::num(v) + ",\"text\":\"" + http::jsonEscape(in->paramText(p.id, v)) + "\",\"steps\":" + std::to_string(p.steps) + "}";
                ++n;
            }
            o.json += "]}"; return o;
        }, r);
        if (!ok) { err = TR("le moteur VST3 est occupé, réessaie dans un instant", "the VST3 engine is busy, try again in a moment"); return ""; }
        if (!r.err.empty()) { err = r.err; return ""; }
        return r.json;
    }
    std::string setParam(int slot, unsigned id, double v) override {
        if (slot < 0 || slot >= kN) return TR("emplacement inconnu", "unknown slot");
        std::string r;
        const bool ok = call<std::string>([this, slot, id, v]() -> std::string {
            Slot& s = slots_[slot]; Instance* in = s.inst[0].get(); if (!in) return TR("aucun plugin chargé dans cet emplacement", "no plugin loaded in this slot");
            if (!in->setParam(id, v)) return TR("réglage inconnu pour ce plugin", "unknown setting for this plugin");
            in->pushToController(id, v);
            if (s.inst[1]) s.inst[1]->setParam(id, v);
            stateDirty_ = true; return "";
        }, r);
        return ok ? r : TR("le moteur VST3 est occupé, réessaie dans un instant", "the VST3 engine is busy, try again in a moment");
    }
    std::string editor(int slot, bool open) override {
        if (slot < 0 || slot >= kN) return TR("emplacement inconnu", "unknown slot");
        if (!editorHook) return TR("la fenêtre du plugin n'est pas disponible dans cette version : utilise les réglages de la page", "the plugin window is not available in this version: use the settings on the page");
        std::string r;
        const bool ok = call<std::string>([this, slot, open]() -> std::string {
            Slot& s = slots_[slot]; Instance* in = s.inst[0].get(); if (!in) return TR("aucun plugin chargé dans cet emplacement", "no plugin loaded in this slot");
            if (open && !in->hasEditor()) return TR("ce plugin n'a pas de fenêtre de réglages : utilise les réglages de la page", "this plugin has no settings window: use the settings on the page");
            const std::string e = editorHook(slot, in, open);
            { std::lock_guard<std::mutex> l(ctlMx_); s.editorOpen = open && e.empty(); }
            return e;
        }, r);
        return ok ? r : TR("le moteur VST3 est occupé, réessaie dans un instant", "the VST3 engine is busy, try again in a moment");
    }
    std::string folder(const std::string& path, bool add) override {
        std::error_code ec;
        {
            std::lock_guard<std::mutex> l(ctlMx_);
            if (add) {
                if (!fs::is_directory(pathFromUtf8(path), ec)) return TR("ce dossier n'existe pas", "this folder does not exist");
                if ((int)userDirs_.size() >= kMaxUserDirs) return TR("trop de dossiers ajoutés (", "too many folders added (") + std::to_string(kMaxUserDirs) + " au maximum)";
                for (const std::string& d : o_.defaultDirs) if (d == path) return TR("ce dossier est déjà exploré", "this folder is already searched");
                for (const std::string& d : userDirs_) if (d == path) return TR("ce dossier est déjà ajouté", "this folder is already added");
                userDirs_.push_back(path);
            } else {
                auto it = std::find(userDirs_.begin(), userDirs_.end(), path);
                if (it == userDirs_.end()) return TR("ce dossier n'est pas dans ta liste (les dossiers habituels ne se retirent pas)", "this folder is not in your list (the usual folders cannot be removed)");
                userDirs_.erase(it);
            }
        }
        scan(true);
        post([this] { saveConfig(); });
        return "";
    }
    void dismiss() override { std::lock_guard<std::mutex> l(ctlMx_); notice_.clear(); }

    // fil principal seulement (hôte : fenêtre du plugin)
    Instance* instance(int slot) { return slot >= 0 && slot < kN ? slots_[slot].inst[0].get() : nullptr; }
    void editorClosed(int slot) { if (slot >= 0 && slot < kN) { std::lock_guard<std::mutex> l(ctlMx_); slots_[slot].editorOpen = false; } }

    // pour les tests
    bool slotActive(int slot, int path) const { return slots_[slot].active[path].load(); }
    std::string slotState(int slot) { std::lock_guard<std::mutex> l(ctlMx_); return slots_[slot].state; }
    std::string slotError(int slot) { std::lock_guard<std::mutex> l(ctlMx_); return slots_[slot].error; }
    bool waitState(int slot, const std::string& st, int ms = 20000) { for (int i = 0; i < ms / 10; ++i) { if (slotState(slot) == st) return true; std::this_thread::sleep_for(std::chrono::milliseconds(10)); } return false; }
    std::string configPath() const { return o_.dir + "soriq-vst.txt"; }

private:
    static constexpr int kMaxUserDirs = 8;
    struct Slot {
        std::mutex mx[2];                           // protège inst[p] contre sa destruction pendant process(p)
        std::unique_ptr<Instance> inst[2];          // 0 = stream, 1 = casque (si demandé). Touchés par le fil principal seulement ; le fil audio y accède sous mx.
        std::atomic<bool> active[2] = {false, false};
        std::atomic<bool> on{true}, head{false};
        // lus par l'API : protégés par ctlMx_
        std::string path, file, effName, name, vendor, state = "empty", error; int effIndex = 0, latency = 0; bool hasEditor = false, editorOpen = false, headReady = false, crashed = false; size_t nParams = 0; uint64_t gen = 0;
        std::string savedState;                     // fil principal seulement
    };

    static std::string stemOf(const std::string& p) { return pathFromUtf8(p).stem().u8string(); }
    std::string statePath(int i) const { return o_.dir + "soriq-vst-" + std::to_string(i) + ".bin"; }
    std::string markerPath() const { return o_.dir + "soriq-vst-loading.txt"; }

    std::string slotJson(int i) {   // ctlMx_ pris
        Slot& s = slots_[i];
        char lat[32]; std::snprintf(lat, sizeof lat, "%.1f", s.latency * 1000.0 / o_.sampleRate);
        return "{\"i\":" + std::to_string(i) + ",\"state\":\"" + s.state + "\",\"file\":\"" + http::jsonEscape(s.file) + "\",\"name\":\"" + http::jsonEscape(s.name) + "\",\"vendor\":\"" + http::jsonEscape(s.vendor) + "\",\"path\":\"" + http::jsonEscape(s.path) + "\",\"effect_index\":" + std::to_string(s.effIndex) +
               ",\"error\":\"" + http::jsonEscape(s.error) + "\",\"crashed\":" + api::boolean(s.crashed) + ",\"on\":" + api::boolean(s.on.load()) + ",\"head\":" + api::boolean(s.head.load()) + ",\"head_ready\":" + api::boolean(s.headReady) + ",\"latency_ms\":" + lat + ",\"editor\":" + api::boolean(s.hasEditor) + ",\"editor_open\":" + api::boolean(s.editorOpen) + ",\"params\":" + std::to_string(s.nParams) + "}";
    }

    std::vector<std::string> allDirs() { std::lock_guard<std::mutex> l(ctlMx_); std::vector<std::string> d = o_.defaultDirs; d.insert(d.end(), userDirs_.begin(), userDirs_.end()); return d; }
    std::vector<Found> scan(bool rescan) {
        std::lock_guard<std::mutex> l(scanMx_);
        if (rescan || !scanned_) { scan_ = scanFolders(allDirs()); scanned_ = true; }
        return scan_;
    }
    // le chemin tel que la liste le connaît (« » = inconnu) : on ne charge jamais un chemin qui ne vient pas de la liste
    std::string known(const std::string& path) {
        for (int pass = 0; pass < 2; ++pass) { for (const Found& f : scan(pass == 1)) if (f.path == path) return f.path; }
        return "";
    }

    void updateActive(int i) {   // fil principal
        Slot& s = slots_[i]; const bool on = s.on.load();
        s.active[0].store(s.inst[0] != nullptr && on, std::memory_order_release);
        s.active[1].store(s.inst[1] != nullptr && on && s.head.load(), std::memory_order_release);
    }
    void unloadPath(int i, int p) {   // fil principal
        Slot& s = slots_[i]; std::unique_ptr<Instance> old;
        { std::lock_guard<std::mutex> l(s.mx[p]); s.active[p].store(false, std::memory_order_release); old = std::move(s.inst[p]); }
        old.reset();                                // détruit hors verrou : peut prendre du temps
    }
    void unloadSlot(int i) {          // fil principal
        if (closeEditorHook) closeEditorHook(i);
        unloadPath(i, 1); unloadPath(i, 0);
        std::lock_guard<std::mutex> l(ctlMx_); slots_[i].headReady = false; slots_[i].editorOpen = false;
    }
    void setError(int i, uint64_t gen, const std::string& e) {
        std::lock_guard<std::mutex> l(ctlMx_); Slot& s = slots_[i]; if (s.gen != gen) return; s.state = "error"; s.error = e;
    }
    bool stale(int i, uint64_t gen) { std::lock_guard<std::mutex> l(ctlMx_); return slots_[i].gen != gen; }

    void doLoad(int i, uint64_t gen, const std::string& path, int effIdx, const std::string& effName, const std::string& state) {   // fil principal
        if (stopping_) return;
        unloadSlot(i);
        if (stale(i, gen)) return;
        std::string err, info;
        if (o_.prober) { err = o_.prober(path, 0, effIdx, effName, info); if (!err.empty()) { setError(i, gen, err); saveConfig(); return; } }
        { std::error_code ec; writeFileAtomic(markerPath(), std::to_string(i) + "\t" + path + "\n"); }
        auto mod = Module::load(path, err);
        std::unique_ptr<Instance> in; int idx = 0;
        if (mod) { const auto fx = mod->effects(); idx = selectEffect(fx, effIdx, effName); in = Instance::create(mod, idx, o_.sampleRate, state, err); }
        { std::error_code ec; fs::remove(pathFromUtf8(markerPath()), ec); }
        if (!in) { setError(i, gen, err.empty() ? TR("chargement impossible", "cannot load") : err); saveConfig(); return; }
        if (stale(i, gen)) return;
        Slot& s = slots_[i];
        in->onUserEdit = [this, i](uint32_t id, double v) { Slot& sl = slots_[i]; if (sl.inst[1]) sl.inst[1]->setParam(id, v); stateDirty_ = true; };
        const ClassInfo ci = in->info(); const int lat = in->latencySamples(); const bool ed = in->hasEditor(); const size_t np = in->params().size();
        { std::lock_guard<std::mutex> l(s.mx[0]); s.inst[0] = std::move(in); }
        { std::lock_guard<std::mutex> l(ctlMx_); s.state = "ok"; s.error.clear(); s.name = ci.name; s.vendor = ci.vendor; s.effName = ci.name; s.effIndex = idx; s.latency = lat; s.hasEditor = ed; s.nParams = np; s.crashed = false; }
        s.savedState = state;
        updateActive(i);
        if (s.head.load()) ensureHead(i);
        updateActive(i);
        stateDirty_ = true; saveConfig();
    }
    void ensureHead(int i) {   // fil principal : 2e instance pour le casque, avec le même état
        Slot& s = slots_[i]; if (!s.inst[0] || s.inst[1]) return;
        std::string err; const std::string st = s.inst[0]->saveState();
        auto in = Instance::create(s.inst[0]->module(), s.inst[0]->effectIndex(), o_.sampleRate, st, err);
        if (!in) { std::lock_guard<std::mutex> l(ctlMx_); s.error = "casque : " + err; s.head = false; return; }
        { std::lock_guard<std::mutex> l(s.mx[1]); s.inst[1] = std::move(in); }
        std::lock_guard<std::mutex> l(ctlMx_); s.headReady = true; if (s.error.compare(0, 8, "casque :") == 0) s.error.clear();
    }
    void dropHead(int i) { unloadPath(i, 1); std::lock_guard<std::mutex> l(ctlMx_); slots_[i].headReady = false; }

    void saveStates() {   // fil principal
        if (o_.dir.empty()) return;
        for (int i = 0; i < kN; ++i) {
            Slot& s = slots_[i]; if (!s.inst[0]) continue;
            const std::string st = s.inst[0]->saveState();
            if (st != s.savedState || !fs::exists(pathFromUtf8(statePath(i)))) { if (writeFileAtomic(statePath(i), st)) s.savedState = st; }
        }
    }
    void saveConfig() {
        if (o_.dir.empty()) return;
        std::string t = "SORIQ-VST 1\n";
        {
            std::lock_guard<std::mutex> l(ctlMx_);
            for (const std::string& d : userDirs_) t += "dir\t" + settings::enc(d) + "\n";
            for (int i = 0; i < kN; ++i) { Slot& s = slots_[i]; if (s.path.empty()) continue; t += "slot\t" + std::to_string(i) + "\t" + (s.on.load() ? "1" : "0") + "\t" + (s.head.load() ? "1" : "0") + "\t" + settings::enc(s.path) + "\t" + settings::enc(s.effName) + "\t" + std::to_string(s.effIndex) + "\n"; }
        }
        writeFileAtomic(configPath(), t);
    }

    RackOptions o_;
    Slot slots_[kN];
    std::mutex ctlMx_, scanMx_, qMx_; std::condition_variable cv_; std::deque<std::function<void()>> q_;
    std::vector<std::string> userDirs_; std::string notice_; std::vector<Found> scan_; bool scanned_ = false;
    std::atomic<bool> stateDirty_{false}, stopping_{false}, stopThread_{false}, down_{false}; std::thread th_;
    std::chrono::steady_clock::time_point lastSave_ = std::chrono::steady_clock::now();
    int crashSlot_ = -1; std::string crashPath_;
};

}  // namespace soriq::vst
