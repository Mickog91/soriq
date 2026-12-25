// Hébergement de plugins VST3 (v0.18) : charge un fichier .vst3, crée le plugin, le fait traiter le micro (mono), expose ses réglages et son état.
// Basé sur le SDK VST3 de Steinberg (licence MIT, copie réduite dans third_party/vst3sdk) : on n'utilise que ses interfaces et ses classes d'hôte.
// Portable : Windows (le vrai moteur) et Linux (les tests, avec de vrais plugins d'exemple compilés depuis le SDK).
//
// Règles de fil (voir vstrack.hpp, qui les applique) :
//   - create / destroy / saveState / restoreState / createView / setParamNormalized : fil « principal VST3 » (celui de la boucle de messages sous Windows) ;
//   - process : fil audio, JAMAIS d'allocation sauf aux tout premiers appels (les files de paramètres) ;
//   - setParam / getParam : n'importe quel fil (atomiques) ; process les lit au bloc suivant.
#pragma once
#include "lang.hpp"
#if !defined(DEVELOPMENT) && !defined(RELEASE) && !defined(_DEBUG) && !defined(NDEBUG)
#define RELEASE 1   // exigé par le SDK (fdebug.h) ; doit être le même partout : build_engine.sh le passe aussi en -DRELEASE=1
#endif
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "base/source/fobject.h"
#include "pluginterfaces/base/ipluginbase.h"
#include "pluginterfaces/gui/iplugview.h"
#include "pluginterfaces/vst/ivstaudioprocessor.h"
#include "pluginterfaces/vst/ivstcomponent.h"
#include "pluginterfaces/vst/ivsteditcontroller.h"
#include "pluginterfaces/vst/ivstmessage.h"
#include "pluginterfaces/vst/ivstprocesscontext.h"
#include "pluginterfaces/vst/vstspeaker.h"
#include "public.sdk/source/common/memorystream.h"
#include "public.sdk/source/vst/hosting/connectionproxy.h"
#include "public.sdk/source/vst/hosting/eventlist.h"
#include "public.sdk/source/vst/hosting/hostclasses.h"
#include "public.sdk/source/vst/hosting/parameterchanges.h"
#include "public.sdk/source/vst/hosting/processdata.h"
#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace soriq::vst {

namespace fs = std::filesystem;
namespace S = Steinberg;
namespace V = Steinberg::Vst;

inline std::string utf16to8(const char16_t* s, size_t max) {
    std::string o;
    for (size_t i = 0; i < max && s[i]; ++i) {
        uint32_t c = s[i];
        if (c >= 0xD800 && c <= 0xDBFF && i + 1 < max && s[i + 1] >= 0xDC00 && s[i + 1] <= 0xDFFF) { c = 0x10000 + ((c - 0xD800) << 10) + (s[i + 1] - 0xDC00); ++i; }
        else if (c >= 0xD800 && c <= 0xDFFF) c = 0xFFFD;
        if (c < 0x80) o += (char)c;
        else if (c < 0x800) { o += (char)(0xC0 | (c >> 6)); o += (char)(0x80 | (c & 63)); }
        else if (c < 0x10000) { o += (char)(0xE0 | (c >> 12)); o += (char)(0x80 | ((c >> 6) & 63)); o += (char)(0x80 | (c & 63)); }
        else { o += (char)(0xF0 | (c >> 18)); o += (char)(0x80 | ((c >> 12) & 63)); o += (char)(0x80 | ((c >> 6) & 63)); o += (char)(0x80 | (c & 63)); }
    }
    return o;
}
inline std::string trimSp(std::string t) { while (!t.empty() && (t.back() == ' ' || t.back() == '\0')) t.pop_back(); size_t a = 0; while (a < t.size() && t[a] == ' ') ++a; return t.substr(a); }

// ───────────────────────── le fichier .vst3 ─────────────────────────
struct ClassInfo { std::string name, vendor, sub, version; S::TUID cid{}; int factoryIndex = 0; };   // un fichier peut contenir plusieurs effets (WaveShell, mda…)

inline fs::path pathFromUtf8(const std::string& p) { return fs::u8path(p); }

