// Spike 0 : mesurer la latence réelle du retour casque sur CE PC, avant de construire quoi que ce soit.
// Windows seulement (WASAPI). Trois modes :
//   spike0 list                              liste les périphériques et les plus petites périodes que Windows accepte
//   spike0 loop  --cap N --ren M [--sec 20]  micro -> casque en direct, avec rattrapage de dérive ; affiche les chiffres
//   spike0 click --cap N --ren M [--sec 20]  mesure l'aller-retour réel (clics émis, retrouvés en capture) :
//                                            demande une boucle physique : câble de la sortie vers une entrée ligne
// ATTENTION : le mode click joue des clics à 20 % du volume. Baisse le volume du casque avant. Ne pas le mettre sur l'oreille.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <initguid.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <functiondiscoverykeys_devpkey.h>
#include <avrt.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

#include "../engine/core/drift_ring.hpp"
#include "../engine/core/latency_math.hpp"

using namespace soriq;

// Rouvrir un flux à chaud (redémarrage léger de l'audio) ne doit pas fermer tout le programme si Windows refuse : sur le fil qui lève gHrThrows, HR lance une exception au lieu de quitter.
struct HrFail { unsigned long hr; };
static thread_local bool gHrThrows = false;
template <class T> static void safeRelease(T*& p) { if (p) { p->Release(); p = nullptr; } }
static void explainHr(unsigned long h) {
    if (h == 0x8889000AUL) std::printf("-> Périphérique déjà utilisé en mode exclusif par une autre appli (une autre console audio, NVIDIA Broadcast, ton logiciel de stream, Discord...). Ferme-la puis réessaie.\n");
    else if (h == 0x88890008UL) std::printf("-> Format ou taille de tampon refusé par ce périphérique.\n");
    else if (h == 0x80070005UL) std::printf("-> Accès refusé : vérifie Paramètres > Confidentialité > Microphone.\n");
}
#define HR(expr) do { HRESULT _h = (expr); if (FAILED(_h)) { if (gHrThrows) throw HrFail{(unsigned long)_h}; std::printf("Erreur 0x%08lX à : %s (ligne %d)\n", (unsigned long)_h, #expr, __LINE__); explainHr((unsigned long)_h); std::exit(2); } } while (0)

static std::string narrow(const wchar_t* w) {
    if (!w) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
    std::string s(n > 0 ? n - 1 : 0, '\0');
    if (n > 1) WideCharToMultiByte(CP_UTF8, 0, w, -1, s.data(), n, nullptr, nullptr);
    return s;
}

static double qpcNowSeconds() {
    static LARGE_INTEGER f = [] { LARGE_INTEGER x; QueryPerformanceFrequency(&x); return x; }();
    LARGE_INTEGER c; QueryPerformanceCounter(&c);
    return static_cast<double>(c.QuadPart) / static_cast<double>(f.QuadPart);
}

struct Endpoint { std::string id, name; IMMDevice* dev = nullptr; };

static std::vector<Endpoint> listEndpoints(IMMDeviceEnumerator* en, EDataFlow flow) {
    std::vector<Endpoint> out;
    IMMDeviceCollection* coll = nullptr;
    HR(en->EnumAudioEndpoints(flow, DEVICE_STATE_ACTIVE, &coll));
    UINT n = 0; coll->GetCount(&n);
    for (UINT i = 0; i < n; ++i) {
        IMMDevice* d = nullptr; coll->Item(i, &d);
        LPWSTR id = nullptr; d->GetId(&id);
        IPropertyStore* ps = nullptr; d->OpenPropertyStore(STGM_READ, &ps);
        PROPVARIANT v; PropVariantInit(&v);
        std::string name = "(sans nom)";
        if (ps && SUCCEEDED(ps->GetValue(PKEY_Device_FriendlyName, &v)) && v.vt == VT_LPWSTR) name = narrow(v.pwszVal);
        PropVariantClear(&v); safeRelease(ps);
        out.push_back({narrow(id), name, d});
        CoTaskMemFree(id);
    }
    safeRelease(coll);
    // l'ordre rendu par Windows change d'un lancement à l'autre : on trie pour que les numéros restent stables
    std::sort(out.begin(), out.end(), [](const Endpoint& x, const Endpoint& y) { return x.name != y.name ? x.name < y.name : x.id < y.id; });
    return out;
}

static void printPeriods(IMMDevice* dev, const char* label) {
    IAudioClient* c = nullptr;
    HR(dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&c)));
    WAVEFORMATEX* mix = nullptr; HR(c->GetMixFormat(&mix));
    std::printf("    %s : format de mixage %lu Hz, %u canaux, %u bits\n", label, mix->nSamplesPerSec, mix->nChannels, mix->wBitsPerSample);
    REFERENCE_TIME defP = 0, minP = 0; c->GetDevicePeriod(&defP, &minP);
    std::printf("    ancienne API : période par défaut %.2f ms, minimale %.2f ms\n", defP / 10000.0, minP / 10000.0);
    IAudioClient3* c3 = nullptr;
    if (SUCCEEDED(c->QueryInterface(__uuidof(IAudioClient3), reinterpret_cast<void**>(&c3)))) {
        UINT32 def = 0, fund = 0, mn = 0, mx = 0;
        if (SUCCEEDED(c3->GetSharedModeEnginePeriod(mix, &def, &fund, &mn, &mx))) {
            const double sr = mix->nSamplesPerSec;
            std::printf("    IAudioClient3 (partagé) : défaut %u images (%.2f ms), pas %u, MINIMUM %u images (%.2f ms), maximum %u\n",
                        def, framesToMs(def, sr), fund, mn, framesToMs(mn, sr), mx);
        } else std::printf("    IAudioClient3 : périodes non disponibles pour ce format\n");
        safeRelease(c3);
    } else std::printf("    IAudioClient3 absent (Windows trop ancien ?)\n");
    CoTaskMemFree(mix); safeRelease(c);
}