// Le binaire d'un .vst3 : soit le fichier lui-même, soit un dossier « Nom.vst3/Contents/x86_64-win/Nom.vst3 » (Linux : …/x86_64-linux/Nom.so).
inline fs::path binaryOf(const fs::path& p) {
    std::error_code ec;
    if (!fs::is_directory(p, ec)) return p;
#ifdef _WIN32
    const fs::path d = p / "Contents" / "x86_64-win";
    const fs::path a = d / p.filename();
    if (fs::exists(a, ec)) return a;
    for (const char* ext : {".vst3", ".dll"}) { const fs::path b = d / (p.stem().string() + ext); if (fs::exists(b, ec)) return b; }
    if (fs::is_directory(d, ec)) for (const auto& e : fs::directory_iterator(d, ec)) if (e.path().extension() == ".vst3") return e.path();
    return a;
#else
    const fs::path d = p / "Contents" / "x86_64-linux";
    const fs::path a = d / (p.stem().string() + ".so");
    if (fs::exists(a, ec)) return a;
    if (fs::is_directory(d, ec)) for (const auto& e : fs::directory_iterator(d, ec)) if (e.path().extension() == ".so") return e.path();
    return a;
#endif
}

class Module {
public:
    static std::shared_ptr<Module> load(const std::string& utf8Path, std::string& err) {
        auto m = std::shared_ptr<Module>(new Module());
        m->path_ = utf8Path;
        const fs::path bin = binaryOf(pathFromUtf8(utf8Path));
        std::error_code ec;
        if (!fs::exists(bin, ec)) { err = TR("fichier du plugin introuvable (", "plugin file not found (") + bin.filename().string() + ")"; return nullptr; }
#ifdef _WIN32
        m->lib_ = (void*)LoadLibraryExW(bin.c_str(), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
        if (!m->lib_) {
            const DWORD e = GetLastError();
            err = e == 193 ? TR("plugin d'une autre architecture (32 bits ?) : seuls les plugins 64 bits fonctionnent", "plugin built for another architecture (32-bit?): only 64-bit plugins work")
                : e == 126 ? TR("il manque un fichier dont le plugin dépend (DLL introuvable) : réinstalle-le", "a file the plugin depends on is missing (DLL not found): reinstall it")
                : e == 5   ? TR("accès refusé à ce plugin", "access to this plugin is denied")
                           : TR("impossible de charger le plugin (erreur Windows ", "cannot load the plugin (Windows error ") + std::to_string((unsigned long)e) + ")";
            return nullptr;
        }
        using InitFn = bool (*)(); using GetFn = S::IPluginFactory* (PLUGIN_API*)();
        if (auto f = (InitFn)(void*)GetProcAddress((HMODULE)m->lib_, "InitDll")) { if (!f()) { err = TR("le plugin a refusé de démarrer", "the plugin refused to start"); return nullptr; } }
        m->exit_ = (void*)GetProcAddress((HMODULE)m->lib_, "ExitDll");
        auto get = (GetFn)(void*)GetProcAddress((HMODULE)m->lib_, "GetPluginFactory");
#else
        m->lib_ = dlopen(bin.c_str(), RTLD_NOW | RTLD_LOCAL);
        if (!m->lib_) { const char* de = dlerror(); err = std::string(TR("impossible de charger le plugin : ", "cannot load the plugin: ")) + (de ? de : TR("raison inconnue", "unknown reason")); return nullptr; }
        using InitFn = bool (*)(void*); using GetFn = S::IPluginFactory* (*)();
        if (auto f = (InitFn)dlsym(m->lib_, "ModuleEntry")) { if (!f(m->lib_)) { err = TR("le plugin a refusé de démarrer", "the plugin refused to start"); return nullptr; } }
        m->exit_ = dlsym(m->lib_, "ModuleExit");
        auto get = (GetFn)dlsym(m->lib_, "GetPluginFactory");
#endif
        if (!get) { err = TR("ce fichier n'est pas un plugin VST3 (pas de GetPluginFactory)", "this file is not a VST3 plugin (no GetPluginFactory)"); return nullptr; }
        m->factory_ = get();
        if (!m->factory_) { err = TR("le plugin n'a pas fourni de fabrique", "the plugin did not provide a factory"); return nullptr; }
        return m;
    }
    ~Module() {
        if (factory_) { factory_->release(); factory_ = nullptr; }
#ifdef _WIN32
        if (exit_) ((bool (*)())exit_)();
        if (lib_) FreeLibrary((HMODULE)lib_);
#else
        if (exit_) ((bool (*)())exit_)();
        if (lib_) dlclose(lib_);
#endif
    }
    Module(const Module&) = delete; Module& operator=(const Module&) = delete;
    S::IPluginFactory* factory() const { return factory_; }
    const std::string& path() const { return path_; }

    // Les effets audio du fichier (les instruments sont écartés).
    std::vector<ClassInfo> effects() const {
        std::vector<ClassInfo> out; if (!factory_) return out;
        S::PFactoryInfo fi{}; factory_->getFactoryInfo(&fi);
        S::FUnknownPtr<S::IPluginFactory2> f2(factory_); S::FUnknownPtr<S::IPluginFactory3> f3(factory_);
        const int n = factory_->countClasses();
        for (int i = 0; i < n; ++i) {
            S::PClassInfo ci{}; if (factory_->getClassInfo(i, &ci) != S::kResultOk) continue;
            if (std::strcmp(ci.category, kVstAudioEffectClass) != 0) continue;
            ClassInfo c; c.factoryIndex = i; std::memcpy(c.cid, ci.cid, sizeof c.cid); c.name = trimSp(ci.name); c.vendor = trimSp(fi.vendor);
            if (f3) { S::PClassInfoW w{}; if (f3->getClassInfoUnicode(i, &w) == S::kResultOk) { c.name = trimSp(utf16to8((const char16_t*)w.name, 64)); if (w.vendor[0]) c.vendor = trimSp(utf16to8((const char16_t*)w.vendor, 64)); c.sub = trimSp(w.subCategories); c.version = trimSp(utf16to8((const char16_t*)w.version, 64)); } }
            else if (f2) { S::PClassInfo2 c2{}; if (f2->getClassInfo2(i, &c2) == S::kResultOk) { c.name = trimSp(c2.name); if (c2.vendor[0]) c.vendor = trimSp(c2.vendor); c.sub = trimSp(c2.subCategories); c.version = trimSp(c2.version); } }
            if (c.sub.find("Instrument") != std::string::npos && c.sub.find("Fx") == std::string::npos) continue;
            out.push_back(c);
        }
        return out;
    }
private:
    Module() = default;
    void* lib_ = nullptr; void* exit_ = nullptr; S::IPluginFactory* factory_ = nullptr; std::string path_;
};

// ───────────────────────── l'hôte (une seule instance pour tous les plugins) ─────────────────────────
class HostContext : public V::HostApplication {
public:
    S::tresult PLUGIN_API getName(V::String128 name) override { static const char16_t n[] = u"Soriq"; std::memcpy(name, n, sizeof n); return S::kResultOk; }
};
inline S::FUnknown* hostContext() { static S::IPtr<HostContext> h = S::owned(new HostContext()); return static_cast<S::FUnknown*>(static_cast<V::IHostApplication*>(h.get())); }

// Ce que le plugin nous renvoie quand l'utilisateur tourne un bouton dans sa fenêtre.
class Handler : public V::IComponentHandler, public V::IComponentHandler2 {
public:
    std::function<void(uint32_t, double)> onEdit;
    std::atomic<bool> latencyChanged{false}, valuesChanged{false}, dirty{false};
    S::tresult PLUGIN_API beginEdit(V::ParamID) override { return S::kResultOk; }
    S::tresult PLUGIN_API performEdit(V::ParamID id, V::ParamValue v) override { if (onEdit) onEdit(id, v); return S::kResultOk; }
    S::tresult PLUGIN_API endEdit(V::ParamID) override { return S::kResultOk; }
    S::tresult PLUGIN_API restartComponent(S::int32 flags) override { if (flags & V::kLatencyChanged) latencyChanged = true; if (flags & V::kParamValuesChanged) valuesChanged = true; return S::kResultOk; }
    S::tresult PLUGIN_API setDirty(S::TBool) override { dirty = true; return S::kResultOk; }
    S::tresult PLUGIN_API requestOpenEditor(S::FIDString) override { return S::kResultFalse; }
    S::tresult PLUGIN_API startGroupEdit() override { return S::kResultOk; }
    S::tresult PLUGIN_API finishGroupEdit() override { return S::kResultOk; }
    S::tresult PLUGIN_API queryInterface(const S::TUID iid, void** obj) override {
        if (S::FUnknownPrivate::iidEqual(iid, V::IComponentHandler::iid) || S::FUnknownPrivate::iidEqual(iid, S::FUnknown::iid)) { *obj = static_cast<V::IComponentHandler*>(this); return S::kResultOk; }
        if (S::FUnknownPrivate::iidEqual(iid, V::IComponentHandler2::iid)) { *obj = static_cast<V::IComponentHandler2*>(this); return S::kResultOk; }
        *obj = nullptr; return S::kNoInterface;
    }
    S::uint32 PLUGIN_API addRef() override { return 2; }       // la durée de vie est celle de l'Instance qui le possède : jamais détruit par le plugin
    S::uint32 PLUGIN_API release() override { return 1; }
};

struct ParamDesc { uint32_t id = 0; std::string title, units; double def = 0; int steps = 0; int flags = 0; };

constexpr int kMaxBlock = 4096;   // plus gros bloc donné d'un coup au plugin (le moteur donne 144 à 960 images)

class Instance {
public:
    // fil principal. state : état sauvegardé (vide = réglages d'usine). err : message pour l'utilisateur si ça échoue.
    static std::unique_ptr<Instance> create(const std::shared_ptr<Module>& mod, int effectIndex, double sampleRate, const std::string& state, std::string& err) {
        std::unique_ptr<Instance> in(new Instance());
        in->mod_ = mod; in->sr_ = sampleRate;
        const auto fx = mod->effects();
        if (fx.empty()) { err = TR("aucun effet audio dans ce fichier", "no audio effect in this file"); return nullptr; }
        if (effectIndex < 0 || effectIndex >= (int)fx.size()) effectIndex = 0;
        in->info_ = fx[(size_t)effectIndex]; in->effIdx_ = effectIndex;
        if (!in->setup(state, err)) return nullptr;
        return in;
    }
    ~Instance() { teardown(); }
    Instance(const Instance&) = delete; Instance& operator=(const Instance&) = delete;

    const ClassInfo& info() const { return info_; }
    const std::shared_ptr<Module>& module() const { return mod_; }
    int effectIndex() const { return effIdx_; }
    int inChannels() const { return inCh_; } int outChannels() const { return outCh_; }
    int latencySamples() const { return latency_.load(); }
    bool hasEditor() const { return hasEditor_; }
    bool faulted() const { return faulted_.load(); }
    const std::vector<ParamDesc>& params() const { return params_; }
    std::atomic<bool>& needsLatencyRefresh() { return handler_.latencyChanged; }
    Handler& handler() { return handler_; }
    S::IPtr<V::IEditController> controller() const { return ctrl_; }

    // ── réglages : atomiques, n'importe quel fil. v = valeur normalisée 0..1.
    bool setParam(uint32_t id, double v) {
        auto it = index_.find(id); if (it == index_.end()) return false;
        const size_t i = it->second; v = std::min(1.0, std::max(0.0, v));
        val_[i].store(v); dirty_[i].store(true); anyDirty_.store(true);
        return true;
    }
    bool getParam(uint32_t id, double& v) const { auto it = index_.find(id); if (it == index_.end()) return false; v = val_[it->second].load(); return true; }

    // ── fil principal : renvoie la valeur au contrôleur du plugin (sa fenêtre se met à jour) et donne le texte affiché.
    void pushToController(uint32_t id, double v) { if (ctrl_) ctrl_->setParamNormalized(id, v); }
    std::string paramText(uint32_t id, double v) {
        if (!ctrl_) return "";
        V::String128 s{}; if (ctrl_->getParamStringByValue(id, v, s) != S::kResultOk) return "";
        return trimSp(utf16to8((const char16_t*)s, 128));
    }
    // relit toutes les valeurs depuis le contrôleur (après un état restauré, ou si le plugin le demande)
    void syncFromController() { if (!ctrl_) return; for (size_t i = 0; i < params_.size(); ++i) { val_[i].store(ctrl_->getParamNormalized(params_[i].id)); dirty_[i].store(true); } anyDirty_.store(true); }
    void refreshLatency() { if (proc_) latency_.store((int)proc_->getLatencySamples()); handler_.latencyChanged = false; }