static int cmdList(IMMDeviceEnumerator* en) {
    for (EDataFlow flow : {eCapture, eRender}) {
        std::printf("\n%s :\n", flow == eCapture ? "ENTRÉES (micros)" : "SORTIES (casques, enceintes)");
        auto eps = listEndpoints(en, flow);
        for (size_t i = 0; i < eps.size(); ++i) {
            std::printf("  [%zu] %s\n", i, eps[i].name.c_str());
            printPeriods(eps[i].dev, "info");
        }
        if (eps.empty()) std::printf("  (aucun)\n");
    }
    std::printf("\nUtilise ensuite : spike0 loop --cap <n entrée> --ren <n sortie>\n");
    return 0;
}

// -------------------------------------------------------------------------------------------------
// Flux WASAPI partagé à petite période (IAudioClient3), en mode événement.
struct Stream {
    IAudioClient* client = nullptr;
    IAudioClient3* c3 = nullptr;
    IAudioCaptureClient* cap = nullptr;
    IAudioRenderClient* ren = nullptr;
    HANDLE event = nullptr;
    WAVEFORMATEX* fmt = nullptr;
    UINT32 bufferFrames = 0, periodFrames = 0;
    double latencyMs = 0;
    bool isCapture = false;
};

static bool openStream(Stream& s, IMMDevice* dev, bool capture, UINT32 forcePeriod) {
    s.isCapture = capture;
    HR(dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&s.client)));
    HR(s.client->GetMixFormat(&s.fmt));
    s.event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (SUCCEEDED(s.client->QueryInterface(__uuidof(IAudioClient3), reinterpret_cast<void**>(&s.c3)))) {
        UINT32 def = 0, fund = 0, mn = 0, mx = 0;
        HR(s.c3->GetSharedModeEnginePeriod(s.fmt, &def, &fund, &mn, &mx));
        s.periodFrames = forcePeriod ? std::max(forcePeriod, mn) : mn;
        // arrondir à un multiple du pas
        if (fund) s.periodFrames = ((s.periodFrames + fund - 1) / fund) * fund;
        HR(s.c3->InitializeSharedAudioStream(AUDCLNT_STREAMFLAGS_EVENTCALLBACK, s.periodFrames, s.fmt, nullptr));
    } else {
        REFERENCE_TIME defP = 0, minP = 0; s.client->GetDevicePeriod(&defP, &minP);
        HR(s.client->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_EVENTCALLBACK, defP, 0, s.fmt, nullptr));
        s.periodFrames = static_cast<UINT32>(defP * s.fmt->nSamplesPerSec / 10000000);
    }
    HR(s.client->SetEventHandle(s.event));
    HR(s.client->GetBufferSize(&s.bufferFrames));
    REFERENCE_TIME lat = 0; s.client->GetStreamLatency(&lat);
    s.latencyMs = lat / 10000.0;
    if (capture) HR(s.client->GetService(__uuidof(IAudioCaptureClient), reinterpret_cast<void**>(&s.cap)));
    else         HR(s.client->GetService(__uuidof(IAudioRenderClient), reinterpret_cast<void**>(&s.ren)));
    return true;
}

static void closeStream(Stream& s) {
    if (s.client) s.client->Stop();
    safeRelease(s.cap); safeRelease(s.ren); safeRelease(s.c3); safeRelease(s.client);
    if (s.fmt) { CoTaskMemFree(s.fmt); s.fmt = nullptr; }
    if (s.event) { CloseHandle(s.event); s.event = nullptr; }
}

static bool isFloat(const WAVEFORMATEX* f) {
    if (f->wFormatTag == WAVE_FORMAT_IEEE_FLOAT) return true;
    if (f->wFormatTag == WAVE_FORMAT_EXTENSIBLE && f->cbSize >= 22) {
        const auto* e = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(f);
        return e->SubFormat.Data1 == WAVE_FORMAT_IEEE_FLOAT;
    }
    return false;
}

static void setRealtimePriority() {
    DWORD idx = 0;
    AvSetMmThreadCharacteristicsW(L"Pro Audio", &idx);   // classe de planification « Pro Audio »
}

// -------------------------------------------------------------------------------------------------
struct Args { int cap = 0, ren = 0, sec = 20; unsigned frames = 0; double target = -1.0, ms = 3.0; std::string capName, renName; };

static Args parseArgs(int argc, char** argv) {
    Args a;
    for (int i = 2; i + 1 < argc; i += 2) {
        std::string k = argv[i];
        const std::string v = argv[i + 1];
        const bool isNum = !v.empty() && v.find_first_not_of("0123456789") == std::string::npos;
        if (k == "--cap") { if (isNum) a.cap = std::atoi(v.c_str()); else a.capName = v; }
        else if (k == "--ren") { if (isNum) a.ren = std::atoi(v.c_str()); else a.renName = v; }
        else if (k == "--sec") a.sec = std::atoi(argv[i + 1]);
        else if (k == "--frames") a.frames = static_cast<unsigned>(std::atoi(argv[i + 1]));
        else if (k == "--target") a.target = std::atof(argv[i + 1]);
        else if (k == "--ms") a.ms = std::atof(argv[i + 1]);
    }
    return a;
}


// Choix d'un périphérique par numéro OU par morceau de nom (ex. « fifine »). Renvoie -1 si introuvable ou ambigu.
static int resolveEndpoint(const std::vector<Endpoint>& eps, int idx, const std::string& name, const char* what) {
    if (name.empty()) return (idx >= 0 && idx < (int)eps.size()) ? idx : -1;
    auto lower = [](std::string x) { for (auto& c : x) c = (char)std::tolower((unsigned char)c); return x; };
    const std::string needle = lower(name);
    for (size_t i = 0; i < eps.size(); ++i) if (lower(eps[i].name) == needle) return (int)i;     // nom complet exact : jamais ambigu (cas d'un nom qui en contient un autre)
    int found = -1, count = 0;
    for (size_t i = 0; i < eps.size(); ++i) if (lower(eps[i].name).find(needle) != std::string::npos) { found = (int)i; ++count; }
    if (count == 1) return found;
    std::printf("%s « %s » : %d correspondances. Précise davantage.\n", what, name.c_str(), count);
    for (size_t i = 0; i < eps.size(); ++i) if (lower(eps[i].name).find(needle) != std::string::npos) std::printf("   - %s\n", eps[i].name.c_str());
    return -1;
}

static std::atomic<bool> gStop{false};

// Micro -> casque avec rattrapage de dérive.
static int cmdLoop(IMMDeviceEnumerator* en, const Args& a) {
    auto caps = listEndpoints(en, eCapture), rens = listEndpoints(en, eRender);
    const int ci = resolveEndpoint(caps, a.cap, a.capName, "Entrée"), ri = resolveEndpoint(rens, a.ren, a.renName, "Sortie");
    if (ci < 0 || ri < 0) { std::printf("Périphérique introuvable (lance « spike0 list »).\n"); return 1; }
    Stream cs, rs;
    std::printf("Ouverture de l'entrée : %s\n", caps[ci].name.c_str()); std::fflush(stdout);
    openStream(cs, caps[ci].dev, true, a.frames);
    std::printf("Ouverture de la sortie : %s\n", rens[ri].name.c_str()); std::fflush(stdout);
    openStream(rs, rens[ri].dev, false, a.frames);
    if (!isFloat(cs.fmt) || !isFloat(rs.fmt)) { std::printf("Format de mixage non flottant : non géré par ce test.\n"); return 1; }
    if (cs.fmt->nSamplesPerSec != rs.fmt->nSamplesPerSec) {
        std::printf("Fréquences différentes (%lu Hz entrée, %lu Hz sortie). Mets les deux à la même valeur dans les réglages son de Windows (Propriétés > Avancé) et relance.\n",
                    cs.fmt->nSamplesPerSec, rs.fmt->nSamplesPerSec);
        return 1;
    }
    const double sr = cs.fmt->nSamplesPerSec;
    const bool sameDevice = caps[ci].name == rens[ri].name;
    std::printf("\nEntrée : %s\n  période %u images (%.2f ms), tampon %u, latence déclarée du flux %.2f ms\n", caps[ci].name.c_str(), cs.periodFrames, framesToMs(cs.periodFrames, sr), cs.bufferFrames, cs.latencyMs);
    std::printf("Sortie : %s\n  période %u images (%.2f ms), tampon %u, latence déclarée du flux %.2f ms\n", rens[ri].name.c_str(), rs.periodFrames, framesToMs(rs.periodFrames, sr), rs.bufferFrames, rs.latencyMs);
    std::printf("\nMise en route pour %d s. Parle dans le micro et écoute (casque conseillé pour éviter le larsen).\n", a.sec);

    RingBuffer ring(1 << 14);
    ProducerClock clk(sr, cs.periodFrames);
    DriftReader reader(ring, clk, a.target >= 0 ? a.target : 40.0, sr);
    std::atomic<unsigned long> capBlocks{0}, overruns{0};
    std::atomic<double> peak{0.0}, rawPeak{0.0};
    std::atomic<unsigned long> silentBlocks{0};
    double ivMin = 1e9, ivMax = 0, ivSum = 0, ivSq = 0, lastT = 0; unsigned long ivN = 0;   // intervalles entre blocs de capture (ms)

    std::thread capThread([&] {
        setRealtimePriority();
        std::vector<float> mono;
        while (!gStop) {
            if (WaitForSingleObject(cs.event, 200) != WAIT_OBJECT_0) continue;
            for (;;) {
                BYTE* data = nullptr; UINT32 n = 0; DWORD flags = 0; UINT64 devPos = 0, qpcPos = 0;
                HRESULT h = cs.cap->GetBuffer(&data, &n, &flags, &devPos, &qpcPos);
                if (h == AUDCLNT_S_BUFFER_EMPTY || FAILED(h) || n == 0) break;
                mono.assign(n, 0.f);
                if (flags & AUDCLNT_BUFFERFLAGS_SILENT) { ++silentBlocks; }
                else {
                    const float* f = reinterpret_cast<const float*>(data);
                    const int ch = cs.fmt->nChannels;
                    double rp = rawPeak.load();
                    for (UINT32 i = 0; i < n; ++i) { float s = 0; for (int c = 0; c < ch; ++c) s += f[i * ch + c]; mono[i] = s / ch; rp = std::max(rp, (double)std::fabs(mono[i])); }
                    rawPeak.store(rp);
                }
                cs.cap->ReleaseBuffer(n);
                if (ring.write(mono.data(), n) < n) ++overruns;
                // heure d'arrivée du bloc = horodatage QPC de sa première image + sa durée (valeur en unités de 100 ns)
                const double t = static_cast<double>(qpcPos) * 1e-7 + n / sr;
                clk.onBlock(t, n);
                if (lastT > 0 && capBlocks > 200) { const double iv = (t - lastT) * 1000.0; ivMin = std::min(ivMin, iv); ivMax = std::max(ivMax, iv); ivSum += iv; ivSq += iv * iv; ++ivN; }
                lastT = t;
                ++capBlocks;
            }
        }
    });

    double rawSeen = 0; unsigned long renBlocks = 0, glitches = 0;
    bool started = false, warmedUp = false; double tStart = 0;
    std::thread renThread([&] {
        setRealtimePriority();
        std::vector<float> mono;
        while (!gStop) {
            if (WaitForSingleObject(rs.event, 200) != WAIT_OBJECT_0) continue;
            UINT32 pad = 0; rs.client->GetCurrentPadding(&pad);
            UINT32 n = rs.bufferFrames - pad;
            if (n == 0) continue;
            BYTE* data = nullptr;
            if (FAILED(rs.ren->GetBuffer(n, &data))) { ++glitches; continue; }
            mono.assign(n, 0.f);
            // mise en route : on attend que la file contienne de quoi lire, sinon on joue du silence
            if (!started) {
                if (ring.available() < n + 40) { std::memset(data, 0, sizeof(float) * n * rs.fmt->nChannels); rs.ren->ReleaseBuffer(n, 0); continue; }
                started = true; tStart = qpcNowSeconds();
            }
            reader.read(mono.data(), n, qpcNowSeconds());
            if (!warmedUp && qpcNowSeconds() - tStart > 2.0) { reader.clearStats(); warmedUp = true; }   // on ignore la mise en régime
            float* f = reinterpret_cast<float*>(data);
            const int ch = rs.fmt->nChannels;
            double pk = peak.load();
            for (UINT32 i = 0; i < n; ++i) { for (int c = 0; c < ch; ++c) f[i * ch + c] = mono[i]; pk = std::max(pk, (double)std::fabs(mono[i])); }
            peak.store(pk);
            rs.ren->ReleaseBuffer(n, 0);
            ++renBlocks;
        }
    });

    HR(cs.client->Start());
    HR(rs.client->Start());
    for (int sec = 0; sec < a.sec; ++sec) {
        Sleep(1000);
        const double p = rawPeak.exchange(0.0);
        const int bars = std::min(30, static_cast<int>(p * 60));
        std::printf("  micro %2d s  %-30s %.3f%s\n", sec + 1, std::string(bars, '#').c_str(), p, p < 0.001 ? "  (silence)" : "");
        std::fflush(stdout);
        if (p > 0) rawSeen = std::max(rawSeen, p);
    }
    gStop = true;
    capThread.join(); renThread.join();

    const DriftStats& st = reader.stats();
    const double ringMs = framesToMs((st.minLeft + st.maxLeft) / 2.0, sr);
    const double floorMs = framesToMs(cs.periodFrames, sr) + framesToMs(rs.periodFrames, sr) + ringMs;
    const double declared = floorMs;
    std::printf("\n================ RÉSULTATS ================\n");
    std::printf("blocs capture %lu, blocs sortie %lu, trous de sortie %lu\n", capBlocks.load(), renBlocks, glitches);
    std::printf("file entre les deux horloges : de %.0f à %.0f images (≈ %.2f ms ajoutés), underruns %lu, débordements %lu\n", st.minLeft, st.maxLeft, ringMs, st.underruns, overruns.load());
    std::printf("rapport de lecture final : %.6f (écart d'horloge estimé %+.0f ppm)\n", st.lastRatio, (st.lastRatio - 1.0) * 1e6);
    if (ivN > 10) { const double mean = ivSum / ivN, sd = std::sqrt(std::max(0.0, ivSq / ivN - mean * mean));
        std::printf("régularité des blocs de capture : moyenne %.2f ms, écart-type %.2f ms, min %.2f, max %.2f (sur %lu blocs)\n", mean, sd, ivMin, ivMax, ivN); }
    std::printf("capture brute : %lu blocs marqués « silence » par Windows sur %lu, crête brute %.3f, format %s %u bits %u canaux\n",
                silentBlocks.load(), capBlocks.load(), rawSeen,
                cs.fmt->wFormatTag == WAVE_FORMAT_IEEE_FLOAT ? "float" : (cs.fmt->wFormatTag == WAVE_FORMAT_EXTENSIBLE ? "extensible" : "autre"), (unsigned)cs.fmt->wBitsPerSample, (unsigned)cs.fmt->nChannels);
    if (silentBlocks.load() > capBlocks.load() / 2) std::printf("-> Windows renvoie du silence à ce programme. Vérifie Paramètres > Confidentialité > Microphone : « Autoriser les applications de bureau à accéder au microphone » doit être activé.\n");
    std::printf("niveau de crête entendu : %.3f %s\n", peak.load(), peak.load() < 0.001 ? "(RIEN entendu : micro muet ou mauvais périphérique ?)" : "");
    std::printf("\nPLANCHER théorique micro -> casque (période d'entrée + période de sortie + file) : %.2f ms (%s)\n", declared,
                gradeLatency(declared) == Grade::Ok ? "bon" : gradeLatency(declared) == Grade::Warn ? "moyen" : "élevé");
    if (sameDevice) std::printf("(entrée et sortie semblent être le même appareil : pas de rattrapage de dérive nécessaire)\n");
    std::printf("⚠ C'est la valeur DÉCLARÉE. La vraie se mesure avec « spike0 click » (boucle câblée) ou le test du claquement (voir README).\n");
    closeStream(cs); closeStream(rs);
    return 0;
}