    // ── état (fil principal) : composant + contrôleur, dans un seul bloc d'octets
    std::string saveState() {
        std::string out("KVS1", 4);
        auto put = [&](const char* d, int64_t n) { const uint32_t u = (uint32_t)n; out.append((const char*)&u, 4); if (n > 0) out.append(d, (size_t)n); };
        S::MemoryStream cs; if (comp_->getState(&cs) != S::kResultOk) cs.setSize(0);
        put(cs.getData(), cs.getSize());
        if (sepController_) { S::MemoryStream ks; if (ctrl_->getState(&ks) != S::kResultOk) ks.setSize(0); put(ks.getData(), ks.getSize()); }
        else put(nullptr, 0);
        // fin d'état « KVP1 » : les valeurs de réglages telles que Soriq les connaît. Le composant du plugin ne les connaît qu'après un bloc audio :
        // sans ce complément, un réglage fait juste avant de quitter se perdrait.
        out += "KVP1"; const uint32_t cnt = (uint32_t)params_.size(); out.append((const char*)&cnt, 4);
        for (size_t i = 0; i < params_.size(); ++i) { const uint32_t id = params_[i].id; const double v = val_[i].load(); out.append((const char*)&id, 4); out.append((const char*)&v, 8); }
        return out;
    }
    bool restoreState(const std::string& st) {
        if (st.size() < 12 || st.compare(0, 4, "KVS1") != 0) return false;
        size_t at = 4; auto get = [&](std::string& d) { if (at + 4 > st.size()) return false; uint32_t u; std::memcpy(&u, st.data() + at, 4); at += 4; if (u > st.size() - at) return false; d.assign(st.data() + at, u); at += u; return true; };
        std::string c, k; if (!get(c) || !get(k)) return false;
        const size_t trailer = at;
        bool ok = true;
        if (!c.empty()) {
            S::MemoryStream cs((void*)c.data(), (S::TSize)c.size()); ok = comp_->setState(&cs) == S::kResultOk;
            S::MemoryStream cs2((void*)c.data(), (S::TSize)c.size()); if (ctrl_) ctrl_->setComponentState(&cs2);
        }
        if (!k.empty() && sepController_ && ctrl_) { S::MemoryStream ks((void*)k.data(), (S::TSize)k.size()); ctrl_->setState(&ks); }
        syncFromController();
        if (st.size() >= trailer + 8 && st.compare(trailer, 4, "KVP1") == 0) {   // réglages enregistrés par Soriq : ils priment
            uint32_t cnt; std::memcpy(&cnt, st.data() + trailer + 4, 4);
            size_t p = trailer + 8;
            for (uint32_t i = 0; i < cnt && p + 12 <= st.size(); ++i, p += 12) {
                uint32_t id; double v; std::memcpy(&id, st.data() + p, 4); std::memcpy(&v, st.data() + p + 4, 8);
                if (!std::isfinite(v)) continue;
                if (index_.empty()) pending_.emplace_back(id, v);          // pendant la création : les réglages ne sont pas encore listés, on les applique juste après
                else if (setParam(id, v)) pushToController(id, std::min(1.0, std::max(0.0, v)));
            }
        }
        return ok;
    }