// -------------------------------------------------------------------------------------------------
// Mode EXCLUSIF : l'appli prend le périphérique pour elle seule (les autres applis n'y ont plus accès pendant le test).
// C'est le seul moyen, avec ASIO, de descendre sous les 10 ms en WASAPI sur un micro USB comme le SC3.
struct ExclFmt { int ch = 2, bits = 16, valid = 16; WAVEFORMATEXTENSIBLE wf{}; };

static const GUID kSubtypePcm = {0x00000001, 0x0000, 0x0010, {0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71}};

static bool pickExclFormat(IAudioClient* c, double sr, ExclFmt& out) {
    const int chs[] = {2, 1};
    const int bitsList[][2] = {{16, 16}, {32, 24}, {32, 32}};   // {conteneur, bits utiles} ; 24 bits « empaquetés » non gérés
    for (int ch : chs) for (const auto& b : bitsList) {
        WAVEFORMATEXTENSIBLE w{};
        w.Format.wFormatTag = WAVE_FORMAT_EXTENSIBLE;
        w.Format.nChannels = (WORD)ch;
        w.Format.nSamplesPerSec = (DWORD)sr;
        w.Format.wBitsPerSample = (WORD)b[0];
        w.Format.nBlockAlign = (WORD)(ch * b[0] / 8);
        w.Format.nAvgBytesPerSec = w.Format.nSamplesPerSec * w.Format.nBlockAlign;
        w.Format.cbSize = 22;
        w.Samples.wValidBitsPerSample = (WORD)b[1];
        w.dwChannelMask = ch == 2 ? 3 : 4;
        w.SubFormat = kSubtypePcm;
        if (c->IsFormatSupported(AUDCLNT_SHAREMODE_EXCLUSIVE, &w.Format, nullptr) == S_OK) { out.ch = ch; out.bits = b[0]; out.valid = b[1]; out.wf = w; return true; }
    }
    return false;
}

static bool openExcl(Stream& s, ExclFmt& f, IMMDevice* dev, bool capture, double wantMs, double sr) {
    s.isCapture = capture;
    HR(dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&s.client)));
    if (!pickExclFormat(s.client, sr, f)) { if (gHrThrows) throw HrFail{0x88890008UL}; std::printf("Ce périphérique n'accepte aucun format exclusif testé (16 bits, 24 bits ou 32 bits à %.0f Hz).\n", sr); std::exit(3); }
    REFERENCE_TIME defP = 0, minP = 0; HR(s.client->GetDevicePeriod(&defP, &minP));
    REFERENCE_TIME dur = std::max<REFERENCE_TIME>(minP, static_cast<REFERENCE_TIME>(wantMs * 10000.0));
    s.event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    HRESULT h = s.client->Initialize(AUDCLNT_SHAREMODE_EXCLUSIVE, AUDCLNT_STREAMFLAGS_EVENTCALLBACK, dur, dur, &f.wf.Format, nullptr);
    if (h == AUDCLNT_E_BUFFER_SIZE_NOT_ALIGNED) {            // le pilote veut une taille alignée : on la lui demande puis on recommence
        UINT32 al = 0; HR(s.client->GetBufferSize(&al));
        safeRelease(s.client);
        HR(dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&s.client)));
        dur = static_cast<REFERENCE_TIME>(10000000.0 / sr * al + 0.5);
        h = s.client->Initialize(AUDCLNT_SHAREMODE_EXCLUSIVE, AUDCLNT_STREAMFLAGS_EVENTCALLBACK, dur, dur, &f.wf.Format, nullptr);
    }
    HR(h);
    HR(s.client->SetEventHandle(s.event));
    HR(s.client->GetBufferSize(&s.bufferFrames));
    s.periodFrames = s.bufferFrames;
    if (capture) HR(s.client->GetService(__uuidof(IAudioCaptureClient), reinterpret_cast<void**>(&s.cap)));
    else HR(s.client->GetService(__uuidof(IAudioRenderClient), reinterpret_cast<void**>(&s.ren)));
    return true;
}

static float sampleToFloat(const BYTE* p, int bits) {
    if (bits == 16) return *reinterpret_cast<const int16_t*>(p) / 32768.0f;
    return static_cast<float>(*reinterpret_cast<const int32_t*>(p) / 2147483648.0);
}
static void floatToSample(BYTE* p, int bits, float v) {
    v = std::max(-1.0f, std::min(1.0f, v));
    if (bits == 16) *reinterpret_cast<int16_t*>(p) = static_cast<int16_t>(v * 32767.0f);
    else *reinterpret_cast<int32_t*>(p) = static_cast<int32_t>(static_cast<double>(v) * 2147483647.0);
}