    S::IPtr<S::IPlugView> createView() { return ctrl_ ? S::IPtr<S::IPlugView>(ctrl_->createView(V::ViewType::kEditor)) : nullptr; }

    // ── fil audio : traite n images mono, en place. Le plugin en panne laisse passer le son tel quel.
    void process(float* mono, int n) {
        if (faulted_.load(std::memory_order_relaxed) || !proc_) return;
        int done = 0;
        while (done < n) {
            const int c = std::min(n - done, kMaxBlock);
            for (int ch = 0; ch < inCh_; ++ch) std::memcpy(data_.inputs[0].channelBuffers32[ch], mono + done, (size_t)c * sizeof(float));
            data_.numSamples = c;
            if (anyDirty_.exchange(false)) {
                for (size_t i = 0; i < params_.size(); ++i) if (dirty_[i].exchange(false)) {
                    S::int32 qi = 0; if (V::IParamValueQueue* q = inChanges_.addParameterData(params_[i].id, qi)) { S::int32 pi = 0; q->addPoint(0, val_[i].load(), pi); }
                }
            }
            const S::tresult r = proc_->process(data_);
            inChanges_.clearQueue(); outChanges_.clearQueue();
            if (r != S::kResultOk) { if (++failures_ >= 50) faulted_ = true; continue; }   // ce bloc reste tel quel (son d'origine)
            failures_ = 0;
            ctx_.projectTimeSamples += c; ctx_.continousTimeSamples += c;
            float* o = mono + done;
            if (outCh_ == 1) std::memcpy(o, data_.outputs[0].channelBuffers32[0], (size_t)c * sizeof(float));
            else { const float k = 1.f / (float)outCh_; for (int i = 0; i < c; ++i) { float v = 0; for (int ch = 0; ch < outCh_; ++ch) v += data_.outputs[0].channelBuffers32[ch][i]; o[i] = v * k; } }
            for (int i = 0; i < c; ++i) if (!std::isfinite(o[i])) o[i] = 0.f; else if (o[i] > 16.f) o[i] = 16.f; else if (o[i] < -16.f) o[i] = -16.f;
            done += c;
        }
    }

private:
    Instance() : inChanges_(32), outChanges_(32), inEvents_(8), outEvents_(8) {}