static int cmdExcl(IMMDeviceEnumerator* en, const Args& a) {
    auto caps = listEndpoints(en, eCapture), rens = listEndpoints(en, eRender);
    const int ci = resolveEndpoint(caps, a.cap, a.capName, "Entrée"), ri = resolveEndpoint(rens, a.ren, a.renName, "Sortie");
    if (ci < 0 || ri < 0) { std::printf("Périphérique introuvable (lance « spike0 list »).\n"); return 1; }
    const double sr = 48000.0;
    std::printf("MODE EXCLUSIF : les autres applis perdent l'accès à ces périphériques pendant le test (autre console audio, logiciel de stream, Discord...).\n");
    Stream cs, rs; ExclFmt cf, rf;
    std::printf("Ouverture de l'entrée : %s\n", caps[ci].name.c_str()); std::fflush(stdout);
    openExcl(cs, cf, caps[ci].dev, true, a.ms, sr);
    std::printf("Ouverture de la sortie : %s\n", rens[ri].name.c_str()); std::fflush(stdout);
    openExcl(rs, rf, rens[ri].dev, false, a.ms, sr);
    std::printf("\nEntrée : %d canaux, %d bits (%d utiles), tampon %u images = %.2f ms\n", cf.ch, cf.bits, cf.valid, cs.bufferFrames, framesToMs(cs.bufferFrames, sr));
    std::printf("Sortie : %d canaux, %d bits (%d utiles), tampon %u images = %.2f ms\n", rf.ch, rf.bits, rf.valid, rs.bufferFrames, framesToMs(rs.bufferFrames, sr));
    std::printf("\nMise en route pour %d s. Parle dans le micro.\n", a.sec);

    const double target = a.target >= 0 ? a.target : std::max(40.0, 0.75 * cs.bufferFrames);
    RingBuffer ring(1 << 14);
    ProducerClock clk(sr, cs.bufferFrames);
    DriftReader reader(ring, clk, target, sr);
    std::atomic<unsigned long> capBlocks{0}, overruns{0}, silentBlocks{0};
    std::atomic<double> peak{0.0}, rawPeak{0.0};
    double ivMin = 1e9, ivMax = 0, ivSum = 0, ivSq = 0, lastT = 0; unsigned long ivN = 0;

    std::thread capThread([&] {
        setRealtimePriority();
        std::vector<float> mono;
        while (!gStop) {
            if (WaitForSingleObject(cs.event, 200) != WAIT_OBJECT_0) continue;
            for (;;) {
                BYTE* data = nullptr; UINT32 n = 0; DWORD flags = 0; UINT64 devPos = 0, qpcPos = 0;
                HRESULT h = cs.cap->GetBuffer(&data, &n, &flags, &devPos, &qpcPos);
                if (h == AUDCLNT_S_BUFFER_EMPTY || FAILED(h) || n == 0) break;
                mono.assign(n, 0.f);
                if (flags & AUDCLNT_BUFFERFLAGS_SILENT) ++silentBlocks;
                else {
                    const int bytes = cf.bits / 8; double rp = rawPeak.load();
                    for (UINT32 i = 0; i < n; ++i) { float s = 0; for (int c = 0; c < cf.ch; ++c) s += sampleToFloat(data + (i * cf.ch + c) * bytes, cf.bits); mono[i] = s / cf.ch; rp = std::max(rp, (double)std::fabs(mono[i])); }
                    rawPeak.store(rp);
                }
                cs.cap->ReleaseBuffer(n);
                if (ring.write(mono.data(), n) < n) ++overruns;
                const double t = static_cast<double>(qpcPos) * 1e-7 + n / sr;
                clk.onBlock(t, n);
                if (lastT > 0 && capBlocks > 200) { const double iv = (t - lastT) * 1000.0; ivMin = std::min(ivMin, iv); ivMax = std::max(ivMax, iv); ivSum += iv; ivSq += iv * iv; ++ivN; }
                lastT = t; ++capBlocks;
            }
        }
    });

    unsigned long renBlocks = 0, glitches = 0, renEvents = 0, renTimeouts = 0; bool started = false, warmedUp = false; double tStart = 0;
    double rvMin = 1e9, rvMax = 0, rvSum = 0; unsigned long rvN = 0, silenceFill = 0; double lastRen = 0;
    std::thread renThread([&] {
        setRealtimePriority();
        std::vector<float> mono;
        while (!gStop) {
            if (WaitForSingleObject(rs.event, 200) != WAIT_OBJECT_0) { ++renTimeouts; continue; }
            ++renEvents;
            { const double tn = qpcNowSeconds(); if (lastRen > 0 && renEvents > 400) { const double iv = (tn - lastRen) * 1000.0; rvMin = std::min(rvMin, iv); rvMax = std::max(rvMax, iv); rvSum += iv; ++rvN; } lastRen = tn; }
            const UINT32 n = rs.bufferFrames;                      // en exclusif événementiel : on remplit tout le tampon à chaque événement
            BYTE* data = nullptr;
            if (FAILED(rs.ren->GetBuffer(n, &data))) { ++glitches; continue; }
            const int bytes = rf.bits / 8;
            mono.assign(n, 0.f);
            if (!started) {
                if (ring.available() < n + 40) { std::memset(data, 0, (size_t)n * rf.ch * bytes); rs.ren->ReleaseBuffer(n, 0); ++silenceFill; continue; }
                started = true; tStart = qpcNowSeconds();
            }
            reader.read(mono.data(), n, qpcNowSeconds());
            if (!warmedUp && qpcNowSeconds() - tStart > 2.0) { reader.clearStats(); warmedUp = true; }
            double pk = peak.load();
            for (UINT32 i = 0; i < n; ++i) { for (int c = 0; c < rf.ch; ++c) floatToSample(data + (i * rf.ch + c) * bytes, rf.bits, mono[i]); pk = std::max(pk, (double)std::fabs(mono[i])); }
            peak.store(pk);
            rs.ren->ReleaseBuffer(n, 0);
            ++renBlocks;
        }
    });

    { BYTE* d0 = nullptr; HR(rs.ren->GetBuffer(rs.bufferFrames, &d0)); HR(rs.ren->ReleaseBuffer(rs.bufferFrames, AUDCLNT_BUFFERFLAGS_SILENT)); }
    HR(cs.client->Start());
    HR(rs.client->Start());
    double rawSeen = 0;
    for (int sec = 0; sec < a.sec; ++sec) {
        Sleep(1000);
        const double p = rawPeak.exchange(0.0);
        const int bars = std::min(30, static_cast<int>(p * 60));
        std::printf("  micro %2d s  %-30s %.3f%s\n", sec + 1, std::string(bars, '#').c_str(), p, p < 0.001 ? "  (silence)" : "");
        std::fflush(stdout);
        rawSeen = std::max(rawSeen, p);
    }
    gStop = true;
    capThread.join(); renThread.join();

    const DriftStats& st = reader.stats();
    const double ringMs = framesToMs((st.minLeft + st.maxLeft) / 2.0, sr);
    const double floorMs = framesToMs(cs.bufferFrames, sr) + framesToMs(rs.bufferFrames, sr) + ringMs;
    std::printf("\n================ RÉSULTATS (EXCLUSIF) ================\n");
    std::printf("blocs capture %lu, blocs sortie %lu, trous de sortie %lu\n", capBlocks.load(), renBlocks, glitches);
    std::printf("file entre les deux horloges : de %.0f à %.0f images (≈ %.2f ms ajoutés, visée %.0f), underruns %lu, débordements %lu\n", st.minLeft, st.maxLeft, ringMs, target, st.underruns, overruns.load());
    std::printf("rapport de lecture final : %.6f (écart d'horloge estimé %+.0f ppm)\n", st.lastRatio, (st.lastRatio - 1.0) * 1e6);
    if (ivN > 10) { const double mean = ivSum / ivN, sd = std::sqrt(std::max(0.0, ivSq / ivN - mean * mean));
        std::printf("régularité des blocs de capture : moyenne %.2f ms, écart-type %.2f ms, min %.2f, max %.2f (sur %lu blocs)\n", mean, sd, ivMin, ivMax, ivN); }
    std::printf("événements de sortie : %lu reçus (attendus ≈ %lu), %lu délais dépassés, %lu remplis de silence au démarrage\n", renEvents, (unsigned long)(a.sec * 1000.0 / framesToMs(rs.bufferFrames, sr)), renTimeouts, silenceFill);
    if (rvN > 10) std::printf("régularité des événements de sortie : moyenne %.2f ms, min %.2f, max %.2f\n", rvSum / rvN, rvMin, rvMax);
    std::printf("capture brute : %lu blocs « silence » sur %lu, crête brute %.3f\n", silentBlocks.load(), capBlocks.load(), rawSeen);
    std::printf("niveau de crête entendu : %.3f\n", peak.load());
    std::printf("\nPLANCHER théorique micro -> casque (tampon d'entrée + tampon de sortie + file) : %.2f ms (%s)\n", floorMs,
                gradeLatency(floorMs) == Grade::Ok ? "bon" : gradeLatency(floorMs) == Grade::Warn ? "moyen" : "élevé");
    std::printf("⚠ Estimation, pas une mesure acoustique. Les pilotes USB ajoutent encore du délai en interne.\n");
    closeStream(cs); closeStream(rs);
    return 0;
}

// Aller-retour réel : clics émis en sortie, retrouvés en entrée. Sur une boucle câblée, le résultat = latence
// « app écrit dans le tampon de sortie » -> « app voit le son revenir », c'est-à-dire ce que traverse la voix
// dans une chaîne micro -> casque sans file ni traitement.
static int cmdClick(IMMDeviceEnumerator* en, const Args& a) {
    auto caps = listEndpoints(en, eCapture), rens = listEndpoints(en, eRender);
    const int ci = resolveEndpoint(caps, a.cap, a.capName, "Entrée"), ri = resolveEndpoint(rens, a.ren, a.renName, "Sortie");
    if (ci < 0 || ri < 0) { std::printf("Périphérique introuvable (lance « spike0 list »).\n"); return 1; }
    Stream cs, rs;
    std::printf("Ouverture de l'entrée : %s\n", caps[ci].name.c_str()); std::fflush(stdout);
    openStream(cs, caps[ci].dev, true, a.frames);
    std::printf("Ouverture de la sortie : %s\n", rens[ri].name.c_str()); std::fflush(stdout);
    openStream(rs, rens[ri].dev, false, a.frames);
    if (!isFloat(cs.fmt) || !isFloat(rs.fmt) || cs.fmt->nSamplesPerSec != rs.fmt->nSamplesPerSec) { std::printf("Formats incompatibles (voir « loop »).\n"); return 1; }
    const double sr = cs.fmt->nSamplesPerSec;
    std::printf("\nMesure de l'aller-retour pendant %d s. Clics à 20 %% du volume : baisse le volume du casque, ne le porte pas.\n", a.sec);
    std::printf("Il faut une boucle : câble de la sortie vers une entrée ligne, ou haut-parleur contre le micro (alors ajoute ≈ 3 ms par mètre).\n");

    std::atomic<double> lastSubmit{-1.0};
    std::atomic<bool> armed{false};
    std::vector<double> lags;
    double noisePeak = 0.0; unsigned long noiseBlocks = 0;
    const double t0 = qpcNowSeconds();

    std::thread capThread([&] {
        setRealtimePriority();
        double lastDetect = -1.0;
        while (!gStop) {
            if (WaitForSingleObject(cs.event, 200) != WAIT_OBJECT_0) continue;
            for (;;) {
                BYTE* data = nullptr; UINT32 n = 0; DWORD flags = 0; UINT64 dp = 0, qp = 0;
                HRESULT h = cs.cap->GetBuffer(&data, &n, &flags, &dp, &qp);
                if (h == AUDCLNT_S_BUFFER_EMPTY || FAILED(h) || n == 0) break;
                const double tNow = qpcNowSeconds();
                double pk = 0;
                if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT)) {
                    const float* f = reinterpret_cast<const float*>(data);
                    const int ch = cs.fmt->nChannels;
                    for (UINT32 i = 0; i < n * ch; ++i) pk = std::max(pk, (double)std::fabs(f[i]));
                }
                cs.cap->ReleaseBuffer(n);
                if (tNow - t0 < 1.0) { noisePeak = std::max(noisePeak, pk); ++noiseBlocks; continue; }   // 1 s de bruit de fond
                const double thr = std::max(0.02, noisePeak * 6.0);
                const double sub = lastSubmit.load();
                if (armed.load() && sub > 0 && pk > thr && tNow - lastDetect > 0.2) {
                    const double lag = (tNow - sub) * 1000.0;
                    if (lag > 0.5 && lag < 400.0) lags.push_back(lag);
                    lastDetect = tNow; armed.store(false);
                }
            }
        }
    });

    std::thread renThread([&] {
        setRealtimePriority();
        double nextClick = qpcNowSeconds() + 1.5;
        const UINT32 clickLen = static_cast<UINT32>(sr * 0.002);   // 2 ms
        while (!gStop) {
            if (WaitForSingleObject(rs.event, 200) != WAIT_OBJECT_0) continue;
            UINT32 pad = 0; rs.client->GetCurrentPadding(&pad);
            UINT32 n = rs.bufferFrames - pad;
            if (n == 0) continue;
            BYTE* data = nullptr;
            if (FAILED(rs.ren->GetBuffer(n, &data))) continue;
            float* f = reinterpret_cast<float*>(data);
            const int ch = rs.fmt->nChannels;
            std::memset(f, 0, sizeof(float) * n * ch);
            const double now = qpcNowSeconds();
            if (now >= nextClick && n >= clickLen) {
                for (UINT32 i = 0; i < clickLen; ++i) {
                    const float v = 0.2f * std::sin(2.0f * 3.14159265f * 1000.0f * i / (float)sr) * (1.0f - (float)i / clickLen);
                    for (int c = 0; c < ch; ++c) f[i * ch + c] = v;
                }
                lastSubmit.store(now); armed.store(true);
                nextClick = now + 0.5;
            }
            rs.ren->ReleaseBuffer(n, 0);
        }
    });

    HR(cs.client->Start()); HR(rs.client->Start());
    Sleep(a.sec * 1000);
    gStop = true; capThread.join(); renThread.join();

    std::printf("\n================ RÉSULTATS ================\n");
    std::printf("bruit de fond mesuré : crête %.4f\n", noisePeak);
    if (lags.size() < 5) {
        std::printf("Seulement %zu clic(s) retrouvé(s) : la boucle ne fonctionne pas (câble ? volume trop bas ? entrée muette ?).\n", lags.size());
    } else {
        std::sort(lags.begin(), lags.end());
        double sum = 0; for (double l : lags) sum += l;
        const double mean = sum / lags.size(), med = lags[lags.size() / 2];
        double var = 0; for (double l : lags) var += (l - mean) * (l - mean);
        std::printf("%zu clics retrouvés. Aller-retour mesuré : moyenne %.2f ms, médiane %.2f ms, min %.2f ms, max %.2f ms, écart-type %.2f ms\n",
                    lags.size(), mean, med, lags.front(), lags.back(), std::sqrt(var / lags.size()));
        std::printf("Période entrée %u images (%.2f ms), sortie %u images (%.2f ms) ; latences déclarées %.2f + %.2f ms\n",
                    cs.periodFrames, framesToMs(cs.periodFrames, sr), rs.periodFrames, framesToMs(rs.periodFrames, sr), cs.latencyMs, rs.latencyMs);
        std::printf("Verdict (cible < 10 ms, idéal < 6 ms) : %s\n", gradeLatency(mean) == Grade::Ok ? "bon" : gradeLatency(mean) == Grade::Warn ? "moyen" : "élevé");
    }
    closeStream(cs); closeStream(rs);
    return 0;
}