    bool setup(const std::string& state, std::string& err) {
        S::IPluginFactory* f = mod_->factory();
        if (S::FUnknownPtr<S::IPluginFactory3> f3 = f) f3->setHostContext(hostContext());
        void* obj = nullptr;
        if (f->createInstance(info_.cid, V::IComponent::iid, &obj) != S::kResultOk || !obj) { err = TR("le plugin n'a pas pu créer son composant audio", "the plugin could not create its audio component"); return false; }
        comp_ = S::owned((V::IComponent*)obj);
        if (comp_->initialize(hostContext()) != S::kResultOk) { err = TR("le plugin a refusé de s'initialiser", "the plugin refused to initialize"); comp_ = nullptr; return false; }
        compInit_ = true;
        proc_ = S::FUnknownPtr<V::IAudioProcessor>(comp_);
        if (!proc_) { err = TR("ce plugin n'a pas de partie audio", "this plugin has no audio part"); return false; }
        // contrôleur : dans le même objet, ou séparé
        void* c = nullptr;
        if (comp_->queryInterface(V::IEditController::iid, &c) == S::kResultTrue && c) { ctrl_ = S::owned((V::IEditController*)c); sepController_ = false; }
        else {
            S::TUID cid{}; if (comp_->getControllerClassId(cid) == S::kResultTrue) {
                void* o2 = nullptr; if (f->createInstance(cid, V::IEditController::iid, &o2) == S::kResultOk && o2) {
                    ctrl_ = S::owned((V::IEditController*)o2);
                    if (ctrl_->initialize(hostContext()) != S::kResultOk) { ctrl_ = nullptr; } else { ctrlInit_ = true; sepController_ = true; }
                }
            }
        }
        if (ctrl_) {
            ctrl_->setComponentHandler(&handler_);
            if (sepController_) {
                S::FUnknownPtr<V::IConnectionPoint> a(comp_), b(ctrl_);
                if (a && b) { cpA_ = S::owned(new V::ConnectionProxy(a)); cpB_ = S::owned(new V::ConnectionProxy(b)); cpA_->connect(b); cpB_->connect(a); }
            }
        }
        // entrées / sorties : un seul bus principal, en mono si le plugin l'accepte (sinon sa disposition, le plus souvent stéréo)
        const int nIn = comp_->getBusCount(V::kAudio, V::kInput), nOut = comp_->getBusCount(V::kAudio, V::kOutput);
        if (nIn < 1 || nOut < 1) { err = TR("ce plugin n'est pas un effet : il n'a pas d'entrée et de sortie audio", "this plugin is not an effect: it has no audio input and output"); return false; }
        std::vector<V::SpeakerArrangement> ins((size_t)nIn, 0), outs((size_t)nOut, 0);
        for (int i = 0; i < nIn; ++i) proc_->getBusArrangement(V::kInput, i, ins[(size_t)i]);
        for (int i = 0; i < nOut; ++i) proc_->getBusArrangement(V::kOutput, i, outs[(size_t)i]);
        { auto i2 = ins; auto o2 = outs; i2[0] = V::SpeakerArr::kMono; o2[0] = V::SpeakerArr::kMono; if (proc_->setBusArrangements(i2.data(), nIn, o2.data(), nOut) == S::kResultTrue) { ins = i2; outs = o2; } }
        for (int i = 0; i < nIn; ++i) proc_->getBusArrangement(V::kInput, i, ins[(size_t)i]);
        for (int i = 0; i < nOut; ++i) proc_->getBusArrangement(V::kOutput, i, outs[(size_t)i]);
        inCh_ = V::SpeakerArr::getChannelCount(ins[0]); outCh_ = V::SpeakerArr::getChannelCount(outs[0]);
        if (inCh_ < 1 || outCh_ < 1 || inCh_ > 8 || outCh_ > 8) { err = TR("disposition des canaux du plugin non gérée", "unsupported plugin channel layout"); return false; }
        for (int i = 0; i < nIn; ++i) comp_->activateBus(V::kAudio, V::kInput, i, i == 0);
        for (int i = 0; i < nOut; ++i) comp_->activateBus(V::kAudio, V::kOutput, i, i == 0);
        if (proc_->canProcessSampleSize(V::kSample32) != S::kResultTrue) { err = TR("ce plugin ne sait pas travailler en 32 bits flottants", "this plugin cannot work in 32-bit float"); return false; }
        // état sauvegardé : AVANT d'activer (c'est ce que font les hôtes)
        if (!state.empty()) restoreState(state);
        // paramètres visibles
        if (ctrl_) {
            const int np = ctrl_->getParameterCount();
            for (int i = 0; i < np && params_.size() < 2000; ++i) {
                V::ParameterInfo pi{}; if (ctrl_->getParameterInfo(i, pi) != S::kResultOk) continue;
                if (pi.flags & (V::ParameterInfo::kIsHidden | V::ParameterInfo::kIsReadOnly | V::ParameterInfo::kIsProgramChange | V::ParameterInfo::kIsBypass)) continue;
                ParamDesc d; d.id = pi.id; d.title = trimSp(utf16to8((const char16_t*)pi.title, 128)); d.units = trimSp(utf16to8((const char16_t*)pi.units, 128));
                d.def = pi.defaultNormalizedValue; d.steps = pi.stepCount; d.flags = pi.flags;
                if (d.title.empty()) d.title = TR("Paramètre ", "Parameter ") + std::to_string(pi.id);
                index_[d.id] = params_.size(); params_.push_back(d);
            }
            val_.reset(new std::atomic<double>[params_.size() ? params_.size() : 1]); dirty_.reset(new std::atomic<bool>[params_.size() ? params_.size() : 1]);
            for (size_t i = 0; i < params_.size(); ++i) { val_[i].store(ctrl_->getParamNormalized(params_[i].id)); dirty_[i].store(false); }
            for (const auto& pv : pending_) if (setParam(pv.first, pv.second)) pushToController(pv.first, std::min(1.0, std::max(0.0, pv.second)));
            pending_.clear();
            hasEditor_ = false; { S::IPtr<S::IPlugView> v = S::IPtr<S::IPlugView>(ctrl_->createView(V::ViewType::kEditor)); hasEditor_ = v != nullptr; }
            handler_.onEdit = [this](uint32_t id, double v) { setParam(id, v); if (onUserEdit) onUserEdit(id, v); };
        } else { val_.reset(new std::atomic<double>[1]); dirty_.reset(new std::atomic<bool>[1]); }
        V::ProcessSetup ps{V::kRealtime, V::kSample32, kMaxBlock, sr_};
        if (proc_->setupProcessing(ps) != S::kResultOk) { err = TR("le plugin refuse ce réglage audio (", "the plugin refuses this audio setup (") + std::to_string((int)sr_) + " Hz)"; return false; }
        if (comp_->setActive(true) != S::kResultOk) { err = TR("le plugin n'a pas pu s'activer", "the plugin could not activate"); return false; }
        active_ = true;
        data_.prepare(*comp_, kMaxBlock, V::kSample32);
        for (int d = 0; d < 2; ++d) { V::AudioBusBuffers* b = d == 0 ? data_.inputs : data_.outputs; const int nb = d == 0 ? data_.numInputs : data_.numOutputs; for (int i = 0; i < nb; ++i) for (int ch = 0; ch < b[i].numChannels; ++ch) if (b[i].channelBuffers32 && b[i].channelBuffers32[ch]) std::memset(b[i].channelBuffers32[ch], 0, kMaxBlock * sizeof(float)); }
        if (data_.numInputs < 1 || data_.numOutputs < 1 || data_.inputs[0].numChannels != inCh_ || data_.outputs[0].numChannels != outCh_) { err = TR("tampons audio du plugin incohérents", "inconsistent plugin audio buffers"); return false; }
        data_.processMode = V::kRealtime; data_.symbolicSampleSize = V::kSample32;
        std::memset(&ctx_, 0, sizeof ctx_); ctx_.sampleRate = sr_; ctx_.tempo = 120.0; ctx_.timeSigNumerator = 4; ctx_.timeSigDenominator = 4;
        ctx_.state = V::ProcessContext::kPlaying | V::ProcessContext::kTempoValid | V::ProcessContext::kTimeSigValid;
        data_.processContext = &ctx_; data_.inputParameterChanges = &inChanges_; data_.outputParameterChanges = &outChanges_; data_.inputEvents = &inEvents_; data_.outputEvents = &outEvents_;
        proc_->setProcessing(true);   // certains plugins répondent « non implémenté » : sans importance
        processing_ = true;
        flushParams();
        latency_.store((int)proc_->getLatencySamples());
        return true;
    }
    // Envoie au plugin TOUTES ses valeurs de départ avant le premier vrai bloc (sinon certains partent de zéro : silence). Hors temps réel : les files grandissent ici, pas plus tard.
    void flushParams() {
        if (!ctrl_ || params_.empty()) return;
        syncFromController();
        std::memset(data_.inputs[0].channelBuffers32[0], 0, 64 * sizeof(float));
        for (int ch = 1; ch < inCh_; ++ch) std::memset(data_.inputs[0].channelBuffers32[ch], 0, 64 * sizeof(float));
        data_.numSamples = 64;
        anyDirty_.store(false);
        for (size_t i = 0; i < params_.size(); ++i) { dirty_[i].store(false); S::int32 qi = 0; if (V::IParamValueQueue* q = inChanges_.addParameterData(params_[i].id, qi)) { S::int32 pi = 0; q->addPoint(0, val_[i].load(), pi); } }
        proc_->process(data_);
        inChanges_.clearQueue(); outChanges_.clearQueue();
    }
    void teardown() {
        if (proc_ && processing_) proc_->setProcessing(false);
        if (comp_ && active_) comp_->setActive(false);
        if (ctrl_) ctrl_->setComponentHandler(nullptr);
        if (cpA_ && ctrl_) { S::FUnknownPtr<V::IConnectionPoint> b(ctrl_); if (b) cpA_->disconnect(b); }
        if (cpB_ && comp_) { S::FUnknownPtr<V::IConnectionPoint> a(comp_); if (a) cpB_->disconnect(a); }
        cpA_ = nullptr; cpB_ = nullptr;
        data_.unprepare();
        if (ctrl_ && ctrlInit_) ctrl_->terminate();
        ctrl_ = nullptr;
        if (comp_ && compInit_) comp_->terminate();
        proc_ = nullptr; comp_ = nullptr;
    }

public:
    std::function<void(uint32_t, double)> onUserEdit;   // appelé (fil de l'interface du plugin) quand l'utilisateur tourne un bouton dans la fenêtre du plugin
private:
    std::shared_ptr<Module> mod_; double sr_ = 48000; ClassInfo info_; int effIdx_ = 0;
    S::IPtr<V::IComponent> comp_; S::IPtr<V::IEditController> ctrl_; S::IPtr<V::IAudioProcessor> proc_;
    S::IPtr<V::ConnectionProxy> cpA_, cpB_;
    bool compInit_ = false, ctrlInit_ = false, sepController_ = false, active_ = false, processing_ = false, hasEditor_ = false;
    Handler handler_;
    int inCh_ = 1, outCh_ = 1; std::atomic<int> latency_{0};
    std::vector<ParamDesc> params_; std::unordered_map<uint32_t, size_t> index_;
    std::unique_ptr<std::atomic<double>[]> val_; std::unique_ptr<std::atomic<bool>[]> dirty_; std::atomic<bool> anyDirty_{false}; std::vector<std::pair<uint32_t, double>> pending_;
    V::HostProcessData data_; V::ProcessContext ctx_{}; V::ParameterChanges inChanges_, outChanges_; V::EventList inEvents_, outEvents_;
    std::atomic<bool> faulted_{false}; int failures_ = 0;
};

// Les fichiers .vst3 trouvés dans des dossiers (dossiers-plugins « bundle » ou fichiers seuls), sans rien charger.
struct Found { std::string path, name; };
inline std::vector<Found> scanFolders(const std::vector<std::string>& dirs, size_t maxFound = 600) {
    std::vector<Found> out; std::error_code ec;
    for (const std::string& d : dirs) {
        const fs::path root = pathFromUtf8(d); if (!fs::is_directory(root, ec)) continue;
        fs::recursive_directory_iterator it(root, fs::directory_options::skip_permission_denied, ec), end;
        for (; !ec && it != end && out.size() < maxFound; it.increment(ec)) {
            if (it.depth() > 3) { it.disable_recursion_pending(); continue; }
            const fs::path p = it->path();
            if (p.extension() != ".vst3") continue;
            if (it->is_directory(ec)) it.disable_recursion_pending();   // un bundle : on n'entre pas dedans
            Found f; f.path = p.u8string(); f.name = p.stem().u8string();
            bool dup = false; for (const Found& o : out) if (o.path == f.path) { dup = true; break; }
            if (!dup) out.push_back(f);
        }
    }
    std::sort(out.begin(), out.end(), [](const Found& a, const Found& b) { return a.name < b.name; });
    return out;
}

}  // namespace soriq::vst