static int realMain(int argc, char** argv) {
    if (argc < 2) {
        std::printf("Usage :\n  spike0 list\n  spike0 loop  --cap N --ren M [--sec 20] [--frames F]\n  spike0 click --cap N --ren M [--sec 20] [--frames F]\n  spike0 excl  --cap NOM --ren NOM [--sec 20] [--ms 3] [--target F]   (mode exclusif)\n");
        return 1;
    }
    HR(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
    IMMDeviceEnumerator* en = nullptr;
    HR(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(&en)));
    const std::string mode = argv[1];
    int rc = 1;
    if (mode == "list") rc = cmdList(en);
    else if (mode == "loop") rc = cmdLoop(en, parseArgs(argc, argv));
    else if (mode == "click") rc = cmdClick(en, parseArgs(argc, argv));
    else if (mode == "excl") rc = cmdExcl(en, parseArgs(argc, argv));
    else std::printf("Mode inconnu : %s\n", mode.c_str());
    safeRelease(en);
    CoUninitialize();
    return rc;
}

// Double-clic dans l'Explorateur : la fenêtre se fermerait aussitôt. On lance « list »
// par défaut et on attend une touche avant de fermer.
int main(int argc, char** argv) {
    SetConsoleOutputCP(CP_UTF8);
    DWORD pids[2];
    const bool ownConsole = GetConsoleProcessList(pids, 2) <= 1;
    std::vector<char*> args(argv, argv + argc);
    static char listArg[] = "list";
    if (ownConsole && argc < 2) {
        std::printf("Spike 0 : liste de tes périphériques audio.\n"
                    "Pour mesurer la latence, ouvre un terminal (voir LISEZ-MOI.md).\n\n");
        args.push_back(listArg);
        argc = 2;
    }
    args.push_back(nullptr);
    const int rc = realMain(argc, args.data());
    if (ownConsole) {
        std::printf("\nAppuie sur Entrée pour fermer.\n");
        std::fflush(stdout);
        std::getchar();
    }
    return rc;
}
