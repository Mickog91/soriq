#include <cassert>
#include <cmath>
#include <cstdio>
#include <deque>
#include <memory>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <tuple>
#include <vector>
#include "../core/latency_math.hpp"
#include "../core/monitor_marker.hpp"
#include "../core/drift_ring.hpp"
#include "../core/mixer.hpp"
#include "../core/api.hpp"
#include "../core/autoadd.hpp"
#include "../core/apptree.hpp"
#include "../core/audio_health.hpp"
#include "../core/audio_gate.hpp"
#include "../core/ini.hpp"
#include <thread>
#include "../core/rt_thread.hpp"
#include "../core/feedback_guard.hpp"
#include "../core/png.hpp"
#include "../core/settings.hpp"
#include "../core/trackeq.hpp"
#include "../core/head_boost.hpp"
#include "../core/ui_page.hpp"
#include "../core/obs_feed.hpp"
#include "../core/device_link.hpp"
#include "../core/popup_model.hpp"
#include "../core/hotkey_actions.hpp"
#include "../core/ducker.hpp"
#include "../core/profiles.hpp"
#include "../core/update.hpp"
using namespace soriq;

static int failures = 0;
#define CHECK(c) do{ if(!(c)){ std::printf("ÉCHEC ligne %d : %s\n",__LINE__,#c); ++failures; } }while(0)

static void testLatencyMath() {
    CHECK(std::fabs(framesToMs(128, 48000) - 2.6667) < 1e-3);
    CHECK(std::fabs(framesToMs(64, 48000) - 1.3333) < 1e-3);
    CHECK(std::fabs(framesToMs(256, 48000) - 5.3333) < 1e-3);
    CHECK(gradeLatency(5.9) == Grade::Ok);
    CHECK(gradeLatency(6.0) == Grade::Ok);
    CHECK(gradeLatency(6.01) == Grade::Warn);
    CHECK(gradeLatency(10.0) == Grade::Warn);
    CHECK(gradeLatency(10.01) == Grade::Bad);
    PathBudget b; b.captureMs = 2.67; b.renderMs = 2.67; b.deviceMs = 1.0;
    CHECK(std::fabs(b.totalMs() - 6.34) < 1e-9);
}

static void testMarker() {
    const int period = 128;                               // seuil lent = 64 échantillons
    std::vector<FxSlot> chain = {
        {0, false, false},      // gate
        {0, false, false},      // EQ
        {0, false, false},      // compresseur
        {528, false, false},    // autotune (≈ 11 ms à 48 kHz)
        {0, false, false},      // un effet rapide placé après
    };
    MarkerResult m = autoMarker(chain, period);
    CHECK(m.index == 3);
    CHECK(m.heardLatencySamples == 0);
    CHECK(m.notHeard.size() == 2 && m.notHeard[0] == 3 && m.notHeard[1] == 4);
    CHECK(!m.overBudget);

    // effet lent en bypass : ignoré
    chain[3].bypass = true;
    m = autoMarker(chain, period);
    CHECK(m.index == chain.size());
    CHECK(m.notHeard.empty());

    // « tout écouter » à la main : le retard est compté et dépasse une période
    chain[3].bypass = false;
    m = computeHeard(chain, chain.size(), period);
    CHECK(m.heardLatencySamples == 528);
    CHECK(m.overBudget);

    // effet de confort (monitorOnly) après le repère : pas de faux avertissement
    chain[4].monitorOnly = true;
    m = autoMarker(chain, period);
    CHECK(m.notHeard.size() == 1 && m.notHeard[0] == 3);

    // seuil exact : 64 échantillons n'est pas « lent », 65 l'est
    std::vector<FxSlot> edge = {{64, false, false}};
    CHECK(autoMarker(edge, period).index == 1);
    edge[0].latencySamples = 65;
    CHECK(autoMarker(edge, period).index == 0);

    // chaîne vide
    CHECK(autoMarker({}, period).index == 0);
}

// Deux horloges : le producteur (capture) tourne à (1+ppm) fois la vitesse du consommateur (sortie).
// Gigue : chaque heure d'événement est décalée au hasard de +/- jitterMs (Windows n'est pas parfait).
struct DriftResult { double avgRatio; unsigned long under, over; double minLeft, maxLeft, meanLeft; };
static DriftResult runDrift(double ppm, int seconds, double jitterMs, unsigned seed, double target) {
    const double sr = 48000.0;
    const int P = 128;
    RingBuffer rb(4096);
    ProducerClock clk(sr, P);
    DriftReader rd(rb, clk, target, sr);
    const double dtProd = P / (sr * (1.0 + ppm * 1e-6));
    const double dtCons = P / sr;
    std::srand(seed);
    auto jit = [&]() { return ((std::rand() / double(RAND_MAX)) * 2.0 - 1.0) * jitterMs * 1e-3; };
    double nextP = 0, nextC = dtCons * 0.5;
    double evP = nextP + jit(), evC = nextC + jit();
    std::vector<float> in(P), out(P);
    float phase = 0.f;
    DriftResult r{1.0, 0, 0, 1e9, -1e9, 0};
    // préremplissage : une file qui démarre vide ferait un « underrun » artificiel
    { std::vector<float> z(static_cast<std::size_t>(target) + P, 0.f); rb.write(z.data(), z.size());
      clk.onBlock(-dtProd, static_cast<double>(z.size())); }
    unsigned long underAtWarm = 0;
    bool warmed = false;
    double minLeft = 1e9, maxLeft = -1e9, sumLeft = 0, sumRatio = 0; long cnt = 0;
    while (nextP < seconds && nextC < seconds) {
        if (evP <= evC) {
            for (int i = 0; i < P; ++i) { in[i] = std::sin(phase); phase += 0.05f; }
            if (rb.write(in.data(), P) < static_cast<std::size_t>(P)) ++r.over;
            clk.onBlock(evP, P);
            nextP += dtProd; evP = nextP + jit();
        } else {
            rd.read(out.data(), P, evC);
            if (nextC > 20.0) {                       // on ignore la mise en régime
                if (!warmed) { underAtWarm = rd.stats().underruns; warmed = true; }
                const double left = static_cast<double>(rb.available());
                minLeft = std::min(minLeft, left); maxLeft = std::max(maxLeft, left);
                sumLeft += left; sumRatio += rd.stats().lastRatio; ++cnt;
            }
            nextC += dtCons; evC = nextC + jit();
        }
    }
    r.under = rd.stats().underruns - underAtWarm;
    r.avgRatio = cnt ? sumRatio / cnt : 1.0;
    r.minLeft = minLeft; r.maxLeft = maxLeft; r.meanLeft = cnt ? sumLeft / cnt : 0;
    return r;
}

static void testDrift() {
    const double cases[] = {0.0, 50.0, -50.0, 100.0, -100.0, 300.0, -300.0};
    const double target = 40.0;           // remplissage visé après lecture (≈ 0,8 ms) ; la marge couvre la gigue
    for (double jitterMs : {0.0, 0.3}) {
        for (double ppm : cases) {
            DriftResult r = runDrift(ppm, 600, jitterMs, 12345, target);
            std::printf("gigue %.1f ms, dérive %+5.0f ppm : file %5.1f à %5.1f images (moyenne %5.1f = %.2f ms), underruns=%lu, overruns=%lu, rapport moyen=%.6f\n",
                        jitterMs, ppm, r.minLeft, r.maxLeft, r.meanLeft, r.meanLeft * 1000.0 / 48000.0, r.under, r.over, r.avgRatio);
            CHECK(r.under == 0);
            CHECK(r.over == 0);
            CHECK(r.minLeft >= 1.0);                                // jamais vide
            CHECK(r.meanLeft * 1000.0 / 48000.0 < 3.0);              // surcoût moyen entre deux horloges sous 3 ms
            CHECK(std::fabs(r.avgRatio - (1.0 + ppm * 1e-6)) < 20e-6);
        }
    }
}


// Un à-coup : le fil de sortie ne lit plus pendant stallMs (un effet qui calcule trop longtemps, un autre programme qui prend le processeur) alors que la capture continue.
// Sans rattrapage, la file reste pleine après l'à-coup : retard de plusieurs centaines de ms et craquements (la capture jette ce qui ne rentre plus) jusqu'au redémarrage.
struct StallResult { double leftAfter; unsigned long overAfter, catchups; double maxLeftAfter; };
static StallResult runStall(double catchupSeconds, double stallMs, double target, double blockFrames, bool burstOnReturn) {
    const double sr = 48000.0; const int P = (int)blockFrames;
    RingBuffer rb(1 << 14);                                        // comme le moteur : 16384 images (≈ 340 ms)
    ProducerClock clk(sr, P);
    DriftReader rd(rb, clk, target, sr, 8.0, 1000.0, catchupSeconds);
    const double dt = P / sr; std::vector<float> in(P, 0.1f), out(P);
    { std::vector<float> z((std::size_t)target + P, 0.f); rb.write(z.data(), z.size()); clk.onBlock(-dt, (double)z.size()); }
    StallResult r{0, 0, 0, 0}; const double tStall = 10.0, tEnd = 40.0; bool back = false; double tBack = 0;
    for (double t = 0; t < tEnd; t += dt) {
        const std::size_t w = rb.write(in.data(), P); if (w < (std::size_t)P && back && t > tBack + dt) ++r.overAfter;   // les images perdues PENDANT l'à-coup ne comptent pas : seule compte la suite
        clk.onBlock(t, P);
        if (t >= tStall && t < tStall + stallMs * 1e-3) continue;      // le fil de sortie est bloqué
        if (!back && t >= tStall + stallMs * 1e-3) { back = true; tBack = t; }
        rd.read(out.data(), P, t + dt * 0.5);
        if (burstOnReturn && t < tBack + 3 * dt) rd.read(out.data(), P, t + dt * 0.5);   // Windows rend parfois plusieurs tampons d'un coup au retour
        if (t > tBack + 1.0) r.maxLeftAfter = std::max(r.maxLeftAfter, (double)rb.available());
    }
    r.leftAfter = (double)rb.available(); r.catchups = rd.stats().catchups;
    return r;
}

static void testDriftStall() {
    for (double target : {0.0, 480.0}) for (double P : {144.0, 480.0}) for (double stallMs : {60.0, 200.0, 330.0}) {
        const StallResult bad = runStall(0.0, stallMs, target, P, false);       // l'ancien comportement : aucun rattrapage
        const StallResult ok = runStall(0.030, stallMs, target, P, false);
        std::printf("à-coup %3.0f ms, bloc %3.0f, cible %3.0f : sans rattrapage file %6.0f images (%5.0f ms), craquements=%lu ; avec : file %5.0f max %5.0f (%4.1f ms), rattrapages=%lu, craquements=%lu\n",
                    stallMs, P, target, bad.leftAfter, bad.leftAfter * 1000 / 48000, bad.overAfter, ok.leftAfter, ok.maxLeftAfter, ok.maxLeftAfter * 1000 / 48000, ok.catchups, ok.overAfter);
        if (stallMs >= 200) CHECK(bad.leftAfter > 5000);   // la panne d'origine est bien reproduite par ce test : des centaines de ms de retard qui restent
        CHECK(ok.catchups >= 1 && ok.catchups <= 3);
        CHECK(ok.maxLeftAfter < target + 3 * P + 0.030 * 48000 + 200);            // une seconde après l'à-coup : retour au retard normal
        CHECK(ok.overAfter == 0);                                                  // plus aucun craquement dû à une file pleine
        CHECK(ok.leftAfter >= 1.0);
        const StallResult burst = runStall(0.030, stallMs, target, P, true);
        CHECK(burst.maxLeftAfter < target + 3 * P + 0.030 * 48000 + 200 && burst.overAfter == 0);
    }
    // sans à-coup, le rattrapage ne se déclenche jamais (aucune coupure inutile en fonctionnement normal)
    for (double P : {144.0, 480.0}) { const StallResult n = runStall(0.030, 0.0, P > 200 ? 480.0 : 0.0, P, false); CHECK(n.catchups == 0); }
}

static void testMixer() {
    using namespace soriq;
    CHECK(std::fabs(dbToLin(0.f) - 1.f) < 1e-6f);
    CHECK(std::fabs(dbToLin(-6.f) - 0.501187f) < 1e-4f);
    CHECK(dbToLin(-90.f) == 0.f);
    CHECK(dbToLin(-120.f) == 0.f);

    // lissage : après un saut de volume, aucune marche brutale entre deux échantillons voisins
    SmoothGain g(48000.f, 5.f);
    g.jumpTo(1.f);
    std::vector<float> in(4800, 1.f), out(4800);
    g.process(in.data(), out.data(), in.size(), 0.f);   // « muet » demandé
    float maxStep = 0.f;
    for (std::size_t i = 1; i < out.size(); ++i) maxStep = std::max(maxStep, std::fabs(out[i] - out[i - 1]));
    CHECK(maxStep < 0.01f);
    CHECK(out.back() < 0.001f);                          // 100 ms plus tard : bien à zéro

    // indépendance casque / stream
    StripSends s;
    s.headDb = -20.f;
    CHECK(std::fabs(s.streamTarget() - dbToLin(-6.f)) < 1e-6f);   // le stream n'a pas bougé
    s.headMute = true;
    CHECK(s.headTarget() == 0.f);
    {   // solo : une autre source solo coupe le casque de celle-ci ; le stream n'est jamais touché ; le muet reste prioritaire
        StripSends a, b; a.headDb = 0.f; b.headDb = 0.f; a.streamDb = -6.f;
        CHECK(a.headTargetSolo(false) == 1.f && b.headTargetSolo(false) == 1.f);                 // personne en solo : tout s'entend
        b.solo = true;
        CHECK(a.headTargetSolo(true) == 0.f && b.headTargetSolo(true) == 1.f);                   // b solo : seul b s'entend dans le casque
        CHECK(a.streamTarget() > 0.4f && b.streamTarget() > 0.f);                                // le stream continue d'entendre tout le monde
        b.headMute = true; CHECK(b.headTargetSolo(true) == 0.f);                                 // solo n'annule pas un muet
    }
    CHECK(s.streamTarget() > 0.4f);                               // couper le casque ne coupe pas le stream
    s.streamMute = true;
    CHECK(s.streamTarget() == 0.f);
    CHECK(StripSends::clampDb(100.f) == 60.f && StripSends::clampDb(40.f) == 40.f && StripSends::clampDb(-200.f) == -90.f);
    {   // routage vers les deux sorties stream : par défaut partout ; une route fermée est une rampe, pas un claquement
        StripSends r; CHECK(r.toStream.load() && r.toObs.load());
        std::vector<float> in(480, 1.f), o1(480, 0.f), o2(480, 0.f); float cur1 = 1.f, cur2 = 1.f;
        addRouted(o1.data(), in.data(), in.size(), cur1, true); addRouted(o2.data(), in.data(), in.size(), cur2, true);
        CHECK(o1[0] == 1.f && o2[479] == 1.f && cur1 == 1.f);                                   // route ouverte : signal inchangé
        std::fill(o1.begin(), o1.end(), 0.f); addRouted(o1.data(), in.data(), in.size(), cur1, false);
        float maxStep = 0.f; for (std::size_t i = 1; i < o1.size(); ++i) maxStep = std::max(maxStep, std::fabs(o1[i] - o1[i - 1]));
        CHECK(cur1 == 0.f && maxStep < 0.01f && o1[479] < 0.0001f && o1[0] > 0.9f);              // fermeture en rampe sur le bloc
        std::fill(o1.begin(), o1.end(), 0.f); addRouted(o1.data(), in.data(), in.size(), cur1, false);
        CHECK(o1[0] == 0.f && o1[479] == 0.f);                                                   // route fermée : rien n'est ajouté
        std::fill(o1.begin(), o1.end(), 0.f); addRouted(o1.data(), in.data(), in.size(), cur1, true);
        CHECK(o1[0] < 0.01f && o1[479] > 0.99f && cur1 == 1.f);                                  // réouverture en rampe
    }
    {   // file vers la 2e sortie : attend sa réserve, ne joue que du vrai son, silence en cas de panne, saute au plus récent en cas d'avance
        ObsFeed f(960, 9600); std::vector<float> in(480), out(480, 9.f);
        for (std::size_t i = 0; i < in.size(); ++i) in[i] = 0.5f;
        f.push(in.data(), 480); f.pull(out.data(), 480);
        CHECK(!f.playing() && out[0] == 0.f && out[479] == 0.f);                                 // pas assez de réserve : silence
        f.push(in.data(), 480); f.push(in.data(), 480); f.pull(out.data(), 480);
        CHECK(f.playing() && out[0] == 0.5f && out[479] == 0.5f);                                // réserve prête : on joue
        for (int k = 0; k < 20; ++k) f.pull(out.data(), 480);
        CHECK(!f.playing() && f.underruns() >= 1 && out[0] == 0.f);                              // épuisée : silence, on rattend la réserve
        for (int k = 0; k < 30; ++k) f.push(in.data(), 480);                                     // 14 400 images d'avance > 9 600
        f.pull(out.data(), 480);
        CHECK(f.drops() == 1 && out[0] == 0.5f);                                                 // saut au plus récent, sans exploser
        f.reset(); f.pull(out.data(), 480); CHECK(!f.playing() && out[0] == 0.f);
    }
}

static soriq::http::Request req(const std::string& line, const std::string& extraHeaders = "") {
    return soriq::http::parse(line + "\r\nHost: 127.0.0.1\r\n" + extraHeaders + "\r\n");
}

static void testApi() {
    using namespace soriq;
    StripSends mic, music;
    std::vector<api::Source> srcs = {{"Micro (fifine \"SC3\")", &mic, [] { return 0.25; }}, {"Musique", &music, nullptr}};
    const std::string tok = "abc123";

    CHECK(api::handle(req("GET /v1/health HTTP/1.1"), srcs, tok, 0, 0).status == 200);           // santé sans jeton
    CHECK(api::handle(req("GET /v1/state HTTP/1.1"), srcs, tok, 0, 0).status == 401);            // pas de jeton
    CHECK(api::handle(req("GET /v1/state HTTP/1.1", "X-Soriq-Token: faux\r\n"), srcs, tok, 0, 0).status == 401);
    CHECK(api::handle(req("GET /v1/state?token=abc123 HTTP/1.1"), srcs, tok, 0, 0).status == 200);
    CHECK(api::handle(req("GET /v1/state HTTP/1.1", "x-soriq-token: abc123\r\n"), srcs, "", 0, 0).status == 401);   // jeton serveur vide : tout refusé
    // une page web (en-tête Origin) ne pilote jamais le mélangeur, même avec le bon jeton
    CHECK(api::handle(req("GET /v1/state HTTP/1.1", "X-Soriq-Token: abc123\r\nOrigin: https://evil.example\r\n"), srcs, tok, 0, 0).status == 403);
    CHECK(api::handle(req("POST /v1/sources/0/sends?head_db=-3&token=abc123 HTTP/1.1", "Origin: http://localhost:3000\r\n"), srcs, tok, 0, 0).status == 403);
    CHECK(mic.headDb.load() == 0.f);

    api::Response st = api::handle(req("GET /v1/state?token=abc123 HTTP/1.1"), srcs, tok, 0.1, 0.2);
    CHECK(st.body.find("\"name\":\"Micro (fifine \\\"SC3\\\")\"") != std::string::npos);   // guillemets échappés
    CHECK(st.body.find("\"peak\":0.250") != std::string::npos);

    // volume casque seul : le stream ne bouge pas
    const float streamBefore = mic.streamDb.load();
    api::Response r1 = api::handle(req("POST /v1/sources/0/sends?token=abc123&head_db=-10 HTTP/1.1"), srcs, tok, 0, 0);
    CHECK(r1.status == 200 && mic.headDb.load() == -10.f && mic.streamDb.load() == streamBefore);
    CHECK(music.headDb.load() == 0.f);                                                          // l'autre source non plus
    api::handle(req("POST /v1/sources/0/sends?token=abc123&stream_db=-2.5 HTTP/1.1"), srcs, tok, 0, 0);
    CHECK(mic.streamDb.load() == -2.5f && mic.headDb.load() == -10.f);
    api::handle(req("POST /v1/sources/1/sends?token=abc123&head_db=99 HTTP/1.1"), srcs, tok, 0, 0);
    CHECK(music.headDb.load() == 60.f);                                                         // bornes
    api::handle(req("POST /v1/sources/1/sends?token=abc123&head_mute=toggle HTTP/1.1"), srcs, tok, 0, 0);
    CHECK(music.headMute.load() && !music.streamMute.load());                                   // couper le casque ne coupe pas le stream
    api::handle(req("POST /v1/sources/1/sends?token=abc123&head_mute=toggle HTTP/1.1"), srcs, tok, 0, 0);
    CHECK(!music.headMute.load());
    // solo : n'agit que sur le casque (voir mixer.hpp), s'allume / s'éteint par l'API, apparaît dans l'état
    CHECK(!music.solo.load() && api::handle(req("GET /v1/state?token=abc123 HTTP/1.1"), srcs, tok, 0, 0).body.find("\"solo\":false") != std::string::npos);
    api::handle(req("POST /v1/sources/1/sends?token=abc123&solo=1 HTTP/1.1"), srcs, tok, 0, 0);
    CHECK(music.solo.load() && !mic.solo.load() && api::handle(req("GET /v1/state?token=abc123 HTTP/1.1"), srcs, tok, 0, 0).body.find("\"solo\":true") != std::string::npos);
    api::handle(req("POST /v1/sources/1/sends?token=abc123&solo=toggle HTTP/1.1"), srcs, tok, 0, 0);
    CHECK(!music.solo.load());
    CHECK(api::handle(req("POST /v1/sources/1/sends?token=abc123&solo=peut-etre&head_db=-3 HTTP/1.1"), srcs, tok, 0, 0).status == 400 && music.headDb.load() != -3.f);   // invalide : rien ne change

    // requêtes invalides : rien ne change du tout (même les champs valides de la même requête)
    const float h = mic.headDb.load();
    CHECK(api::handle(req("POST /v1/sources/0/sends?token=abc123&head_db=-30&stream_db=abc HTTP/1.1"), srcs, tok, 0, 0).status == 400);
    CHECK(mic.headDb.load() == h);
    CHECK(api::handle(req("POST /v1/sources/0/sends?token=abc123&head_db=nan HTTP/1.1"), srcs, tok, 0, 0).status == 400);
    CHECK(api::handle(req("POST /v1/sources/0/sends?token=abc123&head_mute=peut-etre HTTP/1.1"), srcs, tok, 0, 0).status == 400);
    CHECK(api::handle(req("POST /v1/sources/7/sends?token=abc123 HTTP/1.1"), srcs, tok, 0, 0).status == 404);
    CHECK(api::handle(req("POST /v1/sources/-1/sends?token=abc123 HTTP/1.1"), srcs, tok, 0, 0).status == 404);
    CHECK(api::handle(req("POST /v1/sources/1.5/sends?token=abc123 HTTP/1.1"), srcs, tok, 0, 0).status == 404);
    CHECK(api::handle(req("GET /v1/sources/0/sends?token=abc123 HTTP/1.1"), srcs, tok, 0, 0).status == 405);
    CHECK(api::handle(req("GET /v1/nimporte?token=abc123 HTTP/1.1"), srcs, tok, 0, 0).status == 404);
    CHECK(!http::parse("n'importe quoi").ok);
    CHECK(http::urlDecode("a%20b+c%2") == "a b c%2");
}


static void testApiFx() {
    using namespace soriq;
    StripSends mic, music; FxParams micFx; MasterParams master;
    std::vector<api::Source> srcs = {{"Micro", &mic, nullptr, &micFx}, {"Musique", &music, nullptr}};      // la musique n'a pas d'effets
    const std::string tok = "abc123";
    auto post = [&](const std::string& path, const std::string& extra = "") { return api::handle(req("POST " + path + (path.find('?') == std::string::npos ? "?" : "&") + "token=abc123 HTTP/1.1", extra), srcs, tok, 0, 0, &master); };

    api::Response st = api::handle(req("GET /v1/state?token=abc123 HTTP/1.1"), srcs, tok, 0, 0, &master);
    CHECK(st.body.find("\"fx\":{\"gate_on\":false") != std::string::npos);
    CHECK(st.body.find("\"master\":{\"limiter_on\":true,\"limiter_ceiling_db\":-1.000,\"out_head_db\":0.000,\"out_stream_db\":0.000,\"out_obs_db\":0.000,\"obs_on\":false,\"vod_on\":false,\"duck_on\":false,\"duck_head\":false,\"duck_db\":12.000,\"duck_threshold_db\":-35.000,\"duck_release_ms\":600.000,\"duck_gain\":1.000,\"mic_out\":0.000,\"head_bass_on\":true,\"head_bass_db\":6.000,\"head_bass_hz\":80.000,\"head_level_on\":true,\"head_level_pct\":60.000}") != std::string::npos);
    CHECK(st.body.find("\"load\":{\"head_pct\":0.000,\"stream_pct\":0.000,\"process_pct\":0.000,\"catchups\":0}") != std::string::npos);        // charge mesurée par le moteur (0 tant qu'il ne l'a pas écrite)
    master.loadHeadPct = 2.5f; master.loadStreamPct = 7.f; master.loadProcessPct = 11.25f;
    CHECK(api::handle(req("GET /v1/state?token=abc123 HTTP/1.1"), srcs, tok, 0, 0, &master).body.find("\"load\":{\"head_pct\":2.500,\"stream_pct\":7.000,\"process_pct\":11.250,\"catchups\":0}") != std::string::npos);
    master.loadHeadPct = 0.f; master.loadStreamPct = 0.f; master.loadProcessPct = 0.f;
    // diagnostic des lecteurs : seulement les sources qui le fournissent, jamais celles qui ont été retirées
    CHECK(st.body.find("\"drift\":[]") != std::string::npos);
    srcs[1].drift = [] { return std::string("{\"head\":{\"catchups\":3}}"); };
    CHECK(api::handle(req("GET /v1/state?token=abc123 HTTP/1.1"), srcs, tok, 0, 0, &master).body.find("\"drift\":[{\"id\":1,\"name\":\"Musique\",\"readers\":{\"head\":{\"catchups\":3}}}]") != std::string::npos);
    srcs[1].removed = [] { return true; };
    CHECK(api::handle(req("GET /v1/state?token=abc123 HTTP/1.1"), srcs, tok, 0, 0, &master).body.find("\"drift\":[]") != std::string::npos);
    srcs[1].removed = nullptr; srcs[1].drift = nullptr;
    master.healthHead.noteLead(1.25); master.healthHead.noteLead(-3.0);
    { const std::string b = api::handle(req("GET /v1/state?token=abc123 HTTP/1.1"), srcs, tok, 0, 0, &master).body;
      CHECK(b.find("\"underruns\":1,\"lead_recent_ms\":0.000,\"lead_min_ms\":-3.000,\"worst_deficit_ms\":3.000,\"late_hist\":[0,0,0,0]") != std::string::npos);
      CHECK(b.find("\"stream\":{\"period_ms\":0.000,\"cycles\":0,\"slow\":0,\"over\":0,\"late\":0,\"compute_max_ms\":0.000,\"compute_recent_ms\":0.000,\"gap_max_ms\":0.000,\"gap_recent_ms\":0.000,\"underruns\":0,\"lead_recent_ms\":null,\"lead_min_ms\":null") != std::string::npos); }   // pas de marge mesurée = null, pas un faux zéro
    master.healthHead.resetCounters();
    CHECK(st.body.find("\"fx_marker\":\"auto\",\"heard_count\":3,\"heard_latency_samples\":0,\"not_heard\":[]") != std::string::npos);
    // sans réglages généraux (anciens appelants) l'état reste valide
    CHECK(api::handle(req("GET /v1/state?token=abc123 HTTP/1.1"), srcs, tok, 0, 0).body.find("\"master\"") == std::string::npos);

    // anti-bruit de voix (stream) : arrêté par défaut, force 100 %, borné, rien n'est changé si une valeur est invalide
    CHECK(!micFx.nr.on.load() && micFx.nr.amountPct.load() == 100.f && st.body.find("\"nr_on\":false") != std::string::npos && st.body.find("\"nr_amount_pct\":100.000") != std::string::npos);
    CHECK(post("/v1/sources/0/fx?nr_on=1&nr_amount_pct=60").status == 200 && micFx.nr.on.load() && micFx.nr.amountPct.load() == 60.f);
    CHECK(post("/v1/sources/0/fx?nr_on=toggle").status == 200 && !micFx.nr.on.load());
    CHECK(post("/v1/sources/0/fx?nr_on=1&nr_amount_pct=150").status == 200 && micFx.nr.on.load() && micFx.nr.amountPct.load() == 100.f);   // hors bornes : ramené à 100
    CHECK(post("/v1/sources/0/fx?nr_on=0&nr_amount_pct=60").status == 200 && micFx.nr.amountPct.load() == 60.f);
    CHECK(post("/v1/sources/0/fx?nr_on=1&nr_amount_pct=abc").status == 400 && !micFx.nr.on.load() && micFx.nr.amountPct.load() == 60.f);   // invalide : rien ne change
    // réverb + écho + voix + écoute des effets : un interrupteur par effet (il agit dans le stream), un seul interrupteur optionnel « m'entendre » ; une demande invalide ne change rien
    CHECK(!micFx.rev.on.load() && !micFx.echo.on.load() && !micFx.voice.on.load() && !micFx.monitorFx.load() && micFx.rev.mixPct.load() == 25.f && micFx.rev.sizePct.load() == 50.f && micFx.rev.dampPct.load() == 50.f && micFx.rev.predelayMs.load() == 0.f);
    CHECK(st.body.find("\"reverb_on\":false") != std::string::npos && st.body.find("\"echo_on\":false") != std::string::npos && st.body.find("\"voice_on\":false") != std::string::npos && st.body.find("\"fx_monitor_on\":false") != std::string::npos
          && st.body.find("\"reverb_mix_pct\":25.000") != std::string::npos && st.body.find("reverb_head_on") == std::string::npos);                       // l'ancien interrupteur « réverb casque » n'existe plus
    CHECK(post("/v1/sources/0/fx?reverb_on=1&reverb_mix_pct=40&reverb_size_pct=70&reverb_damp_pct=20&reverb_predelay_ms=35").status == 200 && micFx.rev.on.load() && micFx.rev.mixPct.load() == 40.f && micFx.rev.sizePct.load() == 70.f && micFx.rev.dampPct.load() == 20.f && micFx.rev.predelayMs.load() == 35.f);
    CHECK(post("/v1/sources/0/fx?fx_monitor_on=toggle").status == 200 && micFx.monitorFx.load() && micFx.rev.on.load());
    CHECK(post("/v1/sources/0/fx?reverb_mix_pct=900&reverb_size_pct=-5&reverb_predelay_ms=9999").status == 200 && micFx.rev.mixPct.load() == 100.f && micFx.rev.sizePct.load() == 0.f && micFx.rev.predelayMs.load() == 200.f);     // hors bornes : ramené dans les bornes
    CHECK(post("/v1/sources/0/fx?reverb_on=0&reverb_mix_pct=abc").status == 400 && micFx.rev.on.load() && micFx.rev.mixPct.load() == 100.f);                   // invalide : rien ne change
    CHECK(post("/v1/sources/0/fx?fx_monitor_on=peut-etre").status == 400 && micFx.monitorFx.load());
    CHECK(post("/v1/sources/0/fx?reverb_on=0&fx_monitor_on=0&reverb_mix_pct=25&reverb_size_pct=50&reverb_predelay_ms=0").status == 200 && !micFx.rev.on.load() && !micFx.monitorFx.load());
    // écho
    CHECK(post("/v1/sources/0/fx?echo_on=1&echo_time_ms=420&echo_feedback_pct=55&echo_mix_pct=35&echo_damp_pct=60").status == 200 && micFx.echo.on.load() && micFx.echo.timeMs.load() == 420.f && micFx.echo.feedbackPct.load() == 55.f && micFx.echo.mixPct.load() == 35.f && micFx.echo.dampPct.load() == 60.f);
    CHECK(post("/v1/sources/0/fx?echo_time_ms=5&echo_feedback_pct=500").status == 200 && micFx.echo.timeMs.load() == 20.f && micFx.echo.feedbackPct.load() == 90.f);     // 20 ms mini, 90 % maxi (au-delà l'écho ne s'éteindrait plus)
    CHECK(post("/v1/sources/0/fx?echo_time_ms=99999").status == 200 && micFx.echo.timeMs.load() == 1000.f);
    CHECK(post("/v1/sources/0/fx?echo_on=0&echo_mix_pct=xyz").status == 400 && micFx.echo.on.load() && micFx.echo.timeMs.load() == 1000.f);
    CHECK(post("/v1/sources/0/fx?echo_on=toggle").status == 200 && !micFx.echo.on.load());
    CHECK(post("/v1/sources/0/fx?echo_time_ms=350&echo_feedback_pct=35&echo_mix_pct=30&echo_damp_pct=40").status == 200);
    // changeur de voix
    CHECK(post("/v1/sources/0/fx?voice_on=1&voice_pitch_st=6&voice_formant_st=3").status == 200 && micFx.voice.on.load() && micFx.voice.pitchSt.load() == 6.f && micFx.voice.formantSt.load() == 3.f);
    CHECK(post("/v1/sources/0/fx?voice_pitch_st=-40&voice_formant_st=40").status == 200 && micFx.voice.pitchSt.load() == -12.f && micFx.voice.formantSt.load() == 6.f);     // hors bornes : ±12 et ±6 demi-tons
    CHECK(post("/v1/sources/0/fx?voice_on=0&voice_pitch_st=nan").status == 400 && micFx.voice.on.load() && micFx.voice.pitchSt.load() == -12.f);
    CHECK(post("/v1/sources/0/fx?voice_on=0&voice_pitch_st=0&voice_formant_st=0").status == 200 && !micFx.voice.on.load());
    // écoute de la voix changée au casque : un interrupteur à part, éteint par défaut ; la page voit aussi la charge mesurée
    CHECK(!micFx.monitorVoice.load() && st.body.find("\"fx_voice_monitor_on\":false") != std::string::npos);
    CHECK(post("/v1/sources/0/fx?fx_voice_monitor_on=1").status == 200 && micFx.monitorVoice.load() && !micFx.monitorFx.load() && !micFx.voice.on.load());   // n'allume ni le changeur ni l'écoute des effets
    CHECK(post("/v1/sources/0/fx?fx_voice_monitor_on=bof").status == 400 && micFx.monitorVoice.load());
    CHECK(post("/v1/sources/0/fx?fx_voice_monitor_on=toggle").status == 200 && !micFx.monitorVoice.load());
    CHECK(post("/v1/sources/0/fx?reverb_head_on=1").status == 200 && !micFx.monitorFx.load() && !micFx.rev.on.load());   // l'ancien nom (v0.9) est simplement ignoré : il ne change rien, sans planter
    CHECK(micFx.nr.on.load() == false);                                                                              // la réverb ne touche pas aux autres effets
    micFx.nr.amountPct = 100.f;
    api::Response r = post("/v1/sources/0/fx?gate_on=1&gate_threshold_db=-45&eq_high_db=4.5&comp_ratio=2.5&comp_on=true");
    CHECK(r.status == 200 && micFx.gate.on && micFx.gate.thresholdDb == -45.f && micFx.eq.highDb == 4.5f && micFx.comp.ratio == 2.5f && micFx.comp.on && !micFx.eq.on);
    CHECK(r.body.find("\"gate_threshold_db\":-45.000") != std::string::npos);
    post("/v1/sources/0/fx?gate_on=toggle"); CHECK(!micFx.gate.on);
    // bornes
    post("/v1/sources/0/fx?gate_threshold_db=-200&comp_ratio=99&eq_mid_hz=1&comp_attack_ms=0");
    CHECK(micFx.gate.thresholdDb == -90.f && micFx.comp.ratio == 20.f && micFx.eq.midHz == 200.f && micFx.comp.attackMs == 0.1f);
    // repère « Écoute »
    micFx.gate.on = true; micFx.eq.on = true; micFx.comp.on = true;
    r = post("/v1/sources/0/fx?fx_marker=1");
    CHECK(r.status == 200 && micFx.marker == 1 && r.body.find("\"fx_marker\":1,\"heard_count\":1") != std::string::npos && r.body.find("\"not_heard\":[1,2]") != std::string::npos);
    post("/v1/sources/0/fx?fx_marker=auto"); CHECK(micFx.marker == -1);

    // requêtes invalides : rien ne change, même les champs valides de la même requête
    const float thr = micFx.gate.thresholdDb.load(); const bool eqOn = micFx.eq.on.load(); const int mk = micFx.marker.load();
    CHECK(post("/v1/sources/0/fx?gate_threshold_db=-30&eq_on=peut-etre").status == 400);
    CHECK(post("/v1/sources/0/fx?gate_threshold_db=-30&comp_ratio=abc").status == 400);
    CHECK(post("/v1/sources/0/fx?gate_threshold_db=-30&comp_ratio=nan").status == 400);
    CHECK(post("/v1/sources/0/fx?gate_threshold_db=-30&fx_marker=7").status == 400);
    CHECK(post("/v1/sources/0/fx?gate_threshold_db=-30&fx_marker=1.5").status == 400);
    CHECK(post("/v1/sources/0/fx?gate_threshold_db=-30&fx_marker=-1").status == 400);
    CHECK(micFx.gate.thresholdDb == thr && micFx.eq.on == eqOn && micFx.marker == mk);
    CHECK(post("/v1/sources/1/fx?gate_on=1").status == 404);        // source sans effets
    CHECK(post("/v1/sources/9/fx?gate_on=1").status == 404);        // source inconnue
    CHECK(api::handle(req("GET /v1/sources/0/fx?token=abc123 HTTP/1.1"), srcs, tok, 0, 0, &master).status == 405);
    CHECK(api::handle(req("POST /v1/sources/0/fx?gate_on=0 HTTP/1.1"), srcs, tok, 0, 0, &master).status == 401);     // pas de jeton
    CHECK(post("/v1/sources/0/fx?gate_on=0", "Origin: http://localhost:3000\r\n").status == 403);                    // une page web ne pilote pas
    CHECK(micFx.gate.on);

    // limiteur de sortie
    r = post("/v1/master?limiter_on=0&limiter_ceiling_db=-3");
    CHECK(r.status == 200 && !master.limiterOn && master.ceilingDb == -3.f);
    post("/v1/master?limiter_ceiling_db=-50"); CHECK(master.ceilingDb == -12.f);
    // volume général des sorties : bornes -60 à +12, chaque sortie à part, requête invalide = rien ne change
    r = post("/v1/master?out_head_db=-8&out_stream_db=3.5");
    CHECK(r.status == 200 && master.outHeadDb == -8.f && master.outStreamDb == 3.5f && r.body.find("\"out_head_db\":-8.000") != std::string::npos);
    post("/v1/master?out_head_db=-99"); CHECK(master.outHeadDb == -60.f);
    post("/v1/master?out_stream_db=40"); CHECK(master.outStreamDb == 12.f && master.outHeadDb == -60.f);
    CHECK(post("/v1/master?out_head_db=0&out_stream_db=abc").status == 400 && master.outHeadDb == -60.f);
    post("/v1/master?out_head_db=0&out_stream_db=0"); CHECK(master.outHeadDb == 0.f && master.outStreamDb == 0.f);
    r = post("/v1/master?out_obs_db=-7.5"); CHECK(r.status == 200 && master.outObsDb == -7.5f && r.body.find("\"out_obs_db\":-7.500") != std::string::npos && master.outHeadDb == 0.f && master.outStreamDb == 0.f);
    post("/v1/master?out_obs_db=-99"); CHECK(master.outObsDb == -60.f);
    CHECK(post("/v1/master?out_obs_db=zz&out_head_db=5").status == 400 && master.outObsDb == -60.f && master.outHeadDb == 0.f);   // invalide : rien ne change
    post("/v1/master?out_obs_db=0"); CHECK(master.outObsDb == 0.f);
    // routage d'une source vers les sorties stream : to_stream / to_obs
    r = post("/v1/sources/0/sends?to_obs=0"); CHECK(r.status == 200 && !mic.toObs.load() && mic.toStream.load() && r.body.find("\"to_obs\":false") != std::string::npos && r.body.find("\"to_stream\":true") != std::string::npos);
    post("/v1/sources/0/sends?to_stream=toggle"); CHECK(!mic.toStream.load() && !mic.toObs.load() && music.toStream.load() && music.toObs.load());   // une source ne touche pas l'autre
    CHECK(post("/v1/sources/0/sends?to_obs=peut-etre&head_db=-20").status == 400 && !mic.toObs.load() && mic.headDb.load() != -20.f);                // invalide : rien ne change
    post("/v1/sources/0/sends?to_stream=1&to_obs=1"); CHECK(mic.toStream.load() && mic.toObs.load());
    post("/v1/master?limiter_ceiling_db=5"); CHECK(master.ceilingDb == 0.f);
    post("/v1/master?limiter_on=toggle"); CHECK(master.limiterOn);
    CHECK(post("/v1/master?limiter_on=1&limiter_ceiling_db=abc").status == 400 && master.ceilingDb == 0.f);
    CHECK(post("/v1/master?limiter_on=bof&limiter_ceiling_db=-2").status == 400 && master.ceilingDb == 0.f);
    CHECK(api::handle(req("GET /v1/master?token=abc123 HTTP/1.1"), srcs, tok, 0, 0, &master).status == 405);
    CHECK(api::handle(req("POST /v1/master?limiter_on=0&token=abc123 HTTP/1.1"), srcs, tok, 0, 0).status == 404);    // pas de réglages généraux
}

static void testApiPads() {
    using namespace soriq;
    StripSends mic; Soundboard sb;
    sb.add("Applaudissements \"fort\"", std::vector<float>(48000, 0.5f)); sb.add("Bip", std::vector<float>(2400, 0.25f));
    std::vector<api::Source> srcs = {{"Micro", &mic, nullptr}, {"Soundboard", &sb.sends, [&] { return sb.peak(); }}};
    SoundboardPath head = sb.makePath();
    const std::string tok = "abc123";
    auto get = [&](const std::string& path) { return api::handle(req("GET " + path + (path.find('?') == std::string::npos ? "?" : "&") + "token=abc123 HTTP/1.1"), srcs, tok, 0, 0, nullptr, &sb); };
    auto post = [&](const std::string& path, const std::string& extra = "") { return api::handle(req("POST " + path + (path.find('?') == std::string::npos ? "?" : "&") + "token=abc123 HTTP/1.1", extra), srcs, tok, 0, 0, nullptr, &sb); };
    auto render = [&](size_t n) { std::vector<float> o(n, 0.f); sb.renderStrip(head, true, o.data(), n); return o; };
    sb.sends.headDb = 0.f; render(4800);

    api::Response l = get("/v1/pads");
    CHECK(l.status == 200 && l.body.find("\"name\":\"Applaudissements \\\"fort\\\"\"") != std::string::npos && l.body.find("\"seconds\":1.000") != std::string::npos && l.body.find("\"playing\":false") != std::string::npos);
    CHECK(l.body.find("\"id\":1,\"name\":\"Bip\"") != std::string::npos);
    CHECK(api::handle(req("GET /v1/pads?token=abc123 HTTP/1.1"), srcs, tok, 0, 0).body == "{\"pads\":[],\"obs_on\":false}");          // sans soundboard : liste vide, pas d'erreur

    // lancer : le son sort au bloc suivant ; la liste dit « en lecture »
    api::Response p = post("/v1/pads/0/play");
    CHECK(p.status == 200 && p.body.find("\"command\":\"play\"") != std::string::npos);
    auto o = render(1440); CHECK(o[1000] > 0.4f);
    CHECK(get("/v1/pads").body.find("\"playing\":true") != std::string::npos);
    // mode ignore : déjà en cours, rien ne se passe ; mode toggle : arrêt
    CHECK(post("/v1/pads/0/play?mode=ignore").body.find("\"command\":\"none\"") != std::string::npos);
    CHECK(post("/v1/pads/0/play?mode=toggle").body.find("\"command\":\"stop\"") != std::string::npos);
    auto q = render(1440); CHECK(std::fabs(q[1400]) < 1e-6f);
    CHECK(post("/v1/pads/0/play?mode=toggle").body.find("\"command\":\"play\"") != std::string::npos);                 // à l'arrêt : toggle lance
    render(480);
    // arrêt de tout
    post("/v1/pads/1/play"); render(480); CHECK(post("/v1/pads/stop_all").status == 200);
    auto z = render(2400); CHECK(std::fabs(z[2300]) < 1e-6f);
    // réglages
    api::Response s = post("/v1/pads/1/settings?gain_db=-6&to_stream=0&loop=1");
    CHECK(s.status == 200 && sb.pad(1).gainDb == -6.f && !sb.pad(1).toStream && sb.pad(1).loop && sb.pad(1).toHead);
    CHECK(s.body.find("\"gain_db\":-6.000") != std::string::npos);
    post("/v1/pads/1/settings?gain_db=99"); CHECK(sb.pad(1).gainDb == 60.f);
    post("/v1/pads/1/settings?gain_db=-500"); CHECK(sb.pad(1).gainDb == -90.f);
    post("/v1/pads/1/settings?to_head=toggle"); CHECK(!sb.pad(1).toHead);
    // requêtes invalides : rien ne change
    CHECK(post("/v1/pads/1/settings?gain_db=-3&loop=bof").status == 400 && sb.pad(1).gainDb == -90.f);
    CHECK(post("/v1/pads/1/settings?gain_db=nan").status == 400);
    CHECK(post("/v1/pads/0/play?mode=zzz").status == 400);
    CHECK(post("/v1/pads/9/play").status == 404 && post("/v1/pads/-1/play").status == 404 && post("/v1/pads/1.5/play").status == 404 && post("/v1/pads/abc/stop").status == 404);
    CHECK(post("/v1/pads/0/danser").status == 404 && post("/v1/pads/0").status == 404);
    CHECK(get("/v1/pads/0/play").status == 405 && post("/v1/pads").status == 405 && get("/v1/pads/stop_all").status == 405);
    // sécurité : jeton obligatoire, pages web refusées
    CHECK(api::handle(req("POST /v1/pads/0/play HTTP/1.1"), srcs, tok, 0, 0, nullptr, &sb).status == 401);
    CHECK(api::handle(req("GET /v1/pads HTTP/1.1"), srcs, tok, 0, 0, nullptr, &sb).status == 401);
    CHECK(post("/v1/pads/0/play", "Origin: http://evil.example\r\n").status == 403);
    CHECK(post("/v1/pads/stop_all", "Origin: http://evil.example\r\n").status == 403);
    // sans soundboard : 404 propre
    CHECK(api::handle(req("POST /v1/pads/0/play?token=abc123 HTTP/1.1"), srcs, tok, 0, 0).status == 404);
    CHECK(api::handle(req("POST /v1/pads/stop_all?token=abc123 HTTP/1.1"), srcs, tok, 0, 0).status == 404);
    // le soundboard est une source comme les autres : son envoi casque se règle par /sends, sans toucher au micro
    CHECK(api::handle(req("POST /v1/sources/1/sends?head_db=-12&token=abc123 HTTP/1.1"), srcs, tok, 0, 0, nullptr, &sb).status == 200 && sb.sends.headDb == -12.f && mic.headDb == 0.f && sb.sends.streamDb == -6.f);
}



// Sources ajoutées à chaud : listes, ajout, retrait. Le moteur Windows et le serveur de test fournissent les vraies fonctions ; ici un faux annuaire.
static void testApiDynamic() {
    using namespace soriq;
    const std::string tok = "abc123";
    const std::string T = "X-Soriq-Token: abc123\r\n";
    StripSends mic;
    std::deque<StripSends> sendsStore; std::deque<FxParams> fxStore; std::deque<std::shared_ptr<std::atomic<bool>>> goneStore;
    std::vector<api::Source> srcs = {{"Micro", &mic, [] { return 0.1; }}};
    std::vector<std::string> log; int addCalls = 0, removeCalls = 0; std::string addError; bool addForgets = false;
    api::Directory dir;
    dir.devices = [] { return std::vector<api::Candidate>{{"{0.0.1}.{id-a}", "Interface \"Pro\" <1>", false, false}, {"{0.0.1}.{id-b}", "Câble virtuel", true, false}}; };
    dir.apps = [] { return std::vector<api::Candidate>{{"1234", "Spotify", false, true}, {"5678", "chrome", true, false}}; };
    dir.add = [&](const std::string& kind, const std::string& key, const std::string& name) -> std::string {
        ++addCalls; log.push_back(kind + "|" + key + "|" + name);
        if (!addError.empty()) return addError;
        if (addForgets) return "";                                                    // moteur défaillant : dit « fait » mais n'ajoute rien
        sendsStore.emplace_back(); fxStore.emplace_back(); goneStore.push_back(std::make_shared<std::atomic<bool>>(false));
        auto g = goneStore.back();
        api::Source s{name.empty() ? kind + " " + key : name, &sendsStore.back(), nullptr, &fxStore.back(), nullptr, kind, true, [g] { return g->load(); }};
        srcs.push_back(s); return "";
    };
    dir.remove = [&](size_t id) -> std::string { ++removeCalls; goneStore[id - 1]->store(true); return ""; };   // le faux annuaire : la source n° id est la (id-1)-ième ajoutée
    auto call = [&](const std::string& line, bool useDir = true, bool withToken = true) { return api::handle(req(line, withToken ? T : ""), srcs, tok, 0, 0, nullptr, nullptr, nullptr, useDir ? &dir : nullptr); };

    // redémarrage du moteur : jeton obligatoire, POST seulement, sans fonction de redémarrage = 404 et rien ne se passe
    int restartCalls = 0;
    CHECK(call("POST /v1/engine/restart HTTP/1.1", true, false).status == 401);
    CHECK(call("POST /v1/engine/restart HTTP/1.1", true).status == 404 && restartCalls == 0);       // pas de fonction branchée
    dir.restartEngine = [&] { ++restartCalls; };
    CHECK(call("GET /v1/engine/restart HTTP/1.1", true).status == 405 && restartCalls == 0);        // un simple GET ne redémarre rien
    CHECK(call("POST /v1/engine/restart HTTP/1.1", false).status == 404 && restartCalls == 0);     // sans annuaire
    { api::Response rr = call("POST /v1/engine/restart HTTP/1.1", true); CHECK(rr.status == 200 && rr.body.find("\"restarting\":true") != std::string::npos && restartCalls == 1); }
    CHECK(api::handle(req("POST /v1/engine/restart HTTP/1.1", "X-Soriq-Token: abc123\r\nOrigin: https://evil.example\r\n"), srcs, tok, 0, 0, nullptr, nullptr, nullptr, &dir).status == 403 && restartCalls == 1);   // pas depuis une autre page web
    // redémarrage léger de l'audio : jeton obligatoire, POST lance, GET lit l'état, rien sans fonction branchée ni sans annuaire
    int audioCalls = 0; std::string audioState = "{\"state\":\"idle\",\"count\":0,\"last_ms\":0,\"message\":\"\"}";
    CHECK(call("POST /v1/audio/restart HTTP/1.1", true, false).status == 401 && call("GET /v1/audio/restart HTTP/1.1", true, false).status == 401);
    CHECK(call("POST /v1/audio/restart HTTP/1.1", true).status == 404 && audioCalls == 0);          // pas de fonction branchée
    dir.restartAudio = [&] { ++audioCalls; audioState = "{\"state\":\"running\",\"count\":0,\"last_ms\":0,\"message\":\"\"}"; };
    CHECK(call("POST /v1/audio/restart HTTP/1.1", true).status == 404 && audioCalls == 0);          // il faut aussi la lecture d'état
    dir.audioRestartStatus = [&] { return audioState; };
    CHECK(call("DELETE /v1/audio/restart HTTP/1.1", true).status == 405 && audioCalls == 0);
    CHECK(call("POST /v1/audio/restart HTTP/1.1", false).status == 404 && audioCalls == 0);
    { api::Response g0 = call("GET /v1/audio/restart HTTP/1.1", true); CHECK(g0.status == 200 && g0.body.find("\"state\":\"idle\"") != std::string::npos && audioCalls == 0); }   // lire l'état ne redémarre rien
    { api::Response rr = call("POST /v1/audio/restart HTTP/1.1", true); CHECK(rr.status == 200 && rr.body.find("\"mode\":\"audio\"") != std::string::npos && audioCalls == 1); }
    { api::Response g1 = call("GET /v1/audio/restart HTTP/1.1", true); CHECK(g1.body.find("\"state\":\"running\"") != std::string::npos); }
    CHECK(api::handle(req("POST /v1/audio/restart HTTP/1.1", "X-Soriq-Token: abc123\r\nOrigin: https://evil.example\r\n"), srcs, tok, 0, 0, nullptr, nullptr, nullptr, &dir).status == 403 && audioCalls == 1);
    // sans annuaire : rien n'est disponible, rien ne change
    CHECK(call("GET /v1/devices HTTP/1.1", false).status == 404);
    CHECK(call("POST /v1/sources/add?kind=device&key=x HTTP/1.1", false).status == 404);
    CHECK(srcs.size() == 1 && addCalls == 0);
    // jeton obligatoire
    CHECK(call("GET /v1/devices HTTP/1.1", true, false).status == 401);
    CHECK(call("POST /v1/sources/add?kind=device&key=x HTTP/1.1", true, false).status == 401);
    CHECK(call("POST /v1/sources/0/remove HTTP/1.1", true, false).status == 401);
    // listes
    const auto dv = call("GET /v1/devices HTTP/1.1");
    CHECK(dv.status == 200 && dv.body.find("\"key\":\"{0.0.1}.{id-a}\"") != std::string::npos && dv.body.find("Interface \\\"Pro\\\" <1>") != std::string::npos && dv.body.find("\"added\":true") != std::string::npos);
    const auto ap = call("GET /v1/apps HTTP/1.1");
    CHECK(ap.status == 200 && ap.body.find("\"name\":\"Spotify\"") != std::string::npos && ap.body.find("\"active\":true") != std::string::npos);
    CHECK(call("POST /v1/devices HTTP/1.1").status == 405 && call("POST /v1/apps HTTP/1.1").status == 405 && call("GET /v1/sources/add?kind=device&key=x HTTP/1.1").status == 405);
    // requêtes invalides : le moteur n'est même pas appelé
    for (const char* bad : {"POST /v1/sources/add HTTP/1.1", "POST /v1/sources/add?kind=mic&key=x HTTP/1.1", "POST /v1/sources/add?kind=device HTTP/1.1", "POST /v1/sources/add?kind=device&key= HTTP/1.1",
                            "POST /v1/sources/add?kind=device&key=a%01b HTTP/1.1", "POST /v1/sources/add?kind=app&key=abc HTTP/1.1", "POST /v1/sources/add?kind=app&key=0 HTTP/1.1", "POST /v1/sources/add?kind=app&key=4 HTTP/1.1",
                            "POST /v1/sources/add?kind=app&key=1e5 HTTP/1.1", "POST /v1/sources/add?kind=app&key=-7 HTTP/1.1", "POST /v1/sources/add?kind=app&key=12345678901 HTTP/1.1", "POST /v1/sources/add?kind=app&key=12.5 HTTP/1.1",
                            "POST /v1/sources/add?kind=device&key=ok&name=a%0Ab HTTP/1.1"})
        CHECK(call(bad).status == 400);
    CHECK(call("POST /v1/sources/add?kind=device&key=" + std::string(301, 'k') + " HTTP/1.1").status == 400);
    CHECK(call("POST /v1/sources/add?kind=device&key=ok&name=" + std::string(65, 'n') + " HTTP/1.1").status == 400);
    CHECK(addCalls == 0 && srcs.size() == 1);
    // ajout d'un périphérique
    const auto a1 = call("POST /v1/sources/add?kind=device&key=%7B0.0.1%7D.%7Bid-a%7D&name=Interface HTTP/1.1");
    CHECK(a1.status == 200 && a1.body.find("\"id\":1") != std::string::npos && a1.body.find("\"kind\":\"device\"") != std::string::npos && a1.body.find("\"removable\":true") != std::string::npos && a1.body.find("\"name\":\"Interface\"") != std::string::npos);
    CHECK(addCalls == 1 && log.back() == "device|{0.0.1}.{id-a}|Interface" && srcs.size() == 2);
    // ajout d'une application, nom par défaut
    const auto a2 = call("POST /v1/sources/add?kind=app&key=1234 HTTP/1.1");
    CHECK(a2.status == 200 && a2.body.find("\"id\":2") != std::string::npos && a2.body.find("\"kind\":\"app\"") != std::string::npos && log.back() == "app|1234|");
    // le moteur peut refuser (déjà ajoutée, système trop ancien…) : rien ne change
    addError = "déjà ajoutée"; const size_t n3 = srcs.size();
    const auto a3 = call("POST /v1/sources/add?kind=app&key=999 HTTP/1.1");
    CHECK(a3.status == 400 && a3.body.find("déjà ajoutée") != std::string::npos && srcs.size() == n3); addError.clear();
    addForgets = true; CHECK(call("POST /v1/sources/add?kind=device&key=ghost HTTP/1.1").status == 500 && srcs.size() == n3); addForgets = false;
    // l'état montre kind et removable ; la source 0 n'est pas retirable
    const auto st = call("GET /v1/state HTTP/1.1");
    CHECK(st.body.find("\"kind\":\"mic\",\"removable\":false") != std::string::npos && st.body.find("\"kind\":\"app\",\"removable\":true") != std::string::npos);
    CHECK(call("POST /v1/sources/0/remove HTTP/1.1").status == 400 && removeCalls == 0);
    CHECK(call("POST /v1/sources/99/remove HTTP/1.1").status == 404 && call("POST /v1/sources/x/remove HTTP/1.1").status == 404 && call("POST /v1/sources/-1/remove HTTP/1.1").status == 404 && call("GET /v1/sources/1/remove HTTP/1.1").status == 405 && removeCalls == 0);
    // maximum de sources ajoutées
    dir.maxAdded = 2;
    CHECK(call("POST /v1/sources/add?kind=device&key=zzz HTTP/1.1").status == 400 && srcs.size() == 3);
    // retrait : la source disparaît, les autres gardent leur numéro, ses routes répondent « inconnue »
    CHECK(call("POST /v1/sources/1/remove HTTP/1.1").status == 200 && removeCalls == 1);
    const auto st2 = call("GET /v1/state HTTP/1.1");
    CHECK(st2.body.find("\"id\":1,") == std::string::npos && st2.body.find("\"id\":0,") != std::string::npos && st2.body.find("\"id\":2,") != std::string::npos);
    CHECK(call("POST /v1/sources/1/sends?head_db=-3 HTTP/1.1").status == 404 && call("POST /v1/sources/1/fx?gate_on=1 HTTP/1.1").status == 404 && call("POST /v1/sources/1/remove HTTP/1.1").status == 404 && removeCalls == 1);
    CHECK(call("POST /v1/sources/2/sends?head_db=-3 HTTP/1.1").status == 200);                 // l'autre source continue de répondre à son numéro
    {   // annuaire incomplet (pas de fonction de retrait) : réponse propre, pas de plantage
        api::Directory half; half.add = dir.add; half.devices = dir.devices;
        const auto hr = api::handle(req("POST /v1/sources/2/remove HTTP/1.1", T), srcs, tok, 0, 0, nullptr, nullptr, nullptr, &half);
        CHECK(hr.status == 404);
    }
    // la place libérée peut servir ; le numéro, lui, n'est jamais réutilisé
    const auto a4 = call("POST /v1/sources/add?kind=device&key=again HTTP/1.1");
    CHECK(a4.status == 200 && a4.body.find("\"id\":3") != std::string::npos);
}

static void testApiUi() {
    using namespace soriq;
    StripSends mic; FxParams fx; MasterParams master;
    std::vector<api::Source> srcs; srcs.push_back({"Micro", &mic, [] { return 0.5; }, &fx, [] { return 0.00178; }});
    const std::string tok = "abc123XYZ";
    static const api::UiPage ui{"<html><meta content=\"%%SORIQ_TOKEN%%\">%%SORIQ_TOKEN%%</html>", "default-src 'none'"};
    auto get = [&](const std::string& line, const std::string& hdr, bool withUi = true) { return api::handle(http::parse(line + "\r\n" + hdr + "\r\n"), srcs, tok, 0, 0, &master, nullptr, withUi ? &ui : nullptr); };
    // noms de machine acceptés / refusés (DNS rebinding)
    for (const char* h : {"127.0.0.1:17900", "localhost:17900", "LOCALHOST:17900", "[::1]:17900", "127.0.0.1"}) CHECK(api::loopbackHost(h));
    for (const char* h : {"evil.example:17900", "127.0.0.1.evil.example:17900", "localhost.evil.example", "127.0.0.1:", "127.0.0.1:abc", "127.0.0.1:99999", "127.0.0.1:0", "", "[::1", "0.0.0.0:17900", "192.168.1.5:17900"}) CHECK(!api::loopbackHost(h));
    // la page : jeton injecté partout, en-têtes de protection, seulement en GET et seulement par un nom local
    api::Response p = get("GET / HTTP/1.1", "Host: 127.0.0.1:17900\r\n");
    CHECK(p.status == 200 && p.type.rfind("text/html", 0) == 0 && p.csp == "default-src 'none'");
    CHECK(p.body == "<html><meta content=\"abc123XYZ\">abc123XYZ</html>");
    CHECK(get("GET /ui HTTP/1.1", "Host: localhost:17900\r\n").status == 200);
    CHECK(get("GET / HTTP/1.1", "Host: evil.example:17900\r\n").status == 403);
    CHECK(get("GET / HTTP/1.1", "").status == 403);                                            // la page n'est servie que sous un nom local explicite (un navigateur envoie toujours Host)
    CHECK(get("POST / HTTP/1.1", "Host: 127.0.0.1:17900\r\n").status == 405);
    CHECK(get("GET / HTTP/1.1", "Host: 127.0.0.1:17900\r\n", false).status == 404);
    CHECK(get("GET / HTTP/1.1", "Host: 127.0.0.1:17900\r\nOrigin: http://evil.example\r\n").status == 403);
    CHECK(get("GET / HTTP/1.1", "Host: 127.0.0.1:17900\r\nSec-Fetch-Site: cross-site\r\n").status == 403);
    CHECK(get("GET / HTTP/1.1", "Host: 127.0.0.1:17900\r\nSec-Fetch-Site: none\r\n").status == 200);        // l'utilisateur tape l'adresse
    { StripSends m2; std::vector<api::Source> s2; s2.push_back({"x", &m2, [] { return 0.0; }});
      CHECK(api::handle(http::parse("GET / HTTP/1.1\r\nHost: 127.0.0.1:1\r\n\r\n"), s2, "bad token!", 0, 0, nullptr, nullptr, &ui).status == 500);   // jeton inutilisable : jamais injecté
      CHECK(api::handle(http::parse("GET / HTTP/1.1\r\nHost: 127.0.0.1:1\r\n\r\n"), s2, "", 0, 0, nullptr, nullptr, &ui).status == 500); }
    // l'API : la page du moteur (Origin = Host) a le droit, une autre page non, même avec le bon jeton
    const std::string tk = "X-Soriq-Token: abc123XYZ\r\n";
    CHECK(get("GET /v1/state HTTP/1.1", "Host: 127.0.0.1:17900\r\nOrigin: http://127.0.0.1:17900\r\n" + tk).status == 200);
    CHECK(get("GET /v1/state HTTP/1.1", "Host: 127.0.0.1:17900\r\nOrigin: http://localhost:17900\r\n" + tk).status == 403);       // autre nom : pas la même origine
    CHECK(get("GET /v1/state HTTP/1.1", "Host: 127.0.0.1:17900\r\nOrigin: null\r\n" + tk).status == 403);
    CHECK(get("GET /v1/state HTTP/1.1", "Origin: http://127.0.0.1:17900\r\n" + tk).status == 403);                                  // Origin sans Host : refusé
    CHECK(get("GET /v1/state HTTP/1.1", "Host: evil.example\r\n" + tk).status == 403);
    CHECK(get("GET /v1/state HTTP/1.1", "Host: 127.0.0.1:17900\r\nSec-Fetch-Site: same-site\r\n" + tk).status == 403);
    CHECK(get("GET /v1/state HTTP/1.1", "Host: 127.0.0.1:17900\r\nSec-Fetch-Site: same-origin\r\n" + tk).status == 200);
    CHECK(get("POST /v1/sources/0/sends?head_db=-5 HTTP/1.1", "Host: 127.0.0.1:17900\r\nOrigin: http://evil.example\r\n" + tk).status == 403 && mic.headDb.load() == 0.f);
    // niveau d'entrée : « level » (linéaire) et « level_db » (dBFS à 0,1 près) ; sans fonction level, on retombe sur peak
    const std::string st = get("GET /v1/state HTTP/1.1", "Host: 127.0.0.1:17900\r\n" + tk).body;
    CHECK(st.find("\"level_db\":-55.0") != std::string::npos);
    CHECK(st.find("\"peak\":0.500") != std::string::npos);
    { std::vector<api::Source> s3; s3.push_back({"y", &mic, [] { return 0.1; }});
      CHECK(api::handle(http::parse("GET /v1/state HTTP/1.1\r\n" + tk + "\r\n"), s3, tok, 0, 0).body.find("\"level_db\":-20.0") != std::string::npos); }
    { std::vector<api::Source> s4; s4.push_back({"z", &mic, [] { return 0.0; }, nullptr, [] { return 0.0; }});
      CHECK(api::handle(http::parse("GET /v1/state HTTP/1.1\r\n" + tk + "\r\n"), s4, tok, 0, 0).body.find("\"level_db\":-120.0") != std::string::npos); }
    // la réponse HTTP complète
    const std::string wire = api::serialize(p);
    CHECK(wire.rfind("HTTP/1.1 200 OK\r\n", 0) == 0 && wire.find("Content-Security-Policy: default-src 'none'\r\n") != std::string::npos && wire.find("X-Frame-Options: DENY") != std::string::npos);
    CHECK(wire.find("Content-Length: " + std::to_string(p.body.size()) + "\r\n") != std::string::npos && wire.find("X-Content-Type-Options: nosniff") != std::string::npos);
    const std::string wj = api::serialize(api::Response{404, "{}"});
    CHECK(wj.find("Content-Security-Policy") == std::string::npos && wj.find("application/json; charset=utf-8") != std::string::npos && wj.find("Cache-Control: no-store") != std::string::npos);
    // la vraie page embarquée : marqueur du jeton présent une fois, aucun script externe, CSP à empreintes
    const std::string html = soriq::ui::kHtml, csp = soriq::ui::kCsp;
    CHECK(html.find("%%SORIQ_TOKEN%%") != std::string::npos && html.find("<script src") == std::string::npos);
    CHECK(csp.find("script-src 'sha256-") != std::string::npos && csp.find("unsafe-inline") == std::string::npos && csp.find("frame-ancestors 'none'") != std::string::npos);
}


// --- PNG : on relit ce qu'on a écrit (signature, CRC de chaque bloc, Adler, pixels) avec un décodeur « stocké » indépendant de l'encodeur
static uint32_t be32(const std::string& s, size_t o) { return ((uint32_t)(uint8_t)s[o] << 24) | ((uint32_t)(uint8_t)s[o + 1] << 16) | ((uint32_t)(uint8_t)s[o + 2] << 8) | (uint8_t)s[o + 3]; }
static bool decodePng(const std::string& png, int& w, int& h, std::vector<uint8_t>& rgba) {
    if (png.size() < 8 + 25 + 12 || png.compare(0, 8, "\x89PNG\r\n\x1a\n") != 0) return false;
    size_t o = 8; std::string idat; bool sawEnd = false; w = h = 0;
    while (o + 12 <= png.size()) {
        const uint32_t len = be32(png, o); if (o + 12 + len > png.size()) return false;
        const std::string type = png.substr(o + 4, 4), data = png.substr(o + 8, len);
        const std::string td = png.substr(o + 4, 4 + len);
        if (be32(png, o + 8 + len) != soriq::img::crc32(reinterpret_cast<const uint8_t*>(td.data()), td.size())) return false;
        if (type == "IHDR") { if (len != 13 || data[8] != 8 || data[9] != 6) return false; w = (int)be32(data, 0); h = (int)be32(data, 4); }
        else if (type == "IDAT") idat += data;
        else if (type == "IEND") { sawEnd = true; break; }
        o += 12 + len;
    }
    if (!sawEnd || w <= 0 || h <= 0 || idat.size() < 6 || idat[0] != 0x78) return false;
    std::string raw; size_t z = 2;
    for (;;) {
        if (z + 5 > idat.size()) return false;
        const bool last = idat[z] & 1; const size_t n = (uint8_t)idat[z + 1] | ((size_t)(uint8_t)idat[z + 2] << 8);
        const size_t nn = (uint8_t)idat[z + 3] | ((size_t)(uint8_t)idat[z + 4] << 8);
        if ((idat[z] & 6) != 0 || (n ^ 0xFFFF) != nn || z + 5 + n > idat.size()) return false;
        raw.append(idat, z + 5, n); z += 5 + n; if (last) break;
    }
    if (z + 4 != idat.size() || be32(idat, z) != soriq::img::adler32(reinterpret_cast<const uint8_t*>(raw.data()), raw.size())) return false;
    if (raw.size() != (size_t)(1 + w * 4) * h) return false;
    rgba.clear();
    for (int y = 0; y < h; ++y) { if (raw[(size_t)y * (1 + w * 4)] != 0) return false; for (int i = 0; i < w * 4; ++i) rgba.push_back((uint8_t)raw[(size_t)y * (1 + w * 4) + 1 + i]); }
    return true;
}
static void testPng() {
    using namespace soriq::img;
    // valeurs connues
    CHECK(crc32(reinterpret_cast<const uint8_t*>("123456789"), 9) == 0xCBF43926u);
    CHECK(adler32(reinterpret_cast<const uint8_t*>("Wikipedia"), 9) == 0x11E60398u);
    {   // valeurs de référence calculées avec zlib sur 100 000 octets (modulo 65521 vraiment exercé)
        std::vector<uint8_t> long100k; for (int i = 0; i < 100000; ++i) long100k.push_back((uint8_t)((i * 7) & 0xFF));
        CHECK(adler32(long100k.data(), long100k.size()) == 0x6a10942fu && crc32(long100k.data(), long100k.size()) == 0xeaf0153u);
    }
    CHECK(base64("") == "" && base64("f") == "Zg==" && base64("fo") == "Zm8=" && base64("foo") == "Zm9v" && base64("foob") == "Zm9vYg==" && base64("fooba") == "Zm9vYmE=" && base64("foobar") == "Zm9vYmFy");
    // aller-retour, petite image
    std::vector<uint8_t> px; for (int i = 0; i < 3 * 2 * 4; ++i) px.push_back((uint8_t)(i * 11 + 3));
    int w = 0, h = 0; std::vector<uint8_t> back;
    CHECK(decodePng(encodePng(px.data(), 3, 2), w, h, back) && w == 3 && h == 2 && back == px);
    // aller-retour, 32×32 (l'icône réelle) et une image assez grande pour dépasser un bloc « stocké » (> 65535 octets)
    std::vector<uint8_t> big; for (int i = 0; i < 200 * 100 * 4; ++i) big.push_back((uint8_t)((i * 7) ^ (i >> 5)));
    CHECK(decodePng(encodePng(big.data(), 200, 100), w, h, back) && w == 200 && h == 100 && back == big);
    std::vector<uint8_t> ic(32 * 32 * 4, 0x80);
    const std::string uri = pngDataUri(ic.data(), 32, 32);
    CHECK(uri.rfind("data:image/png;base64,", 0) == 0 && uri.size() < 6000 && uri.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/=:;,", 0) == std::string::npos);
    // un seul octet change → le décodeur le voit (CRC)
    std::string bad = encodePng(px.data(), 3, 2); bad[bad.size() - 20] ^= 1;
    CHECK(!decodePng(bad, w, h, back));
    // entrées absurdes
    CHECK(encodePng(nullptr, 4, 4).empty() && encodePng(px.data(), 0, 2).empty() && encodePng(px.data(), 3, -1).empty() && encodePng(px.data(), 2000, 2).empty() && pngDataUri(px.data(), 0, 0).empty());
}

// --- renommer et icône
static void testApiRenameIcon() {
    using namespace soriq;
    const std::string tok = "abc123", T = "X-Soriq-Token: abc123\r\n";
    StripSends a, b, c; bool bGone = false; int iconCalls = 0;
    std::vector<api::Source> srcs = {{"Micro", &a, [] { return 0.1; }}, {"Spotify", &b, nullptr, nullptr, nullptr, "app", true, [&] { return bGone; }}, {"Jeu", &c, nullptr, nullptr, nullptr, "app", true}};
    srcs[1].hasIcon = true; srcs[1].icon = [&] { ++iconCalls; return std::string("data:image/png;base64,AAAA"); };
    srcs[2].hasIcon = true; srcs[2].icon = [] { return std::string(); };       // l'extraction a échoué : pas d'icône
    auto call = [&](const std::string& line, bool withToken = true) { return api::handle(req(line, withToken ? T : ""), srcs, tok, 0, 0, nullptr, nullptr, nullptr, nullptr); };
    // état : has_icon n'apparaît vrai que pour les sources qui en ont
    const auto st = call("GET /v1/state HTTP/1.1");
    CHECK(st.status == 200 && st.body.find("\"has_icon\":true") != std::string::npos && st.body.find("\"has_icon\":false") != std::string::npos);
    // icône
    CHECK(call("GET /v1/sources/1/icon HTTP/1.1", false).status == 401);
    const auto ic = call("GET /v1/sources/1/icon HTTP/1.1");
    CHECK(ic.status == 200 && ic.body == "{\"icon\":\"data:image/png;base64,AAAA\"}" && iconCalls == 1);
    CHECK(call("GET /v1/sources/0/icon HTTP/1.1").status == 404);                    // pas d'icône pour le micro
    CHECK(call("GET /v1/sources/2/icon HTTP/1.1").status == 404);                    // extraction vide
    CHECK(call("GET /v1/sources/9/icon HTTP/1.1").status == 404 && call("GET /v1/sources/x/icon HTTP/1.1").status == 404);
    CHECK(call("POST /v1/sources/1/icon HTTP/1.1").status == 405);
    // renommer
    CHECK(call("POST /v1/sources/1/rename?name=Musique HTTP/1.1", false).status == 401);
    const auto rn = call("POST /v1/sources/1/rename?name=Musique%20du%20stream HTTP/1.1");
    CHECK(rn.status == 200 && srcs[1].name == "Musique du stream" && rn.body.find("\"name\":\"Musique du stream\"") != std::string::npos);
    CHECK(call("POST /v1/sources/0/rename?name=Mon%20micro HTTP/1.1").status == 200 && srcs[0].name == "Mon micro");        // toutes les sources, pas seulement les ajoutées
    CHECK(call("POST /v1/sources/1/rename?name=%20%20Espaces%20%20 HTTP/1.1").status == 200 && srcs[1].name == "Espaces");   // espaces de bord retirés
    CHECK(call("POST /v1/sources/1/rename?name=%C3%89t%C3%A9%20%F0%9F%8E%A7 HTTP/1.1").status == 200 && srcs[1].name == "Été 🎧");   // accents et émoji
    {   // le nom d'origine survit aux renommages successifs (la page en déduit le pictogramme)
        const auto o = call("GET /v1/state HTTP/1.1").body;
        CHECK(o.find("\"name\":\"Été 🎧\",\"orig_name\":\"Spotify\"") != std::string::npos);
        CHECK(o.find("\"name\":\"Jeu\",\"orig_name\":\"Jeu\"") != std::string::npos);     // jamais renommée : identique
    }
    const std::string keep = srcs[1].name;
    for (const char* bad : {"POST /v1/sources/1/rename HTTP/1.1", "POST /v1/sources/1/rename?name= HTTP/1.1", "POST /v1/sources/1/rename?name=%20%20 HTTP/1.1", "POST /v1/sources/1/rename?name=a%0Ab HTTP/1.1",
                            "POST /v1/sources/1/rename?name=a%00b HTTP/1.1", "POST /v1/sources/1/rename?name=a%7Fb HTTP/1.1", "POST /v1/sources/1/rename?name=%C3 HTTP/1.1", "POST /v1/sources/1/rename?name=%FF%FE HTTP/1.1",
                            "POST /v1/sources/1/rename?name=%C0%AF HTTP/1.1", "POST /v1/sources/1/rename?name=%ED%A0%80 HTTP/1.1", "POST /v1/sources/1/rename?name=%F4%90%80%80 HTTP/1.1"})
        CHECK(call(bad).status == 400 && srcs[1].name == keep);
    CHECK(call("POST /v1/sources/1/rename?name=" + std::string(64, 'a') + " HTTP/1.1").status == 200 && srcs[1].name.size() == 64);
    CHECK(call("POST /v1/sources/1/rename?name=" + std::string(65, 'a') + " HTTP/1.1").status == 400 && srcs[1].name.size() == 64);
    CHECK(call("GET /v1/sources/1/rename?name=x HTTP/1.1").status == 405);
    CHECK(call("POST /v1/sources/7/rename?name=x HTTP/1.1").status == 404 && call("POST /v1/sources/-1/rename?name=x HTTP/1.1").status == 404);
    // source retirée : ni nom ni icône
    bGone = true;
    CHECK(call("POST /v1/sources/1/rename?name=Fantome HTTP/1.1").status == 404 && call("GET /v1/sources/1/icon HTTP/1.1").status == 404 && srcs[1].name.size() == 64);
    // le nom reste échappé dans le JSON
    CHECK(call("POST /v1/sources/2/rename?name=a%22b%5Cc HTTP/1.1").status == 200 && call("GET /v1/state HTTP/1.1").body.find("a\\\"b\\\\c") != std::string::npos);
    // candidats d'applications avec icône
    api::Directory dir;
    dir.apps = [] { return std::vector<api::Candidate>{{"1234", "Spotify", false, true, "data:image/png;base64,QUJD"}, {"5678", "chrome", true, false, ""}}; };
    const auto ap = api::handle(req("GET /v1/apps HTTP/1.1", T), srcs, tok, 0, 0, nullptr, nullptr, nullptr, &dir);
    CHECK(ap.status == 200 && ap.body.find("\"icon\":\"data:image/png;base64,QUJD\"") != std::string::npos);
    CHECK(ap.body.find("\"icon\"") == ap.body.rfind("\"icon\""));                   // une seule icône : la seconde application n'en a pas
}

// --- sauvegarde des réglages
static void testSettings() {
    using namespace soriq;
    const std::string tok = "abc123";
    struct Rig {
        StripSends mic, dev, app; FxParams fx; TrackEqParams devTeq, appTeq; MasterParams master; Soundboard sb{48000.f}; std::vector<api::Source> srcs; bool devGone = false;
        Rig(bool withDev) {
            sb.add("Klaxon", std::vector<float>(480, 0.1f)); sb.add("Jingle", std::vector<float>(480, 0.1f));
            srcs.push_back({"Microphone (fifine SC3)", &mic, [] { return 0.0; }, &fx});
            if (withDev) {
                api::Source d; d.name = "Entrée ligne"; d.sends = &dev; d.kind = "device"; d.key = "{0.0.1}.{id-a}"; d.removable = true; d.teq = &devTeq; d.removed = [this] { return devGone; }; srcs.push_back(d);
            }
        }
        void addApp(const std::string& exe) { api::Source a; a.name = exe; a.sends = &app; a.kind = "app"; a.key = "4242"; a.removable = true; a.teq = &appTeq; srcs.push_back(a); }
    };
    auto set = [&](Rig& r, const std::string& path, const std::string& q) { return settings::Store::post(r.srcs, tok, &r.master, &r.sb, path, q); };
    // 1) on règle tout, on capture, on écrit
    Rig a(true); a.addApp("Spotify.exe");
    CHECK(set(a, "/v1/sources/0/sends", "head_db=-12.5&stream_db=-3&head_mute=1") == 200);
    CHECK(set(a, "/v1/sources/0/fx", "gate_on=1&gate_threshold_db=-40&eq_mid_hz=1500&reverb_on=1&reverb_mix_pct=35&nr_amount_pct=60&voice_pitch_st=-4.5&fx_marker=2&fx_monitor_on=1") == 200);
    CHECK(set(a, "/v1/sources/0/rename", "name=Mon%20micro") == 200);
    CHECK(set(a, "/v1/sources/1/sends", "head_db=-30&stream_db=-20") == 200 && set(a, "/v1/sources/1/rename", "name=Ma%20table%20de%20mixage") == 200);
    CHECK(set(a, "/v1/sources/2/sends", "head_db=-40&stream_db=-9&stream_mute=1") == 200 && set(a, "/v1/sources/2/rename", "name=Musique%20%F0%9F%8E%A7") == 200);
    CHECK(set(a, "/v1/sources/2/teq", "teq_on=1&teq_b1_db=8&teq_b1_hz=85&teq_b4_db=-3.5&teq_preamp_db=-2") == 200 && set(a, "/v1/sources/1/teq", "teq_b5_db=4") == 200);
    CHECK(set(a, "/v1/master", "limiter_on=0&limiter_ceiling_db=-4&out_head_db=-9&out_stream_db=2&out_obs_db=-7") == 200);
    CHECK(set(a, "/v1/sources/2/sends", "to_obs=0") == 200 && set(a, "/v1/sources/0/sends", "to_stream=0") == 200);
    CHECK(set(a, "/v1/sources/0/sends", "solo=1") == 200);
    CHECK(set(a, "/v1/pads/1/settings", "gain_db=-7&to_head=0&loop=1") == 200);
    settings::Store st; st.capture(a.srcs, &a.master, &a.sb);
    const std::string txt = st.text();
    CHECK(txt.rfind("SORIQ-REGLAGES 1\n", 0) == 0 && txt.find("🎧") == std::string::npos && txt.find("Musique%20%F0%9F%8E%A7") != std::string::npos);        // le nom choisi est encodé, jamais brut
    CHECK(settings::Store::parse(txt).text() == txt);                                                     // écrire → lire → écrire : identique
    // 2) nouveau lancement : mêmes sources par défaut, on réapplique
    Rig b(false); b.addApp("Spotify.exe");
    const settings::Store re = settings::Store::parse(txt);
    re.applyMaster(b.srcs, tok, &b.master); re.applyPads(b.srcs, tok, &b.sb);
    CHECK(re.applyTo(0, b.srcs, tok, &b.master, &b.sb) && re.applyTo(1, b.srcs, tok, &b.master, &b.sb));
    CHECK(b.srcs[0].name == "Mon micro" && b.srcs[0].origName == "Microphone (fifine SC3)");
    CHECK(b.mic.headDb.load() == -12.5f && b.mic.streamDb.load() == -3.f && b.mic.headMute.load() && !b.mic.streamMute.load());
    CHECK(b.fx.gate.on.load() && b.fx.gate.thresholdDb.load() == -40.f && b.fx.eq.midHz.load() == 1500.f && b.fx.rev.on.load() && b.fx.rev.mixPct.load() == 35.f && b.fx.nr.amountPct.load() == 60.f && b.fx.voice.pitchSt.load() == -4.5f && b.fx.marker.load() == 2 && b.fx.monitorFx.load() && !b.fx.echo.on.load());
    CHECK(b.srcs[1].name == "Musique 🎧" && b.app.headDb.load() == -40.f && b.app.streamDb.load() == -9.f && b.app.streamMute.load() && !b.app.headMute.load());
    CHECK(b.appTeq.on.load() && b.appTeq.db[0].load() == 8.f && b.appTeq.hz[0].load() == 85.f && b.appTeq.db[3].load() == -3.5f && b.appTeq.preampDb.load() == -2.f && b.appTeq.db[1].load() == 0.f);   // l'égaliseur revient tel qu'il était
    CHECK(!b.devTeq.on.load() && b.devTeq.db[4].load() == 0.f && txt.find("teq_b5_db=4.000") != std::string::npos);    // le périphérique absent ne touche pas la piste d'application, mais son égaliseur reste dans le fichier
    CHECK(!b.master.limiterOn.load() && b.master.ceilingDb.load() == -4.f);
    CHECK(b.master.outObsDb.load() == -7.f && !b.app.toObs.load() && b.app.toStream.load() && !b.mic.toStream.load() && b.mic.toObs.load());   // routage et volume OBS reviennent tels quels
    CHECK(b.sb.pad(1).gainDb.load() == -7.f && !b.sb.pad(1).toHead.load() && b.sb.pad(1).toStream.load() && b.sb.pad(1).loop.load() && b.sb.pad(0).gainDb.load() == 0.f);
    // anciens fichiers (v0.15, 8 champs, sans égaliseur) : lus sans erreur, la piste reçoit l'égaliseur « comme avant » (une fois) ; égaliseur illisible : cette requête est refusée en bloc
    { Rig o(false); o.addApp("Spotify.exe");
      const settings::Store old = settings::Store::parse("SORIQ-REGLAGES 1\nsrc\t1\tapp%7CSpotify.exe\tapp\t\t\thead_db=-7&stream_db=-5\t\n");
      CHECK(old.entries.size() == 1 && old.applyTo(1, o.srcs, tok, &o.master, &o.sb) && o.app.headDb.load() == -7.f && o.appTeq.on.load() && o.appTeq.db[0].load() == 8.f && o.appTeq.preampDb.load() == 0.f);
      Rig w(false); w.addApp("Spotify.exe");
      const settings::Store bad = settings::Store::parse("SORIQ-REGLAGES 1\nsrc\t1\tapp%7CSpotify.exe\tapp\t\t\thead_db=-7\t\tteq_on=1&teq_b1_db=abc\n");
      CHECK(bad.applyTo(1, w.srcs, tok, &w.master, &w.sb) && w.appTeq.db[0].load() == 8.f && w.app.headDb.load() == -7.f);   // requête illisible refusée en bloc : la piste reste à plat, donc reçoit le réglage par défaut
      Rig h(false); h.addApp("Spotify.exe");
      const settings::Store hi = settings::Store::parse("SORIQ-REGLAGES 1\nsrc\t1\tapp%7CSpotify.exe\tapp\t\t\thead_db=-7\t\tteq_on=1&teq_b1_db=999&teq_b2_hz=-4\n");
      CHECK(hi.applyTo(1, h.srcs, tok, &h.master, &h.sb) && h.appTeq.db[0].load() == 12.f && h.appTeq.hz[1].load() == 100.f);                                // hors bornes : ramené
      CHECK(settings::Store::parse("SORIQ-REGLAGES 1\nsrc\t1\tapp%7CX\tapp\t\t\thead_db=1\t\tteq_on=1\textra\n").entries.empty());           // 10 champs : ligne ignorée
      CHECK(settings::Store::parse("SORIQ-REGLAGES 1\nsrc\t1\tapp%7CX\tapp\t\t\thead_db=1\t\tteq_on=1\r\n").entries.empty()); }               // retour chariot dans l'égaliseur : ignorée
    // la réapplication est exacte : recapturer redonne le même fichier (périphérique absent : son entrée est gardée)
    settings::Store st2 = re; st2.capture(b.srcs, &b.master, &b.sb);
    auto noDone = [](std::string t) { std::string o; size_t i = 0; while (i < t.size()) { size_t e = t.find('\n', i); if (e == std::string::npos) e = t.size() - 1; if (t.compare(i, 8, "teqdone\t") != 0) o += t.substr(i, e - i + 1); i = e + 1; } return o; };
    CHECK(noDone(st2.text()) == noDone(txt));
    // 2 bis) égaliseur « comme avant » : proposé une seule fois par piste, jamais par-dessus un réglage
    {
        CHECK(teqDefaultFor("app", "Spotify.exe") == TeqDefault::MusicGame && teqDefaultFor("app", "DeadByDaylight-Win64-Shipping.exe") == TeqDefault::MusicGame);
        CHECK(teqDefaultFor("app", "Discord.exe") == TeqDefault::None && teqDefaultFor("app", "ms-teams.exe") == TeqDefault::None);
        CHECK(teqDefaultFor("app", "TikTok LIVE Studio.exe") == TeqDefault::Alerts && teqDefaultFor("app", "obs64.exe") == TeqDefault::Alerts);
        CHECK(teqDefaultFor("device", "Entrée ligne") == TeqDefault::None && teqDefaultFor("mic", "Spotify.exe") == TeqDefault::None);
        TrackEqParams m; CHECK(teqIsPlain(m)); teqApplyDefault(m, TeqDefault::MusicGame);
        CHECK(m.on.load() && m.preampDb.load() == 0.f && m.db[0].load() == 8.f && m.db[4].load() == 4.f && m.db[1].load() == 0.f && m.db[2].load() == 0.f && m.db[3].load() == 0.f && !teqIsPlain(m));
        CHECK(teqResponseDb(m, 48000, 60) > 6.0 && teqResponseDb(m, 48000, 1000) > -1.0 && teqResponseDb(m, 48000, 1000) < 1.0 && teqResponseDb(m, 48000, 15000) > 3.0);   // graves et aigus montent, les médiums restent
        TrackEqParams al; teqApplyDefault(al, TeqDefault::Alerts); CHECK(al.on.load() && al.db[0].load() == 0.f && al.db[4].load() == 4.f && al.preampDb.load() == 0.f);
        TrackEqParams keep; teqApplyDefault(keep, TeqDefault::None); CHECK(teqIsPlain(keep));
        // une piste à plat (ancienne sauvegarde) reçoit le réglage une fois ; si l'utilisateur remet à plat, il reste à plat
        Rig c(false); c.addApp("Spotify.exe"); c.addApp("Discord.exe");
        const std::string old = "SORIQ-REGLAGES 1\nsrc\t1\tapp%7CSpotify.exe\tapp\t\t\thead_db=-7\t\tteq_on=0&teq_b1_db=0.000\n";
        settings::Store ds = settings::Store::parse(old);
        CHECK(ds.applyTo(1, c.srcs, tok, &c.master, &c.sb) && c.appTeq.on.load() && c.appTeq.db[0].load() == 8.f);
        CHECK(!ds.applyTo(2, c.srcs, tok, &c.master, &c.sb) && ds.teqDone.size() == 1);                     // l'appli de discussion reste à plat et n'est pas marquée
        const std::string t1 = ds.text(); CHECK(t1.find("teqdone\tapp%7CSpotify.exe\n") != std::string::npos);
        settings::Store ds2 = settings::Store::parse(t1); CHECK(ds2.teqDone.count("app|Spotify.exe") == 1);
        set(c, "/v1/sources/1/teq", "teq_on=0&teq_b1_db=0&teq_b5_db=0"); c.appTeq.preampDb = 0.f;
        ds2.applyTo(1, c.srcs, tok, &c.master, &c.sb); CHECK(teqIsPlain(c.appTeq));                         // déjà proposé : on ne remet pas
        CHECK(settings::Store::parse("SORIQ-REGLAGES 1\nteqdone\t\nteqdone\ta\tb\n").teqDone.empty());  // lignes abîmées ignorées
    }
    // 3) périphériques : à rajouter au lancement, sauf si retirés
    const auto devs = re.devicesToRestore();
    CHECK(devs.size() == 1 && devs[0]->devKey == "{0.0.1}.{id-a}" && devs[0]->name == "Ma table de mixage");
    a.devGone = true; settings::Store st3 = st; st3.capture(a.srcs, &a.master, &a.sb);
    CHECK(st3.devicesToRestore().empty() && st3.text().find("src\t0\t") != std::string::npos);            // retirée : on n'insiste pas, mais ses réglages restent
    a.devGone = false; st3.capture(a.srcs, &a.master, &a.sb); CHECK(st3.devicesToRestore().size() == 1);   // ré-ajoutée : de nouveau active
    // une source qui n'existe pas (ou sans réglages sauvegardés) : rien ne bouge
    Rig c(false); CHECK(!settings::Store().applyTo(0, c.srcs, tok) && c.mic.headDb.load() == 0.f && !settings::Store::parse("").applyTo(0, c.srcs, tok) && !re.applyTo(9, c.srcs, tok));
    // 4) fichier hostile ou abîmé : jamais de plantage, jamais plus de pouvoir que la page
    const std::vector<std::string> junk = {
        "", "\n", "SORIQ-REGLAGES 2\nsrc\t1\tx\n", "SORIQ-REGLAGES 1", std::string("SORIQ-REGLAGES 1\n") + std::string(600 * 1024, 'x'),
        "SORIQ-REGLAGES 1\nsrc\t1\tmic%7CMicrophone%20%28fifine%20SC3%29\tmic\t\t\thead_db=abc&stream_db=-2\t\n",                         // valeur non numérique : cette requête est refusée en bloc, rien n'est modifié
        "SORIQ-REGLAGES 1\nsrc\t1\tmic%7CMicrophone%20%28fifine%20SC3%29\tmic\t\t%0Ax\thead_db=1\t\n",                                       // nom avec un saut de ligne : refusé par la validation des noms
        "SORIQ-REGLAGES 1\nsrc\t1\tmic%7CMicrophone%20%28fifine%20SC3%29\tmic\t\t\thead_db=999&stream_db=-999\tgate_threshold_db=-5000&comp_ratio=1e9\n",   // hors bornes : ramené aux bornes
        "SORIQ-REGLAGES 1\nsrc\t1\tbad\tevil\t\t\t\t\nsrc\t2\ta\tmic\t\t\t\t\nsrc\tx\nmaster\nmaster\tlimiter_on=zzz\npad\tKlaxon\tgain_db=nan\npad\n\t\t\t\n",
        "SORIQ-REGLAGES 1\n\t\t\t\t\t\t\t\t\t\t\t\n&&&===\n"};
    for (const std::string& j : junk) {
        Rig h(false); const settings::Store hs = settings::Store::parse(j);
        hs.applyMaster(h.srcs, tok, &h.master); hs.applyPads(h.srcs, tok, &h.sb); hs.applyTo(0, h.srcs, tok, &h.master, &h.sb);
        CHECK(h.mic.headDb.load() <= 60.f && h.mic.headDb.load() >= -90.f && h.mic.streamDb.load() <= 60.f && h.mic.streamDb.load() >= -90.f);
        CHECK(h.fx.gate.thresholdDb.load() >= -90.f && h.fx.comp.ratio.load() <= 20.f && h.master.ceilingDb.load() <= 0.f && h.srcs[0].name.find('\n') == std::string::npos);
        (void)hs.text();
    }
    { Rig h(false); settings::Store::parse(junk[5]).applyTo(0, h.srcs, tok, &h.master, &h.sb); CHECK(h.mic.headDb.load() == 0.f && h.mic.streamDb.load() == -6.f); }          // requête refusée : rien de modifié, même pas head_db
    { Rig h(false); settings::Store::parse(junk[6]).applyTo(0, h.srcs, tok, &h.master, &h.sb); CHECK(h.srcs[0].name == "Microphone (fifine SC3)"); }
    { Rig h(false); settings::Store::parse(junk[7]).applyTo(0, h.srcs, tok, &h.master, &h.sb); CHECK(h.mic.headDb.load() == 60.f && h.mic.streamDb.load() == -90.f && h.fx.gate.thresholdDb.load() == -90.f && h.fx.comp.ratio.load() == 20.f); }
    {   // limites de lecture : fichier trop gros, ligne « src » incomplète, requête démesurée, famille inconnue
        std::string huge = "SORIQ-REGLAGES 1\n"; while (huge.size() < 600 * 1024) huge += "pad\tKlaxon\tgain_db=-1\n";
        CHECK(settings::Store::parse(huge).pads.empty());
        CHECK(settings::Store::parse("SORIQ-REGLAGES 1\nsrc\t1\tmic%7CX\tmic\t\t\thead_db=1\n").entries.empty());
        CHECK(settings::Store::parse("SORIQ-REGLAGES 1\nsrc\t1\tmic%7CX\tmic\t\t\t" + std::string(5000, 'a') + "\t\n").entries.empty());
        CHECK(settings::Store::parse("SORIQ-REGLAGES 1\nsrc\t1\tmic%7CX\tmic\t\t\thead_db=1\r\t\n").entries.empty());
        CHECK(settings::Store::parse("SORIQ-REGLAGES 1\nsrc\t1\tx\tevil\t\t\thead_db=1\t\n").entries.empty() && settings::Store::parse("SORIQ-REGLAGES 1\nsrc\t1\tx\tmic\t\t\thead_db=1\t\n").entries.size() == 1);
        CHECK(settings::Store::parse("SORIQ-REGLAGES 1\nsrc\t1\t\tmic\t\t\thead_db=1\t\n").entries.empty());                     // clé vide
        CHECK(settings::enc("a b%/é\t") == "a%20b%25%2F%C3%A9%09" && settings::dec(settings::enc("Été 🎧 100%")) == "Été 🎧 100%");
    }
    // 5) le fichier ne grossit pas sans fin : au plus 128 entrées, les absentes les plus anciennes d'abord
    settings::Store big; { settings::Entry d; d.key = "device|{0.0.1}.{id-a}"; d.kind = "device"; d.devKey = "{0.0.1}.{id-a}"; big.entries.push_back(d); }
    for (int i = 0; i < 300; ++i) { settings::Entry e; e.key = "app|App" + std::to_string(i); e.kind = "app"; big.entries.push_back(e); }
    big.capture(a.srcs, &a.master, &a.sb); CHECK(big.entries.size() <= settings::Store::kMaxEntries && settings::Store::parse(big.text()).entries.size() == big.entries.size());
    CHECK(std::any_of(big.entries.begin(), big.entries.end(), [](const settings::Entry& e) { return e.key == "device|{0.0.1}.{id-a}"; }));       // les présentes ne sont jamais oubliées
}

// --- égaliseur de piste
static double sineGainDb(soriq::TrackEq& eq, const soriq::TrackEqParams& p, double f, double sr = 48000.0) {
    const std::size_t n = 480, blocks = 40; double inE = 0, outE = 0; std::vector<float> b(n); std::size_t t = 0;
    for (std::size_t k = 0; k < blocks; ++k) {
        for (std::size_t i = 0; i < n; ++i, ++t) b[i] = static_cast<float>(0.25 * std::sin(2 * soriq::kPi * f * static_cast<double>(t) / sr));
        std::vector<float> in = b; eq.process(b.data(), n, p);
        if (k >= blocks / 2) for (std::size_t i = 0; i < n; ++i) { inE += in[i] * in[i]; outE += b[i] * b[i]; }      // on mesure une fois le régime établi
    }
    return 10.0 * std::log10(outE / inE);
}
static void testTrackEq() {
    using namespace soriq;
    // à plat ou éteint : le son est rendu tel quel, au bit près
    { TrackEqParams p; TrackEq eq; std::vector<float> a(480), b; for (std::size_t i = 0; i < a.size(); ++i) a[i] = std::sin(0.05f * (float)i) * 0.5f; b = a;
      eq.process(b.data(), b.size(), p); CHECK(a == b);
      p.db[0] = 9.f; eq.process(b.data(), b.size(), p); CHECK(a == b);                    // des gains réglés mais « éteint » : rien ne passe par les filtres
      for (int i = 0; i < kTeqBands; ++i) CHECK(p.hz[i].load() == (float)kTeqSpec[i].defHz); }
    // basses +9 dB à 100 Hz : le sinus mesuré suit la formule de la courbe (à 0,1 dB), et les aigus ne bougent pas
    { TrackEqParams p; p.on = true; p.db[0] = 9.f; TrackEq eq;
      const double g30 = sineGainDb(eq, p, 30), g100 = sineGainDb(eq, p, 100), g8k = sineGainDb(eq, p, 8000);
      CHECK(std::fabs(g30 - teqResponseDb(p, 48000, 30)) < 0.1 && std::fabs(g100 - teqResponseDb(p, 48000, 100)) < 0.1 && std::fabs(g8k - teqResponseDb(p, 48000, 8000)) < 0.1);
      CHECK(g30 > 8.0 && g100 > 4.0 && g100 < 5.0 && std::fabs(g8k) < 0.3); }                // étagère : plein effet loin sous la fréquence, moitié (≈ +4,5 dB) à la fréquence, rien au-dessus
    // cloche : +10 dB à 1 kHz ; la fréquence déplacée déplace la bosse
    { TrackEqParams p; p.on = true; p.db[2] = 10.f; TrackEq eq; CHECK(std::fabs(sineGainDb(eq, p, 1000) - 10.0) < 0.2); TrackEq e2; CHECK(std::fabs(sineGainDb(e2, p, 100)) < 1.5 && std::fabs(sineGainDb(e2, p, 12000)) < 1.5);
      p.hz[2] = 2000.f; TrackEq e3; CHECK(std::fabs(sineGainDb(e3, p, 2000) - 10.0) < 0.2 && sineGainDb(e3, p, 1000) < 6.0); }
    // coupe : -12 dB sur les aigus ; gain d'entrée : -6 dB partout
    { TrackEqParams p; p.on = true; p.db[4] = -12.f; TrackEq eq; CHECK(sineGainDb(eq, p, 16000) < -10.0 && std::fabs(sineGainDb(eq, p, 200)) < 0.3); }
    { TrackEqParams p; p.on = true; p.preampDb = -6.f; TrackEq eq; CHECK(std::fabs(sineGainDb(eq, p, 500) + 6.0) < 0.1); }
    // valeurs hors bornes : ramenées aux bornes, jamais de son explosif (NaN / infini)
    { TrackEqParams p; p.on = true; for (int i = 0; i < kTeqBands; ++i) { p.db[i] = 1e6f; p.hz[i] = (i % 2) ? -5.f : 1e9f; } p.preampDb = 1e6f; TrackEq eq; std::vector<float> a(4800, 0.1f);
      for (int k = 0; k < 10; ++k) eq.process(a.data(), 480, p);
      bool finite = true; for (float v : a) finite = finite && std::isfinite(v); CHECK(finite); }
    // retour à plat sans clic : on coupe l'égaliseur en plein signal, la sortie reste continue (pas de saut > 0,1)
    { TrackEqParams p; p.on = true; p.db[0] = 12.f; p.db[1] = 8.f; TrackEq eq; std::vector<float> b(480); std::size_t t = 0; float last = 0.f, worst = 0.f;
      for (int k = 0; k < 60; ++k) {
          if (k == 30) p.on = false;
          for (std::size_t i = 0; i < b.size(); ++i, ++t) b[i] = 0.05f * (float)std::sin(2 * kPi * 100.0 * (double)t / 48000.0);
          eq.process(b.data(), b.size(), p);
          for (float v : b) { worst = std::max(worst, std::fabs(v - last)); last = v; } }
      CHECK(worst < 0.1f); }
    // premier bloc avec un gain d'entrée : pas de fondu depuis le silence (le son n'est pas avalé à l'allumage)
    { TrackEqParams p; p.on = true; p.preampDb = -6.f; TrackEq eq; std::vector<float> a(480, 0.4f); eq.process(a.data(), a.size(), p); CHECK(a[0] > 0.38f && a[0] <= 0.4f && a[479] < 0.24f && a[479] > 0.2f); }      // départ à pleine voix puis glissement doux vers -6 dB
    // fréquences hors bornes ramenées dans la plage de la bande (sinon une étagère à 1 Hz boosterait tout le médium)
    { TrackEqParams p; p.on = true; p.db[4] = 12.f; p.hz[4] = 1.f; TrackEq eq; CHECK(sineGainDb(eq, p, 1000) < 3.0); TrackEq e2; CHECK(sineGainDb(e2, p, 12000) > 10.0);
      TrackEqParams q; q.on = true; q.db[0] = 12.f; q.hz[0] = 1e9f; TrackEq e3; CHECK(sineGainDb(e3, q, 30) > 10.0); TrackEq e4; CHECK(std::fabs(sineGainDb(e4, q, 5000)) < 1.0); }
    // la formule de la courbe reste bornée même avec des réglages absurdes, et vaut 0 quand l'égaliseur est éteint
    { TrackEqParams p; p.db[0] = 12.f; p.db[2] = -12.f; CHECK(teqResponseDb(p, 48000, 100) == 0.0); p.on = true; CHECK(teqResponseDb(p, 48000, 100) > 5.0);
      TrackEqParams q; q.on = true; q.db[1] = 1e6f; q.hz[1] = 1e6f; double mx = 0; for (double f = 20; f < 20000; f *= 1.2) mx = std::max(mx, teqResponseDb(q, 48000, f)); CHECK(mx > 11.0 && mx < 12.5); }
    // on bouge un curseur pendant que le son passe : l'état des filtres est gardé, donc pas de saut (contrôle contre une perte d'état)
    { TrackEqParams p; p.on = true; p.db[0] = 6.f; TrackEq eq; std::vector<float> b(64); std::size_t t = 0; float last = 0.f, worst = 0.f;
      for (int k = 0; k < 400; ++k) {
          p.db[2] = (k % 2) ? 3.f : 3.5f; p.hz[0] = 100.f + (float)(k % 7) * 10.f;                // un réglage change à chaque petit bloc
          for (std::size_t i = 0; i < b.size(); ++i, ++t) b[i] = 0.3f * (float)std::sin(2 * kPi * 80.0 * (double)t / 48000.0);
          eq.process(b.data(), b.size(), p);
          if (k > 20) for (float v : b) { worst = std::max(worst, std::fabs(v - last)); last = v; } else last = b.back(); }
      CHECK(worst < 0.06f); }
    // valeurs de référence pour la courbe de la page (le test e2e relit les mêmes nombres) : préréglage « Boost basses » = +8, +3, 0, 0, 0
    { TrackEqParams p; p.on = true; p.db[0] = 8.f; p.db[1] = 3.f; std::printf("TEQ_REF boost %.3f %.3f %.3f %.3f %.3f\n", teqResponseDb(p, 48000, 50), teqResponseDb(p, 48000, 100), teqResponseDb(p, 48000, 250), teqResponseDb(p, 48000, 1000), teqResponseDb(p, 48000, 10000)); }
}

// Renfort du casque : booster de basses + égalisation du niveau (remplacent les « améliorations » de la sortie Windows)
static double hbGainDb(HeadBoostParams& p, double f, double amp, int secs = 2) {
    HeadBoost hb(48000.f); std::vector<float> x(48000 * secs); for (size_t i = 0; i < x.size(); ++i) x[i] = static_cast<float>(amp * std::sin(2 * kPi * f * i / 48000.0));
    for (size_t i = 0; i < x.size(); i += 480) hb.process(x.data() + i, 480, p);
    double a = 0, b = 0; for (size_t i = x.size() / 2; i < x.size(); ++i) { const double in = amp * std::sin(2 * kPi * f * i / 48000.0); a += x[i] * x[i]; b += in * in; }
    return 10.0 * std::log10(a / b);
}
static void testHeadBoost() {
    { HeadBoostParams p; p.levelOn = false; p.bassOn = true; p.bassDb = 6.f;
      CHECK(std::fabs(hbGainDb(p, 40, 0.1) - 6.0) < 1.2 && std::fabs(hbGainDb(p, 3000, 0.1)) < 0.3 && hbGainDb(p, 40, 0.1) > hbGainDb(p, 250, 0.1) + 2.0);        // graves montés, aigus intacts
      p.bassDb = 12.f; p.bassHz = 200.f; CHECK(hbGainDb(p, 60, 0.05) > 10.0); }
    { HeadBoostParams p; p.bassOn = false; p.levelOn = false; HeadBoost hb(48000.f); std::vector<float> x(480), y; for (size_t i = 0; i < x.size(); ++i) x[i] = static_cast<float>(0.3 * std::sin(i * 0.05)); y = x;
      hb.process(y.data(), y.size(), p); CHECK(y == x); }                                                                                                          // éteint : le son passe tel quel, à l'identique
    { HeadBoostParams p; p.bassOn = false; p.levelOn = true; p.levelPct = 100.f;
      const double quiet = hbGainDb(p, 1000, 0.01), loud = hbGainDb(p, 1000, 0.5);
      CHECK(quiet > 4.0 && quiet < 7.0 && loud < -2.0 && (0.0 + (loud - quiet)) < -8.0);                                                                          // les sons faibles montent, les forts descendent : l'écart se resserre
      p.levelPct = 0.f; CHECK(std::fabs(hbGainDb(p, 1000, 0.5)) < 0.2 && std::fabs(hbGainDb(p, 1000, 0.01)) < 0.2); }                                             // 0 % : aucun effet
    { HeadBoostParams p; HeadBoost hb(48000.f); std::vector<float> x(4800, 0.9f);                                                                                  // tout allumé, signal fort : pas de valeur folle
      for (int k = 0; k < 20; ++k) { hb.process(x.data(), x.size(), p); for (float v : x) CHECK(std::isfinite(v)); std::fill(x.begin(), x.end(), 0.9f); } }
    { HeadBoostParams p; p.levelOn = false; p.bassOn = true; HeadBoost hb(48000.f); std::vector<float> x(2400, 0.f); hb.process(x.data(), x.size(), p);          // silence : reste silence, aucun clic en allumant
      for (float v : x) CHECK(v == 0.f); }
    // API : /v1/master accepte les réglages du casque, borne, refuse le texte
    { MasterParams m; std::vector<api::Source> srcs; const std::string tok = "abc123";
      auto post = [&](const std::string& q) { return api::handle(req("POST /v1/master?" + q + "&token=abc123 HTTP/1.1"), srcs, tok, 0, 0, &m); };
      CHECK(m.head.bassOn.load() && m.head.levelOn.load() && m.head.bassDb.load() == 6.f && m.head.bassHz.load() == 80.f && m.head.levelPct.load() == 60.f);
      api::Response r = post("head_bass_db=99&head_bass_hz=1&head_level_pct=-5&head_bass_on=0&head_level_on=toggle");
      CHECK(r.status == 200 && m.head.bassDb.load() == 12.f && m.head.bassHz.load() == 40.f && m.head.levelPct.load() == 0.f && !m.head.bassOn.load() && !m.head.levelOn.load());
      CHECK(r.body.find("\"head_bass_on\":false") != std::string::npos && r.body.find("\"head_level_on\":false") != std::string::npos);
      CHECK(post("head_bass_db=abc").status == 400 && post("head_bass_hz=x").status == 400 && post("head_level_pct=y").status == 400 && post("head_bass_on=oui").status == 400 && post("head_level_on=2").status == 400);
      CHECK(m.head.bassDb.load() == 12.f); }                                                                                                                       // une requête refusée ne change rien
    // réglages sauvegardés : le casque revient comme il était ; un vieux fichier sans ces clés garde les valeurs par défaut (allumé)
    { MasterParams m; std::vector<api::Source> srcs; settings::Store st; m.head.bassDb = 9.f; m.head.bassHz = 80.f; m.head.levelOn = false; m.head.levelPct = 35.f;
      st.capture(srcs, &m, nullptr); CHECK(st.master.find("head_bass_db=9.000&head_bass_hz=80.000&head_level_on=0&head_level_pct=35.000") != std::string::npos);
      MasterParams n; st.applyMaster(srcs, "t", &n); CHECK(n.head.bassDb.load() == 9.f && n.head.bassHz.load() == 80.f && !n.head.levelOn.load() && n.head.levelPct.load() == 35.f && n.head.bassOn.load());
      MasterParams o; settings::Store::parse("SORIQ-REGLAGES 1\nmaster\tlimiter_on=1&limiter_ceiling_db=-1.000\n").applyMaster(srcs, "t", &o); CHECK(o.head.bassOn.load() && o.head.levelOn.load() && o.head.bassDb.load() == 6.f); }
    { // un fichier de réglages écrit par une version installée sous le premier nom de travail se lit toujours (et se réécrit sous le nouvel en-tête)
      const settings::Store leg = settings::Store::parse("KANALO-REGLAGES 1\nsrc\t1\tapp%7CSpotify.exe\tapp\t\t\thead_db=-7&stream_db=-5\t\n");
      CHECK(leg.entries.size() == 1 && leg.text().rfind("SORIQ-REGLAGES 1\n", 0) == 0); }
}

static void testApiTeq() {
    using namespace soriq;
    StripSends mic, music, jeu; FxParams micFx; TrackEqParams musTeq;
    std::vector<api::Source> srcs = {{"Micro", &mic, nullptr, &micFx}, {"Musique", &music, nullptr}, {"Jeu", &jeu, nullptr}}; srcs[1].teq = &musTeq;      // seule la musique a un égaliseur
    const std::string tok = "abc123";
    auto post = [&](const std::string& path) { return api::handle(req("POST " + path + (path.find('?') == std::string::npos ? "?" : "&") + "token=abc123 HTTP/1.1"), srcs, tok, 0, 0); };
    api::Response st = api::handle(req("GET /v1/state?token=abc123 HTTP/1.1"), srcs, tok, 0, 0);
    CHECK(st.body.find("\"teq\":{\"teq_on\":false,\"teq_preamp_db\":0.000,\"teq_b1_db\":0.000") != std::string::npos);
    CHECK(st.body.find("\"teq_b1_hz\":100.000,\"teq_b2_hz\":250.000,\"teq_b3_hz\":1000.000,\"teq_b4_hz\":4000.000,\"teq_b5_hz\":10000.000}") != std::string::npos);
    { size_t first = st.body.find("\"teq\":"); CHECK(first != std::string::npos && st.body.find("\"teq\":", first + 1) == std::string::npos); }          // une seule piste en a un
    api::Response r = post("/v1/sources/1/teq?teq_on=1&teq_b1_db=8&teq_b1_hz=90&teq_preamp_db=-3");
    CHECK(r.status == 200 && musTeq.on.load() && musTeq.db[0].load() == 8.f && musTeq.hz[0].load() == 90.f && musTeq.preampDb.load() == -3.f && r.body.find("\"teq_b1_db\":8.000") != std::string::npos);
    CHECK(post("/v1/sources/1/teq?teq_b1_db=99&teq_b3_db=-99&teq_preamp_db=50&teq_b5_hz=1").status == 200 && musTeq.db[0].load() == 12.f && musTeq.db[2].load() == -12.f && musTeq.preampDb.load() == 6.f && musTeq.hz[4].load() == 4000.f);   // hors bornes : ramené
    CHECK(post("/v1/sources/1/teq?teq_b2_hz=99999&teq_b1_hz=1").status == 200 && musTeq.hz[1].load() == 800.f && musTeq.hz[0].load() == 40.f);
    CHECK(post("/v1/sources/1/teq?teq_on=0&teq_b2_db=abc").status == 400 && musTeq.on.load() && musTeq.db[1].load() == 0.f);                 // invalide : rien ne change
    CHECK(post("/v1/sources/1/teq?teq_on=0&teq_b2_db=5&teq_b4_db=nan").status == 400 && musTeq.on.load() && musTeq.db[1].load() == 0.f);
    CHECK(post("/v1/sources/1/teq?teq_on=peut-etre").status == 400 && musTeq.on.load());
    CHECK(post("/v1/sources/1/teq?teq_on=toggle").status == 200 && !musTeq.on.load());
    CHECK(post("/v1/sources/1/teq?teq_b9_db=5").status == 200 && musTeq.db[0].load() == 12.f);                                           // nom inconnu : ignoré
    CHECK(post("/v1/sources/0/teq?teq_on=1").status == 404 && post("/v1/sources/2/teq?teq_on=1").status == 404);                          // sans égaliseur : 404
    CHECK(post("/v1/sources/7/teq?teq_on=1").status == 404 && post("/v1/sources/x/teq?teq_on=1").status == 404);
    CHECK(api::handle(req("GET /v1/sources/1/teq?token=abc123 HTTP/1.1"), srcs, tok, 0, 0).status == 405);
    CHECK(api::handle(req("POST /v1/sources/1/teq?teq_on=1 HTTP/1.1"), srcs, tok, 0, 0).status == 401);                                  // sans jeton
    CHECK(post("/v1/sources/1/fx?gate_on=1").status == 404);                                                                           // /fx et /teq ne se mélangent pas
    srcs[1].removed = [] { return true; };                                                                                              // piste retirée : plus d'égaliseur à régler
    CHECK(post("/v1/sources/1/teq?teq_on=1").status == 404 && !musTeq.on.load());
}


// ---- processus racine d'une application (v0.59) : OBS et son processus de page web, Discord et ses aides, un jeu et son lanceur
static void testAppTree() {
    using namespace soriq::apptree;
    const std::vector<std::string> bases = {"c:\\program files", "c:\\program files (x86)", "c:\\users\\mike\\appdata\\local", "c:\\users\\mike\\appdata\\local\\programs", "c:\\windows", "c:\\windows\\system32"};
    std::map<uint32_t, Proc> P;
    auto add = [&](uint32_t pid, uint32_t parent, const char* exe, const char* dir, uint64_t created) { Proc p; p.pid = pid; p.parent = parent; p.exe = exe; p.dir = dir; p.created = created; P[pid] = p; };
    const Getter get = [&](uint32_t pid) -> const Proc* { auto it = P.find(pid); return it == P.end() ? nullptr : &it->second; };
    add(1000, 0, "explorer.exe", "c:\\windows", 10);
    add(2000, 1000, "obs64.exe", "c:\\program files\\obs-studio\\bin\\64bit", 100);                      // OBS lancé depuis l'Explorateur
    add(2100, 2000, "obs-browser-page.exe", "c:\\program files\\obs-studio\\obs-plugins\\64bit", 110);    // programme différent, même dossier d'installation
    add(2200, 2100, "obs-browser-page.exe", "c:\\program files\\obs-studio\\obs-plugins\\64bit", 120);
    CHECK(appRoot(2200, get, bases) == 2000 && appRoot(2100, get, bases) == 2000 && appRoot(2000, get, bases) == 2000);   // on ne remonte pas dans l'Explorateur
    CHECK(inTree(2200, 2000, get) && inTree(2000, 2000, get) && !inTree(1000, 2000, get) && !inTree(2000, 2200, get));
    // Discord : les aides ont le même nom ; le lanceur (Update.exe) est mort : la racine est le Discord.exe le plus haut
    add(3000, 9999, "discord.exe", "c:\\users\\mike\\appdata\\local\\discord\\app-1.0.9", 200);           // parent 9999 : n'existe plus
    add(3100, 3000, "discord.exe", "c:\\users\\mike\\appdata\\local\\discord\\app-1.0.9", 210);
    add(3200, 3100, "discord.exe", "c:\\users\\mike\\appdata\\local\\discord\\app-1.0.9", 220);
    CHECK(appRoot(3200, get, bases) == 3000);
    // un parent plus récent que l'enfant : numéro réutilisé, ce n'est pas son parent
    add(3300, 3000, "discord.exe", "c:\\users\\mike\\appdata\\local\\discord\\app-1.0.9", 150);
    CHECK(appRoot(3300, get, bases) == 3300);
    // un jeu lancé par Steam : on ne remonte pas dans Steam (lanceur), mais on remonte du processus du jeu à son exécutable de lancement
    add(4000, 1000, "steam.exe", "c:\\program files (x86)\\steam", 300);
    add(4100, 4000, "jeu.exe", "c:\\program files (x86)\\steam\\steamapps\\common\\jeu", 310);
    add(4200, 4100, "jeu-win64-shipping.exe", "c:\\program files (x86)\\steam\\steamapps\\common\\jeu\\binaries\\win64", 320);
    CHECK(appRoot(4200, get, bases) == 4100 && appRoot(4100, get, bases) == 4100);
    // deux programmes qui n'ont de commun que « Program Files » : deux applis, on ne remonte pas
    add(5000, 1000, "lanceur-a.exe", "c:\\program files\\editeur a", 400);
    add(5100, 5000, "autre.exe", "c:\\program files\\editeur b", 410);
    CHECK(appRoot(5100, get, bases) == 5100);
    add(5200, 5000, "autre.exe", "c:\\jeux", 420); add(5300, 5200, "jeu.exe", "c:\\jeux", 430);          // racine d'un disque : pas un dossier d'appli
    CHECK(appRoot(5300, get, bases) == 5300);
    add(5400, 5200, "x.exe", "c:\\jeux\\truc", 440); add(5500, 5400, "y.exe", "c:\\jeux\\truc\\bin", 450);   // c:\jeux\truc : un vrai dossier d'appli
    CHECK(appRoot(5500, get, bases) == 5400);
    // processus protégé (création inconnue) ou inconnu : on s'arrête
    add(6000, 1000, "protege.exe", "", 0); add(6100, 6000, "protege.exe", "", 500);
    CHECK(appRoot(6100, get, bases) == 6100 && appRoot(7777, get, bases) == 7777);
    // boucle de parentés : pas de boucle infinie
    add(8000, 8100, "a.exe", "c:\\x\\y", 600); add(8100, 8000, "a.exe", "c:\\x\\y", 600);
    (void)appRoot(8000, get, bases);
}

// ---- ajout automatique des applications qui jouent du son (v0.17)
static std::vector<api::Candidate> cands(std::initializer_list<std::tuple<const char*, const char*, bool, bool>> l) {   // clé, nom, ajoutée, joue du son
    std::vector<api::Candidate> v; for (const auto& t : l) { api::Candidate c; c.key = std::get<0>(t); c.name = std::get<1>(t); c.added = std::get<2>(t); c.active = std::get<3>(t); v.push_back(c); } return v;
}
static void testAutoAddPolicy() {
    using namespace soriq; using autoadd::AliveApp;
    api::AutoAdd st; autoadd::Policy p; const std::vector<AliveApp> none;
    // désactivé : rien, même si l'appli joue depuis longtemps
    for (int i = 0; i < 5; ++i) CHECK(p.poll(st, cands({{"100", "Spotify.exe", false, true}}), none).empty());
    // activé : l'activité déjà comptée par les passages précédents (allumer = ajout immédiat), mais jamais au premier passage d'une appli nouvelle
    st.on = true;
    { auto a = p.poll(st, cands({{"100", "Spotify.exe", false, true}}), none); CHECK(a.size() == 1 && a[0].key == "100" && a[0].exe == "spotify.exe" && a[0].replaceKey.empty()); }
    // un « ding » de notification (un seul passage actif) n'est pas ajouté ; si ça dure, oui
    autoadd::Policy q;
    CHECK(q.poll(st, cands({{"200", "Discord.exe", false, true}}), none).empty());
    CHECK(q.poll(st, cands({{"200", "Discord.exe", false, false}}), none).empty());                       // il s'est tu : le compteur repart de zéro
    CHECK(q.poll(st, cands({{"200", "Discord.exe", false, true}}), none).empty());
    { auto a = q.poll(st, cands({{"200", "Discord.exe", false, true}}), none); CHECK(a.size() == 1 && a[0].key == "200"); }
    // déjà ajoutée (par clé) : rien ; ignorée par l'utilisateur : rien ; programme exclu (OBS) : rien ; silencieuse : rien
    autoadd::Policy r;
    for (int i = 0; i < 3; ++i) CHECK(r.poll(st, cands({{"1", "A.exe", true, true}, {"2", "Muet.exe", false, false}, {"3", "obs64.exe", false, true}, {"4", "audiodg.exe", false, true}}), none).empty());
    st.ignored.insert("jeu.exe");
    for (int i = 0; i < 3; ++i) CHECK(r.poll(st, cands({{"5", "JEU.EXE", false, true}}), none).empty());      // majuscules : même programme
    st.ignored.clear();
    { auto a = r.poll(st, cands({{"5", "JEU.EXE", false, true}}), none); CHECK(a.size() == 1 && a[0].exe == "jeu.exe"); }   // « Réautoriser » : l'appli joue depuis longtemps, ajout immédiat
    // « retirée à la main » ne vaut que pour cette vie du programme : fermé (plus aucune session audio) assez longtemps, il est oublié et revient quand il rejoue
    {
        api::AutoAdd s2; s2.on = true; s2.ignored.insert("spotify.exe"); s2.ignored.insert("discord.exe"); autoadd::Policy z;
        for (int i = 0; i < 8; ++i) { auto a = z.poll(s2, cands({{"5", "Spotify.exe", false, false}, {"6", "Autre.exe", true, false}}), none); CHECK(a.empty()); }   // Spotify ouvert mais en pause : toujours ignoré
        CHECK(s2.ignored.count("spotify.exe") == 1 && s2.ignored.count("discord.exe") == 0);                          // Discord fermé depuis 8 passages : oublié
        for (int i = 0; i < autoadd::Policy::kForget - 1; ++i) z.poll(s2, cands({{"6", "Autre.exe", true, false}}), none);
        CHECK(s2.ignored.count("spotify.exe") == 1);                                                                  // pas encore assez longtemps absent
        z.poll(s2, cands({{"6", "Autre.exe", true, false}}), none); CHECK(s2.ignored.empty());                         // absent kForget passages de suite : oublié
        z.poll(s2, cands({{"77", "Spotify.exe", false, true}}), none);
        { auto a = z.poll(s2, cands({{"77", "Spotify.exe", false, true}}), none); CHECK(a.size() == 1 && a[0].key == "77"); }   // relancé et il joue : ajouté tout seul
        // une absence interrompue repart de zéro (appli qui disparaît un instant de la liste)
        api::AutoAdd s3; s3.on = true; s3.ignored.insert("x.exe"); autoadd::Policy y;
        for (int k = 0; k < 3; ++k) { for (int i = 0; i < autoadd::Policy::kForget - 1; ++i) y.poll(s3, cands({}), none); y.poll(s3, cands({{"1", "X.exe", false, false}}), none); }
        CHECK(s3.ignored.count("x.exe") == 1);
        // la console est prévenue une seule fois qu'une appli qui joue est ignorée
        api::AutoAdd s4; s4.on = true; s4.ignored.insert("jeu.exe"); autoadd::Policy w;
        for (int i = 0; i < 4; ++i) w.poll(s4, cands({{"5", "Jeu.exe", false, true}}), none);
        { auto n = w.takeNotices(); CHECK(n.size() == 1 && n[0] == "jeu.exe"); CHECK(w.takeNotices().empty()); }
    }
    // une seule application par passage, dans l'ordre de la liste
    autoadd::Policy t;
    t.poll(st, cands({{"1", "A.exe", false, true}, {"2", "B.exe", false, true}}), none);
    { auto a = t.poll(st, cands({{"1", "A.exe", false, true}, {"2", "B.exe", false, true}}), none); CHECK(a.size() == 1 && a[0].key == "1"); }
    { auto a = t.poll(st, cands({{"1", "A.exe", true, true}, {"2", "B.exe", false, true}}), none); CHECK(a.size() == 1 && a[0].key == "2"); }
    // même programme déjà présent et vivant (deuxième processus Chrome) : pas de doublon ; programme arrêté puis relancé : on remplace l'ancienne source morte
    autoadd::Policy u;
    u.poll(st, cands({{"9", "chrome.exe", false, true}}), none);
    CHECK(u.poll(st, cands({{"9", "chrome.exe", false, true}}), {AliveApp{"7", "chrome.exe", true}}).empty());
    { auto a = u.poll(st, cands({{"9", "chrome.exe", false, true}}), {AliveApp{"7", "chrome.exe", false}}); CHECK(a.size() == 1 && a[0].key == "9" && a[0].replaceKey == "7"); }
    // échec d'ajout : on attend, puis on réessaie
    autoadd::Policy f;
    f.poll(st, cands({{"8", "Jeu2.exe", false, true}}), none);
    CHECK(f.poll(st, cands({{"8", "Jeu2.exe", false, true}}), none).size() == 1); f.failed("8");
    for (int i = 0; i < (int)autoadd::Policy::kCooldown - 1; ++i) CHECK(f.poll(st, cands({{"8", "Jeu2.exe", false, true}}), none).empty());
    CHECK(f.poll(st, cands({{"8", "Jeu2.exe", false, true}}), none).size() == 1);                       // le temps d'attente est fini
    // limite par lancement : au-delà, plus rien et l'état le dit ; l'éteindre puis le rallumer l'efface
    autoadd::Policy g; st.limit = false;
    for (size_t i = 0; i < autoadd::Policy::kMaxPerRun; ++i) g.added();
    g.poll(st, cands({{"8", "Jeu2.exe", false, true}}), none);
    CHECK(g.poll(st, cands({{"8", "Jeu2.exe", false, true}}), none).empty() && st.limit);
    // activité suivie même éteint : pas d'ajout au premier passage après l'allumage si l'appli vient de commencer
    api::AutoAdd off; autoadd::Policy h;
    h.poll(off, cands({{"1", "X.exe", false, true}}), none); off.on = true;
    CHECK(h.poll(off, cands({{"1", "X.exe", false, true}}), none).size() == 1);
    autoadd::Policy h2; h2.poll(off, cands({{"1", "X.exe", false, false}}), none);
    CHECK(h2.poll(off, cands({{"1", "X.exe", false, true}}), none).empty());
}

static void testApiAutoAdd() {
    using namespace soriq;
    const std::string tok = "abc123", T = "X-Soriq-Token: abc123\r\n";
    StripSends mic, app; std::atomic<bool> gone{false};
    std::vector<api::Source> srcs = {{"Micro", &mic, nullptr}};
    api::AutoAdd aa; api::Directory dir; dir.autoAdd = &aa;
    dir.apps = [] { return std::vector<api::Candidate>{{"1234", "Spotify.exe", false, true}}; };
    dir.add = [&](const std::string& kind, const std::string&, const std::string&) -> std::string { api::Source s{"Spotify.exe", &app, nullptr, nullptr, nullptr, kind, true, [&] { return gone.load(); }}; srcs.push_back(s); return ""; };
    dir.remove = [&](size_t) -> std::string { gone = true; return ""; };
    auto call = [&](const std::string& line, bool useDir = true, bool withToken = true) { return api::handle(req(line, withToken ? T : ""), srcs, tok, 0, 0, nullptr, nullptr, nullptr, useDir ? &dir : nullptr); };
    CHECK(call("GET /v1/auto_add HTTP/1.1", false).status == 404);                                   // pas d'annuaire : indisponible
    CHECK(call("GET /v1/auto_add HTTP/1.1", true, false).status == 401);
    CHECK(call("POST /v1/auto_add?on=1 HTTP/1.1", true, false).status == 401 && !aa.on);
    { api::Response r = call("GET /v1/auto_add HTTP/1.1"); CHECK(r.status == 200 && r.body == "{\"on\":false,\"limit\":false,\"ignored\":[]}"); }
    CHECK(call("GET /v1/state HTTP/1.1").body.find("\"auto_add\":{\"on\":false,\"limit\":false,\"ignored\":[]}") != std::string::npos);
    CHECK(call("GET /v1/state HTTP/1.1", false).body.find("auto_add") == std::string::npos);        // moteur sans cette fonction : le champ n'existe pas
    CHECK(call("POST /v1/auto_add?on=peut-etre HTTP/1.1").status == 400 && !aa.on);
    CHECK(call("POST /v1/auto_add?on=1 HTTP/1.1").status == 200 && aa.on);
    CHECK(call("POST /v1/auto_add?on=toggle HTTP/1.1").status == 200 && !aa.on);
    CHECK(call("POST /v1/auto_add?on=true HTTP/1.1").status == 200 && aa.on);
    CHECK(call("GET /v1/auto_add?on=0 HTTP/1.1").status == 200 && aa.on);                            // GET ne change rien
    CHECK(call("DELETE /v1/auto_add HTTP/1.1").status == 405);
    // retirer une appli à la main : ajoutée à la liste des ignorés (minuscules) ; ni micro ni périphérique
    CHECK(call("POST /v1/sources/add?kind=app&key=1234 HTTP/1.1").status == 200 && srcs.size() == 2);
    CHECK(call("POST /v1/sources/1/remove HTTP/1.1").status == 200 && aa.ignored == std::set<std::string>{"spotify.exe"});
    CHECK(call("GET /v1/auto_add HTTP/1.1").body.find("\"ignored\":[\"spotify.exe\"]") != std::string::npos);
    // la rajouter toi-même la sort de la liste
    gone = false; srcs.pop_back();
    CHECK(call("POST /v1/sources/add?kind=app&key=1234 HTTP/1.1").status == 200 && aa.ignored.empty());
    // « oublier » : tout est vérifié avant de changer
    aa.ignored = {"a.exe", "b.exe"};
    CHECK(call("POST /v1/auto_add?on=0&forget=inconnu.exe HTTP/1.1").status == 404 && aa.on && aa.ignored.size() == 2);   // invalide : rien ne change, pas même « on »
    CHECK(call("POST /v1/auto_add?forget=A.EXE HTTP/1.1").status == 200 && aa.ignored == std::set<std::string>{"b.exe"});
    CHECK(call("POST /v1/auto_add?forget=all&on=0 HTTP/1.1").status == 200 && aa.ignored.empty() && !aa.on);
    aa.on = true; aa.limit = true;
    CHECK(call("POST /v1/auto_add?on=0 HTTP/1.1").status == 200 && !aa.limit);                        // éteint : la limite est oubliée
    // la liste des ignorés a une taille maximale
    aa.ignored.clear(); for (size_t i = 0; i < api::AutoAdd::kMaxIgnored; ++i) aa.ignored.insert("p" + std::to_string(i) + ".exe");
    gone = false; srcs.pop_back(); CHECK(call("POST /v1/sources/add?kind=app&key=1234 HTTP/1.1").status == 200);
    CHECK(call("POST /v1/sources/1/remove HTTP/1.1").status == 200 && aa.ignored.size() == api::AutoAdd::kMaxIgnored);
}

// mémoire des pistes : « revenir là où on s'est arrêté »
static void testOpenTracks() {
    using namespace soriq;
    settings::Store st;
    st.open = {"app|Spotify.exe", "app|Discord.exe"};
    st.beginWaiting();
    CHECK(st.waitingNames().size() == 2);
    CHECK(st.hasWaiting("spotify.EXE") && !st.hasWaiting("obs64.exe"));
    CHECK(st.resolve("SPOTIFY.exe") && !st.hasWaiting("spotify.exe") && st.waitingNames().size() == 1);
    CHECK(!st.resolve("spotify.exe"));
    const std::string t = st.text();
    CHECK(t.find("open\tapp%7CSpotify.exe\n") != std::string::npos && t.find("open\tapp%7CDiscord.exe\n") != std::string::npos);
    settings::Store back = settings::Store::parse(t);
    CHECK(back.open.size() == 2);
    back.beginWaiting(); CHECK(back.waitingNames().size() == 2);
    CHECK(back.forgetByName("discord.exe") && back.waitingNames().size() == 1 && !back.open.count("app|Discord.exe") && back.open.count("app|Spotify.exe"));
    CHECK(!back.forgetByName("discord.exe"));
    // lignes abîmées ignorées : pas un « app| », vide, avec tabulation, trop longue
    settings::Store bad = settings::Store::parse("SORIQ-REGLAGES 1\nopen\napp%7C\nopen\tpas-une-appli\nopen\tapp%7C\nopen\tdevice%7Cx\nopen\tapp%7CA.exe\n");
    CHECK(bad.open.size() == 1 && bad.open.count("app|A.exe"));
    // ancien fichier sans lignes open : on reprend les applications actives
    settings::Store old; settings::Entry e; e.kind = "app"; e.key = "app|Old.exe"; e.active = true; old.entries.push_back(e);
    settings::Entry d; d.kind = "device"; d.key = "device|x"; d.active = true; old.entries.push_back(d);
    old.beginWaiting(); CHECK(old.waitingNames().size() == 1 && old.hasWaiting("old.exe"));
    // API : liste et oubli
    api::Directory dir; dir.waitingApps = [&] { return old.waitingNames(); }; dir.forgetWaiting = [&](const std::string& x) { return old.forgetByName(x); };
    std::vector<api::Source> none; const std::string tok = "abc123";
    auto call = [&](const std::string& q) { return api::handle(req("POST /v1/waiting/forget" + q + " HTTP/1.1", "X-Soriq-Token: abc123\r\n"), none, tok, 0, 0, nullptr, nullptr, nullptr, &dir); };
    CHECK(call("?name=nope.exe").status == 404);
    CHECK(call("?name=").status == 400);
    auto r = call("?name=OLD.exe");
    CHECK(r.status == 200 && r.body == "{\"waiting\":[]}");
}
static void testSettingsAuto() {
    using namespace soriq;
    settings::Store st; api::AutoAdd a; a.on = true; a.ignored = {"jeu.exe", "mon prog.exe"};
    st.captureAuto(a);
    const std::string t = st.text();
    CHECK(t.find("\nauto\t1\n") != std::string::npos && t.find("\nautoignore\tjeu.exe\n") != std::string::npos && t.find("autoignore\tmon%20prog.exe\n") != std::string::npos);
    settings::Store back = settings::Store::parse(t); api::AutoAdd b; back.applyAuto(b);
    CHECK(b.on && b.ignored == a.ignored && back.text() == t);
    // éteint : pas de ligne « auto » ; ancien fichier sans ces lignes : éteint, rien d'ignoré
    a.on = false; settings::Store s2; s2.captureAuto(a); CHECK(s2.text().find("\nauto\t") == std::string::npos);
    settings::Store old = settings::Store::parse("SORIQ-REGLAGES 1\nmaster\tlimiter_on=1&limiter_ceiling_db=-1.000\n"); api::AutoAdd c; c.on = true; c.ignored = {"x.exe"}; old.applyAuto(c);
    CHECK(!c.on && c.ignored.empty());
    // fichier abîmé ou hostile : lignes ignorées, aucune erreur
    std::string bad = "SORIQ-REGLAGES 1\nauto\t2\nauto\nautoignore\nautoignore\t\nautoignore\tMajuscule.exe\nautoignore\ta\tb\nautoignore\t%00x\nautoignore\tok.exe\n";
    settings::Store hb = settings::Store::parse(bad); api::AutoAdd d; hb.applyAuto(d);
    CHECK(!d.on && d.ignored == std::set<std::string>{"ok.exe"});
    std::string many = "SORIQ-REGLAGES 1\n"; for (int i = 0; i < 500; ++i) many += "autoignore\tp" + std::to_string(i) + ".exe\n";
    CHECK(settings::Store::parse(many).autoIgnored.size() == api::AutoAdd::kMaxIgnored);
}

static void testFeedbackGuard() {
    // le bout « sortie » du câble où part le stream est refusé, dans toutes les écritures usuelles
    // le nom côté OBS pour récupérer le stream
    CHECK(cableOtherEnd("CABLE Input (VB-Audio Virtual Cable)") == "CABLE Output (VB-Audio Virtual Cable)");
    CHECK(cableOtherEnd("CABLE In 16ch (VB-Audio Virtual Cable)") == "CABLE Output (VB-Audio Virtual Cable)");
    CHECK(cableOtherEnd("CABLE-A Input (VB-Audio Cable A)") == "CABLE-A Output (VB-Audio Cable A)");
    CHECK(cableOtherEnd("VoiceMeeter Input (VB-Audio VoiceMeeter VAIO)") == "VoiceMeeter Output (VB-Audio VoiceMeeter VAIO)");
    CHECK(cableOtherEnd("Haut-parleurs (Realtek Audio)") == "");
    CHECK(cableOtherEnd("CABLE Output (VB-Audio Virtual Cable)") == "");
    CHECK(cableOtherEnd("") == "");
    CHECK(cableOtherEnd("Interne (Intel)") == "");     // « Interne » n'est pas le mot « In »
    CHECK(isStreamLoopback(cableOtherEnd("CABLE Input (VB-Audio Virtual Cable)").empty() ? "x" : "CABLE Input (VB-Audio Virtual Cable)", cableOtherEnd("CABLE Input (VB-Audio Virtual Cable)")));   // cohérent avec la garde
    CHECK(isStreamLoopback("CABLE Input (VB-Audio Virtual Cable)", "CABLE Output (VB-Audio Virtual Cable)"));
    CHECK(isStreamLoopback("CABLE In 16ch (VB-Audio Virtual Cable)", "CABLE Output (VB-Audio Virtual Cable)"));
    CHECK(isStreamLoopback("VoiceMeeter Input (VB-Audio VoiceMeeter VAIO)", "VoiceMeeter Output (VB-Audio VoiceMeeter VAIO)"));
    CHECK(isStreamLoopback("CABLE-A Input (VB-Audio Cable A)", "CABLE-A Output (VB-Audio Cable A)"));
    // pas de faux positif : un autre câble, un micro, le même bout, ou aucun nom commun
    CHECK(!isStreamLoopback("CABLE Input (VB-Audio Virtual Cable)", "CABLE-A Output (VB-Audio Cable A)"));
    CHECK(!isStreamLoopback("CABLE Input (VB-Audio Virtual Cable)", "Microphone (fifine SC3)"));
    CHECK(!isStreamLoopback("CABLE Input (VB-Audio Virtual Cable)", "CABLE Input (VB-Audio Virtual Cable)"));
    CHECK(!isStreamLoopback("Casque (Realtek Audio)", "CABLE Output (VB-Audio Virtual Cable)"));
    CHECK(!isStreamLoopback("CABLE Input (VB-Audio Virtual Cable)", "CABLE Output (Autre pilote)"));            // même nom, pilotes différents
    CHECK(!isStreamLoopback("CABLE Input (VB-Audio Virtual Cable)", "CABLE-A Output (VB-Audio Virtual Cable)"));   // même pilote, câbles différents
    CHECK(!isStreamLoopback("", ""));
    CHECK(!isStreamLoopback("CABLE Input", "CABLE Output"));                                   // sans nom de pilote : on ne devine pas
    CHECK(!isStreamLoopback("Line Out (Realtek)", "Line In (Realtek)"));                       // prise matérielle : sortie et entrée sont deux prises, pas un câble virtuel
}


// ───── santé des fils audio (core/audio_health.hpp) et dénormalisés (core/rt_thread.hpp) ─────
static void testHealth() {
    health::Bus b; const double P = 3.0;                       // période 3 ms
    double tb = 100.0, t = tb;                                 // tb = début du cycle, t = temps courant dans le cycle
    auto cycle = [&](double spacingMs, double pullMs, double vstMs, double limMs) {   // un cycle qui commence spacingMs après le début du précédent
        tb += spacingMs * 1e-3; t = tb; b.begin(t, P);
        t += pullMs * 1e-3; b.mark(health::kPull, t);
        t += vstMs * 1e-3;  b.mark(health::kVst, t);
        t += limMs * 1e-3;  b.mark(health::kLimiter, t);
        b.end(t);
    };
    for (int i = 0; i < 100; ++i) cycle(3.0, 0.1, 0.3, 0.05);   // régime normal : 0,45 ms par cycle
    health::Bus::Snap s = b.snap();
    CHECK(s.cycles == 100 && s.slow == 0 && s.over == 0 && s.late == 0);
    CHECK(std::fabs(s.periodMs - 3.0) < 1e-9);
    CHECK(s.computeMaxMs > 0.4 && s.computeMaxMs < 0.5);
    CHECK(s.lastOverStage == -1);

    cycle(3.0, 0.1, 2.0, 0.05);                                   // 2,15 ms > moitié de 3 ms : lent, mais pas coupé
    s = b.snap(); CHECK(s.slow == 1 && s.over == 0);

    cycle(3.0, 0.1, 3.5, 0.05);                                   // 3,65 ms > 3 ms : coupure certaine, coupable = plugins VST3
    s = b.snap(); CHECK(s.over == 1 && s.lastOverStage == health::kVst && std::fabs(s.lastOverMs - 3.65) < 0.01);

    cycle(9.0, 0.1, 0.1, 0.05);                                   // réveillé 9 ms après le précédent (3 attendus) : réveil en retard
    s = b.snap(); CHECK(s.late == 1);
    cycle(4.4, 0.1, 0.1, 0.05);                                   // 4,4 ms : sous 1,5 période, toléré
    s = b.snap(); CHECK(s.late == 1);
    cycle(2000.0, 0.1, 0.1, 0.05);                                // 2 s de silence : le moteur dormait, pas compté comme retard
    s = b.snap(); CHECK(s.late == 1);

    // fenêtre « récente » : visible après roll(), puis oubliée après 10 secondes sans nouvel à-coup
    b.roll(); s = b.snap();
    CHECK(s.computeRecentMs > 3.6 && s.worstStage == health::kVst && s.stageRecentMs[health::kVst] > 3.4 && s.gapRecentMs > 8.9);
    for (int i = 0; i < health::Bus::kWindow; ++i) { cycle(3.0, 0.1, 0.1, 0.05); b.roll(); }
    s = b.snap(); CHECK(s.computeRecentMs < 0.5 && s.stageRecentMs[health::kVst] < 0.2);
    CHECK(s.computeMaxMs > 3.6 && s.over == 1);                  // le maximum depuis le départ, lui, reste

    // un cycle abandonné (sortie par `continue`) ne fausse rien : le prochain begin() repart de zéro
    tb += 0.003; b.begin(tb, P); tb += 0.003; b.begin(tb, P); b.mark(health::kPull, tb + 0.0001); b.end(tb + 0.0001);
    s = b.snap(); CHECK(s.over == 1);
    // end() sans begin() est sans effet
    const unsigned long before = b.snap().cycles; b.end(tb + 1.0); CHECK(b.snap().cycles == before);

    b.resetCounters(); s = b.snap(); CHECK(s.cycles == 0 && s.over == 0 && s.late == 0 && s.computeMaxMs == 0);
    // noms stables (utilisés par la page)
    CHECK(std::string(health::stageId(health::kVst)) == "vst" && std::string(health::stageId(99)) == "?");
    for (int i = 0; i < health::kStageCount; ++i) CHECK(std::string(health::stageLabel(i)) != "?");
}

static void testHealthLead() {
    health::Bus b; health::Bus::Snap s = b.snap(); CHECK(!s.hasLead && s.underruns == 0);
    b.noteLead(2.9); b.noteLead(1.5); s = b.snap();
    CHECK(s.hasLead && s.underruns == 0 && std::fabs(s.leadMinMs - 1.5) < 1e-3);
    b.noteLead(-0.3); s = b.snap(); CHECK(s.underruns == 0);                       // imprécision de lecture de l'horloge de la carte : toléré
    b.noteLead(-2.0); s = b.snap();
    CHECK(s.underruns == 1 && std::fabs(s.worstDeficitMs - 2.0) < 1e-3 && std::fabs(s.leadMinMs + 2.0) < 1e-3);
    b.roll(); s = b.snap(); CHECK(std::fabs(s.leadRecentMs + 2.0) < 1e-3);
    for (int i = 0; i < health::Bus::kWindow; ++i) { b.noteLead(2.8); b.roll(); }
    s = b.snap(); CHECK(std::fabs(s.leadRecentMs - 2.8) < 1e-3 && std::fabs(s.leadMinMs + 2.0) < 1e-3);   // le trou sort de la fenêtre « récent », pas du minimum depuis le départ
    b.resetCounters(); s = b.snap(); CHECK(s.underruns == 0 && s.leadMinMs == 0 && s.worstDeficitMs == 0);

    // histogramme des réveils en retard (période 3 ms) : 1,5 < ratio <= 2,5 / 4 / 8 / au-delà
    health::Bus h; double tb = 10.0; auto at = [&](double spacingMs) { tb += spacingMs * 1e-3; h.begin(tb, 3.0); h.end(tb + 0.0001); };
    at(3.0); at(4.0); at(4.6); at(6.0); at(9.0); at(15.0); at(30.0); at(3.0);
    s = h.snap();
    CHECK(s.late == 5 && s.lateHist[0] == 2 && s.lateHist[1] == 1 && s.lateHist[2] == 1 && s.lateHist[3] == 1);
}

static void testFlushDenormals() {
#if defined(__SSE__) || defined(__x86_64__)
    volatile float den = 1e-39f, a = 1e-30f, b = 1e-9f;           // den est dénormalisé (plus petit que 1,17e-38) ; a * b = 1e-39 aussi : un RÉSULTAT dénormalisé
    auto bitsOf = [](float v) { uint32_t u; std::memcpy(&u, &v, 4); return u; };   // lecture des bits : une comparaison, elle, traite déjà un dénormalisé comme zéro quand DAZ est actif
    CHECK(den > 0.f);                                             // sans réglage : une entrée dénormalisée existe...
    CHECK(bitsOf(a * b) != 0);                                    // ... et un résultat dénormalisé aussi
    CHECK(flushDenormalsToZero());
    CHECK(!(den > 0.f));                                          // DAZ : une entrée dénormalisée compte comme zéro
    CHECK(bitsOf(a * b) == 0);                                    // FTZ : un résultat dénormalisé devient exactement zéro
    volatile float normal = 1e-30f; CHECK(normal * 1.f > 0.f);    // les nombres normaux ne sont pas touchés
#endif
}


// Redémarrage de l'audio : le consommateur s'arrête (flux fermés puis rouverts) puis repart. Remise en phase = file vidée, compteurs recalés, pas de retard qui reste.
struct ResyncResult { double maxLeft, minLeft; unsigned long under, catchups, over; double startedAfterMs; };
static ResyncResult runResync(bool producerRestarts, double pauseMs, double target, double P) {
    const double sr = 48000.0; const int N = (int)P;
    RingBuffer rb(1 << 14); ProducerClock clk(sr, N); DriftReader rd(rb, clk, target, sr);
    const double dt = N / sr; std::vector<float> in(N, 0.1f), out(N);
    { std::vector<float> z((std::size_t)target + N + 40, 0.f); rb.write(z.data(), z.size()); clk.onBlock(-dt, (double)z.size()); }
    const double tPause = 10.0, tBack = tPause + pauseMs * 1e-3, tEnd = tBack + 30.0;
    ResyncResult r{0, 1e300, 0, 0, 0, -1}; bool resynced = false, started = true;
    for (double t = 0; t < tEnd; t += dt) {
        const bool producerDown = producerRestarts && t >= tPause && t < tBack;           // le flux de capture est fermé puis rouvert
        if (!producerDown) { const std::size_t w = rb.write(in.data(), N); if (w < (std::size_t)N && t > tBack + 2 * dt) ++r.over; clk.onBlock(t, N); }
        if (t >= tPause && t < tBack) continue;                                           // fils audio garés
        if (!resynced && t >= tBack) {                                                  // reprise : ce que fait le moteur pendant que tout est garé
            if (producerRestarts) clk.reset();
            rd.resync(t); resynced = true; started = false;
        }
        if (!started) { if (rb.available() < (std::size_t)(N + target + 40)) continue; started = true; r.startedAfterMs = (t - tBack) * 1000.0; }
        rd.read(out.data(), N, t + dt * 0.5);
        if (t > tBack + 1.0) { r.maxLeft = std::max(r.maxLeft, (double)rb.available()); r.minLeft = std::min(r.minLeft, (double)rb.available()); }
    }
    r.under = rd.stats().underruns; r.catchups = rd.stats().catchups;
    return r;
}

static void testRestartResync() {
    for (bool prodRestarts : {false, true}) for (double pauseMs : {300.0, 1500.0}) for (double P : {144.0, 480.0}) for (double target : {0.0, 480.0}) {
        const ResyncResult r = runResync(prodRestarts, pauseMs, target, P);
        std::printf("pause %4.0f ms, producteur %s, bloc %3.0f, cible %3.0f : file %5.0f à %5.0f, underruns=%lu, rattrapages=%lu, perdues=%lu, reprise après %.1f ms\n",
                    pauseMs, prodRestarts ? "rouvert " : "continue", P, target, r.minLeft, r.maxLeft, r.under, r.catchups, r.over, r.startedAfterMs);
        CHECK(r.startedAfterMs >= 0 && r.startedAfterMs < 100);           // l'audio revient vite (le temps de remplir une cible)
        CHECK(r.under == 0);                                              // rien à sec une fois reparti
        CHECK(r.catchups == 0);                                           // pas de rattrapage : la file ne contient aucun vieux retard
        CHECK(r.over == 0);                                               // aucune image perdue côté capture
        CHECK(r.maxLeft < target + 3 * P + 0.030 * 48000);                // pas de retard qui reste après la pause
        CHECK(r.minLeft >= 1.0);
    }
    // sans remise en phase (ancien comportement si on se contentait de se garer) : la file déborde pendant la pause et le retard reste
    {
        const double sr = 48000.0, P = 480, target = 480; const int N = (int)P;
        RingBuffer rb(1 << 14); ProducerClock clk(sr, N); DriftReader rd(rb, clk, target, sr, 8.0, 1000.0, 0.0);   // sans rattrapage non plus
        const double dt = N / sr; std::vector<float> in(N, 0.1f), out(N);
        { std::vector<float> z((std::size_t)target + N + 40, 0.f); rb.write(z.data(), z.size()); clk.onBlock(-dt, (double)z.size()); }
        double maxLeft = 0; for (double t = 0; t < 40.0; t += dt) { rb.write(in.data(), N); clk.onBlock(t, N); if (t >= 10.0 && t < 11.5) continue; rd.read(out.data(), N, t + dt * 0.5); if (t > 12.5) maxLeft = std::max(maxLeft, (double)rb.available()); }
        CHECK(maxLeft > 5000);                                            // la panne que la remise en phase évite est bien reproduite
    }
    // ProducerClock::reset : repart de zéro comme un horloge neuve
    { ProducerClock a(48000.0, 480), b(48000.0, 480); for (int i = 0; i < 50; ++i) a.onBlock(i * 0.01, 480); a.reset(); for (int i = 0; i < 20; ++i) { a.onBlock(5.0 + i * 0.01, 480); b.onBlock(5.0 + i * 0.01, 480); } CHECK(std::fabs(a.producedAt(5.2) - b.producedAt(5.2)) < 1e-9); }
    // Bus::forgetPrev : l'écart dû à une pause voulue n'est pas compté comme un réveil en retard
    { health::Bus b; b.begin(1.0, 3.0); b.end(1.001); b.begin(1.004, 3.0); b.end(1.005); b.forgetPrev(); b.begin(1.100, 3.0); b.end(1.101); CHECK(b.snap().late == 0); health::Bus c; c.begin(1.0, 3.0); c.end(1.001); c.begin(1.100, 3.0); c.end(1.101); CHECK(c.snap().late == 1); }
}

static void testAudioGate() {
    AudioGate g; std::atomic<bool> stop{false}; std::atomic<int> cycles[3] = {}; std::atomic<int> resets[3] = {}; std::atomic<bool> inCycle[3] = {};
    std::vector<std::thread> th;
    for (int i = 0; i < 3; ++i) th.emplace_back([&, i] { while (!stop) { if (g.checkpoint(stop)) ++resets[i]; inCycle[i] = true; ++cycles[i]; std::this_thread::sleep_for(std::chrono::milliseconds(1)); inCycle[i] = false; } });
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    CHECK(!g.paused() && g.parked() == 0);
    CHECK(g.pause(3, 2000, stop));                                        // les 3 fils se garent
    CHECK(g.parked() == 3);
    int before[3]; for (int i = 0; i < 3; ++i) before[i] = cycles[i];
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    for (int i = 0; i < 3; ++i) { CHECK(cycles[i] == before[i]); CHECK(!inCycle[i]); }   // aucun cycle pendant la pause, aucun fil au milieu d'un cycle
    g.resume();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    for (int i = 0; i < 3; ++i) { CHECK(cycles[i] > before[i]); CHECK(resets[i] == 1); }   // chacun repart et sait qu'il y a eu une pause
    CHECK(g.pause(3, 2000, stop)); g.resume();                            // deuxième pause juste après la première
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    for (int i = 0; i < 3; ++i) CHECK(resets[i] == 2);
    CHECK(!g.pause(4, 100, stop));                                        // un fil qui ne répond pas : délai dépassé, pause levée, les autres repartent
    CHECK(!g.paused());
    int c0[3]; for (int i = 0; i < 3; ++i) c0[i] = cycles[i];
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    for (int i = 0; i < 3; ++i) CHECK(cycles[i] > c0[i]);
    CHECK(g.pause(3, 2000, stop));                                        // arrêt du moteur pendant une pause : les fils sortent quand même
    stop = true; for (auto& t : th) t.join();
    g.resume();
}

static void testIni() {
    using namespace soriq::ini;
    const std::string txt = "\xEF\xBB\xBF# commentaire\r\nmicro = fifine SC3 \r\n; autre\r\nCasque=Haut-parleurs (Realtek)\r\nsource=Spotify\r\nsource=Discord\r\nvide=\r\nsans egal\r\nport=17901\r\nsons=C:\\Users\\toi\\Sons = a\r\n";
    const Ini i = parse(txt);
    CHECK(i.exists);
    CHECK(i.first("micro") == "fifine SC3");                  // BOM retiré, espaces et fin de ligne Windows ignorés
    CHECK(i.first("casque") == "Haut-parleurs (Realtek)");    // clé insensible à la casse
    CHECK(i.kv.at("source").size() == 2 && i.kv.at("source")[1] == "Discord");
    CHECK(i.first("vide").empty() && i.first("sans egal").empty() && i.first("stream").empty());
    CHECK(std::atoi(i.first("port").c_str()) == 17901);
    CHECK(i.first("sons") == "C:\\Users\\toi\\Sons = a");        // seul le premier « = » sépare
    CHECK(!Ini().exists && parse("").kv.empty());
    {   // setKey : remplace sans toucher au reste, ajoute si absent, garde les fins de ligne Windows
        const std::string a = "# note\r\nmicro=fifine\r\n# casque=ancien\r\ncasque=A\r\nport=1\r\n";
        const std::string b = setKey(a, "casque", "Haut-parleurs (X)");
        CHECK(b == "# note\r\nmicro=fifine\r\n# casque=ancien\r\ncasque=Haut-parleurs (X)\r\nport=1\r\n");
        const std::string c = setKey(a, "ouvrir_fenetre", "0");
        CHECK(c == a + "ouvrir_fenetre=0\r\n");
        CHECK(setKey("micro=a", "micro", "b") == "micro=b");
        CHECK(setKey("", "port", "17900") == "port=17900\n");
        CHECK(parse(setKey(a, "stream", "CABLE In")).first("stream") == "CABLE In");
        CHECK(setKey("\xEF\xBB\xBFmicro=a\r\n", "micro", "b") == "\xEF\xBB\xBFmicro=b\r\n");   // BOM : la première clé est bien remplacée, pas dupliquée
    }
}

static void testDucker() {
    using namespace soriq;
    Ducker d; d.init(48000.f);
    std::vector<float> g(48000), voice(48000, 0.f), loud(48000, 0.2f);                       // 0,2 = -14 dBFS
    d.process(voice.data(), g.data(), 48000, true, -35.f, 12.f, 600.f);                      // silence : rien ne baisse
    CHECK(g.front() == 1.f && g.back() == 1.f && !d.talking());
    d.process(loud.data(), g.data(), 4800, true, -35.f, 12.f, 600.f);                        // tu parles : -12 dB en 0,1 s
    CHECK(d.talking() && std::fabs(g[4799] - Ducker::lowGain(12.f)) < 0.04f && g[0] > 0.99f);
    d.process(voice.data(), g.data(), 9600, true, -35.f, 12.f, 600.f);                       // 0,2 s de silence entre deux mots : on reste baissé
    CHECK(g[9599] < 0.3f);
    d.process(voice.data(), g.data(), 48000, true, -35.f, 12.f, 600.f);                      // puis ça remonte jusqu'à 1
    CHECK(g[47999] > 0.97f && !d.talking()); d.process(voice.data(), g.data(), 48000, true, -35.f, 12.f, 600.f); CHECK(g[47999] == 1.f);
    d.process(loud.data(), g.data(), 4800, false, -35.f, 12.f, 600.f);                       // éteint ou micro coupé : ne baisse pas
    CHECK(g[4799] == 1.f);
    std::vector<float> noise(4800, 0.005f);                                                  // bruit sous le seuil (-46 dB)
    d.process(noise.data(), g.data(), 4800, true, -35.f, 12.f, 600.f); CHECK(g[4799] == 1.f);
    Ducker f; f.init(48000.f); f.follow(0.25f, g.data(), 9600, 600.f); CHECK(std::fabs(g[9599] - 0.25f) < 0.01f);
    f.follow(1.f, g.data(), 48000, 600.f); CHECK(g[47999] > 0.99f);
    CHECK(isMusicApp("Spotify.exe") && isMusicApp("vlc.exe") && !isMusicApp("Discord.exe") && !isMusicApp("chrome.exe"));
}

static void testUpdate() {
    using namespace soriq::update;
    CHECK(sha256("") == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    CHECK(sha256("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    CHECK(sha256("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq") == "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
    CHECK(sha256(std::string(1000000, 'a')) == "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0");
    CHECK(verNum("0.70") > verNum("0.69") && verNum("0.100") > verNum("0.99") && verNum("1.0") > verNum("0.100") && verNum("0.70.1") > verNum("0.70"));
    CHECK(!verNum("") && !verNum("0") && !verNum("v0.70") && !verNum("0.70/../x") && !verNum("0..7") && !verNum("0.70.") && !verNum("0.70.1.2") && !verNum("0.99999"));
    const std::string setup = "MZ" + std::string(5000, 'x'), name = "Soriq-Setup-0.71.exe";
    const std::string sums = sha256("zip") + "  Soriq-Ulanzi-0.12.0.zip\r\n" + sha256(setup) + "  " + name + "\n";
    CHECK(sumFor(sums, name) == sha256(setup));
    CHECK(sumFor(sums, "Soriq-Setup-0.7.exe").empty() && sumFor("zz  " + name, name).empty() && sumFor(std::string(64, 'g') + "  " + name, name).empty());

    struct Run { std::string state; std::vector<std::string> urls; std::string installed; int quits = 0; };
    auto run = [&](const std::string& sumsBody, const std::string& file, bool installOk, bool netOk) {
        Run r;
        {
            Env e; e.current = "0.70"; e.graceMs = 0;
            e.fetch = [&](const std::string& url, uint64_t max, std::string& out, const std::function<bool(uint64_t, uint64_t)>& progress) {
                r.urls.push_back(url); out = url.find("SHA256SUMS") != std::string::npos ? sumsBody : file;
                return netOk && out.size() <= max && progress(out.size(), out.size()); };
            e.install = [&](const std::string& n, const std::string&) { r.installed = n; return installOk; };
            e.quit = [&] { ++r.quits; };
            Updater u(std::move(e));
            soriq::http::Request q; q.ok = true; q.method = "POST"; q.path = "/v1/app/update"; q.query["v"] = "0.71";
            CHECK(u.handle(q).first == 200);
            q.method = "GET";
            for (int i = 0; i < 500; ++i) {
                r.state = u.handle(q).second;
                if (r.state.find("\"failed\"") != std::string::npos || (r.state.find("\"install\"") != std::string::npos && (r.quits || !installOk))) break;
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
            }
        }
        return r;
    };
    Run ok = run(sums, setup, true, true);
    CHECK(ok.installed == name && ok.quits == 1 && ok.urls.size() == 2);
    CHECK(ok.urls[0] == "https://github.com/Mickog91/soriq/releases/download/v0.71/SHA256SUMS.txt" && ok.urls[1] == "https://github.com/Mickog91/soriq/releases/download/v0.71/" + name);
    Run bad = run(sums, setup + "!", true, true);
    CHECK(bad.installed.empty() && !bad.quits && bad.state.find("failed") != std::string::npos);
    Run notExe = run(sha256("<html>") + "  " + name + "\n", "<html>", true, true);
    CHECK(notExe.installed.empty() && !notExe.quits);
    Run noSum = run(sha256("zip") + "  autre.exe\n", setup, true, true);
    CHECK(noSum.installed.empty() && noSum.urls.size() == 1 && noSum.state.find("failed") != std::string::npos);
    Run offline = run(sums, setup, true, false);
    CHECK(offline.installed.empty() && offline.state.find("failed") != std::string::npos);
    Run blocked = run(sums, setup, false, true);
    CHECK(blocked.installed == name && !blocked.quits && blocked.state.find("failed") != std::string::npos);
    Env e; e.current = "0.70";
    Updater u(std::move(e));
    soriq::http::Request q; q.ok = true; q.method = "POST"; q.path = "/v1/app/update";
    CHECK(u.handle(q).first == 400);
    q.query["v"] = "0.70"; CHECK(u.handle(q).first == 400);
    q.query["v"] = "0.69"; CHECK(u.handle(q).first == 400);
    q.query["v"] = "0.71&x"; CHECK(u.handle(q).first == 400);
    q.method = "PUT"; CHECK(u.handle(q).first == 405);
}

static void testProfiles() {
    using namespace soriq;
    StripSends mic, mus; FxParams fx; MasterParams m; TrackEqParams teq;
    std::vector<api::Source> srcs;
    srcs.push_back({"Micro", &mic, [] { return 0.0; }, &fx}); srcs[0].kind = "mic";
    srcs.push_back({"Spotify.exe", &mus, [] { return 0.0; }, nullptr}); srcs[1].kind = "app"; srcs[1].removable = true; srcs[1].teq = &teq;
    Soundboard sb(48000.f); settings::Store live; profiles::Book book; std::string saved;
    book.write = [&](const std::string& t) { saved = t; return true; };
    auto req = [&](const std::string& method, const std::string& path, const std::string& name, const std::string& body = "") {
        http::Request r; r.ok = true; r.method = method; r.path = path; if (!name.empty()) r.query["name"] = name; r.body = body;
        return book.handle(r, srcs, "t", &m, &sb, live, nullptr);
    };
    mus.streamDb = -20.f; mus.duck = true; mus.toVod = false; fx.voice.on = true; m.duck.on = true; m.duck.db = 18.f;
    CHECK(req("POST", "/v1/profiles/save", "Jeu").first == 200 && book.list.size() == 1 && book.active == "Jeu" && saved.find("profil\tJeu\n") != std::string::npos);
    mus.streamDb = 0.f; mus.duck = false; mus.toVod = true; fx.voice.on = false; m.duck.on = false; m.duck.db = 6.f;
    mic.streamMute = true;                                                                    // micro coupé : charger le profil ne le rallume pas
    CHECK(req("POST", "/v1/profiles/load", "jeu").first == 200);
    CHECK(mus.streamDb == -20.f && mus.duck.load() && !mus.toVod.load() && fx.voice.on.load() && m.duck.on.load() && m.duck.db == 18.f && mic.streamMute.load());
    CHECK(req("POST", "/v1/profiles/load", "Autre").first == 404 && req("GET", "/v1/profiles/load", "Jeu").first == 405);
    CHECK(req("POST", "/v1/profiles/save", "  ").first == 400 && req("POST", "/v1/profiles/save", std::string("a\nb")).first == 400);
    // export, import sous un autre nom, refus d'un doublon et d'un fichier quelconque
    const auto ex = req("GET", "/v1/profiles/export", "Jeu"); CHECK(ex.first == 200 && ex.second.find("SORIQ-REGLAGES 1\\n") != std::string::npos);
    const std::string file = book.list[0].text;
    CHECK(req("POST", "/v1/profiles/import", "Reçu", file).first == 200 && book.list.size() == 2);
    CHECK(req("POST", "/v1/profiles/import", "Reçu", file).first == 409 && req("POST", "/v1/profiles/import", "X", "n'importe quoi").first == 400 && req("POST", "/v1/profiles/import", "X", "").first == 400);
    // relecture du fichier : aller-retour, fichier abîmé ignoré
    profiles::Book again; again.load(saved); CHECK(again.list.size() == 2 && again.list[1].name == "Reçu" && again.list[0].text == file && again.active == "Jeu");
    again.load("n'importe quoi"); CHECK(again.list.empty() && again.active.empty());
    // piste absente au chargement : ses réglages attendent dans les réglages enregistrés
    std::vector<api::Source> only{srcs[0]}; settings::Store live2;
    CHECK(book.use("Jeu", only, "t", &m, &sb, live2) && live2.entries.size() == 1 && live2.entries[0].key == "app|Spotify.exe" && !live2.entries[0].active);
    mus.streamDb = 0.f; CHECK(live2.applyTo(1, srcs, "t", &m, &sb) && mus.streamDb == -20.f);
    for (int i = 0; i < 20; ++i) req("POST", "/v1/profiles/save", "p" + std::to_string(i));
    CHECK(book.list.size() == profiles::kMax);
    CHECK(req("POST", "/v1/profiles/delete", "JEU").first == 200 && book.find("Jeu") == profiles::Book::npos);
}

static void testHotkeys() {
    using namespace soriq;
    namespace hk = soriq::hotkeys;
    // Validation : une lettre seule est refusée, une touche F ou du pavé passe, les touches de modification jamais.
    CHECK(!hk::comboError(0, 'M').empty() && !hk::comboError(hk::kShift, 'M').empty() && hk::comboError(hk::kCtrl, 'M').empty() && hk::comboError(hk::kAlt, '1').empty());
    CHECK(hk::comboError(0, 120).empty() && hk::comboError(0, 96).empty() && !hk::comboError(hk::kCtrl, 17).empty() && !hk::comboError(hk::kCtrl, 27).empty() && !hk::comboError(0, 0).empty() && !hk::comboError(99, 'M').empty());
    CHECK(hk::validAction("mic") && hk::validAction("pad:Klaxon") && !hk::validAction("pad:") && !hk::validAction("autre") && !hk::validAction(std::string("pad:a\nb")));
    CHECK(hk::cleanKeyName("a\tb\nc") == "abc" && hk::cleanKeyName(std::string(23, 'a') + "\xC3\xA9") == std::string(23, 'a'));
    // Fichier : aller-retour, lignes abîmées, doublons et combinaisons interdites ignorés.
    const auto v = hk::parse("3\t77\tM\tmic\r\n0\t120\tF9\tpad:Air horn\nn'importe quoi\n0\t65\tA\tcut\n3\t77\tM\tcut\n2\t80\tP\tmic\n");
    CHECK(v.size() == 2 && v[0].action == "mic" && v[0].mods == 3 && v[0].vk == 77 && v[1].action == "pad:Air horn" && v[1].key == "F9");
    CHECK(hk::parse(hk::serialize(v)).size() == 2);
    // La liste vivante : enregistrement auprès du système (ici simulé), refus d'un doublon, retrait, son renommé ou supprimé.
    hk::Store st; std::string saved; int regs = 0;
    st.registrar = [&](std::vector<hk::Binding>& l) { ++regs; for (auto& b : l) b.ok = b.vk != 121; };
    st.save = [&](const std::string& t) { saved = t; return true; };
    CHECK(st.set("mic", hk::kCtrl, 'M', "M").empty() && regs == 1 && saved == "2\t77\tM\tmic\n");
    CHECK(!st.set("cut", hk::kCtrl, 'M', "M").empty() && !st.set("cut", 0, 'A', "A").empty() && !st.set("rien", 0, 120, "F9").empty() && st.list().size() == 1);
    CHECK(st.set("cut", 0, 121, "F10").empty() && st.list()[1].ok == false && st.json().find("\"ok\":false") != std::string::npos);
    CHECK(st.set("mic", hk::kCtrl, 'N', "N").empty() && st.list().size() == 2);                 // remplacer celui d'une action
    CHECK(st.set("pad:Klaxon", 0, 112, "F1").empty() && st.set("pad:Ancien", 0, 113, "F2").empty());
    st.padRenamed("Klaxon", "Ancien");                                                          // le reste d'un son disparu du même nom est écarté
    CHECK(st.list().size() == 3 && st.list()[2].action == "pad:Ancien" && st.list()[2].vk == 112);
    st.padRemoved("Ancien"); CHECK(st.list().size() == 2 && saved.find("pad:") == std::string::npos);
    CHECK(st.set("mic", 0, 0, "").empty() && st.set("cut", 0, 0, "").empty() && st.list().empty() && saved.empty() && st.json() == "{\"items\":[]}");

    // Les actions : mêmes effets que les boutons de la page.
    StripSends mic, music; FxParams fx; Soundboard sb;
    sb.add("Klaxon", std::vector<float>(48000, 0.1f));
    std::vector<api::Source> srcs = {{"Micro", &mic, nullptr}, {"Musique", &music, nullptr}};
    srcs[0].fx = &fx; hk::Memory mem; std::mutex mx;
    hk::Context ctx{srcs, &sb, nullptr, &mx, {}, {}};
    hk::Context bare{srcs, nullptr, nullptr, nullptr, {}, {}};
    hk::run("mic", ctx, mem); CHECK(mic.streamMute && !mic.headMute && !music.streamMute);
    hk::run("mic", ctx, mem); CHECK(!mic.streamMute);
    hk::run("voice", ctx, mem); CHECK(fx.voice.on);
    hk::run("voice", ctx, mem); CHECK(!fx.voice.on);
    music.headMute = true;                                                                      // état d'avant : à retrouver
    hk::run("cut", ctx, mem); CHECK(mic.headMute && mic.streamMute && music.headMute && music.streamMute);
    hk::run("cut", ctx, mem); CHECK(!mic.headMute && !mic.streamMute && music.headMute && !music.streamMute);
    bool gone = true; srcs[1].removed = [&] { return gone; };                                   // piste retirée : on n'y touche plus
    hk::run("cut", ctx, mem); CHECK(mic.streamMute && !music.streamMute);
    SoundboardPath path; std::vector<float> out(480, 0.f);
    auto render = [&] { for (int i = 0; i < 20; ++i) sb.renderStrip(path, true, out.data(), out.size()); };
    render();                                                                                   // comme le moteur : le fil audio tourne déjà
    hk::run("pad:Klaxon", ctx, mem); render(); CHECK(sb.pad(0).playing());          // un appui joue
    hk::run("pad:Klaxon", ctx, mem); render(); CHECK(!sb.pad(0).playing());         // un second arrête
    hk::run("pad:Klaxon", ctx, mem); render(); CHECK(sb.pad(0).playing());
    hk::run("sounds", ctx, mem); render(); CHECK(!sb.pad(0).playing());
    hk::run("pad:Inconnu", ctx, mem); hk::run("pad:Klaxon", bare, mem);   // rien, sans planter
    // Tant que la touche est enfoncée : voix et ambiance, puis exactement comme avant.
    CHECK(hk::isHold("hold:preset:2") && hk::isHold("hold:fx:reverb_on") && hk::validAction("hold:preset:3") && !hk::validAction("hold:preset:0") && !hk::validAction("hold:fx:gate_on") && hk::validAction("profile:Jeu") && !hk::validAction("profile:") && !hk::isHold("profile:Jeu"));
    fx.voice.on = false; fx.voice.pitchSt = 2.5f; fx.voice.formantSt = 0.5f;
    hk::run("hold:preset:2", ctx, mem); CHECK(fx.voice.on && fx.voice.pitchSt == -4.f && fx.voice.formantSt == -1.5f);
    hk::run("hold:preset:1", ctx, mem); CHECK(fx.voice.pitchSt == 6.f);                       // la dernière touche l'emporte
    hk::run("hold:preset:1", ctx, mem);                                                        // répétition : ignorée
    hk::run("hold:preset:2", ctx, mem, true); CHECK(fx.voice.on && fx.voice.pitchSt == 6.f);   // relâcher la première ne coupe pas la seconde
    hk::run("hold:preset:1", ctx, mem, true); CHECK(!fx.voice.on && fx.voice.pitchSt == 2.5f && fx.voice.formantSt == 0.5f);
    hk::run("hold:preset:1", ctx, mem, true); CHECK(!fx.voice.on && fx.voice.pitchSt == 2.5f); // relâchement en trop : rien
    hk::run("hold:fx:reverb_on", ctx, mem); CHECK(fx.rev.on);
    hk::run("hold:fx:reverb_on", ctx, mem, true); CHECK(!fx.rev.on);
    fx.echo.on = true; hk::run("hold:fx:echo_on", ctx, mem); hk::run("hold:fx:echo_on", ctx, mem, true); CHECK(fx.echo.on.load()); fx.echo.on = false;   // déjà allumé : reste allumé
    { std::string got; hk::Context p = ctx; p.profile = [&](const std::string& n) { got = n; }; hk::run("profile:Jeu", p, mem, true); CHECK(got.empty()); hk::run("profile:Jeu", p, mem); CHECK(got == "Jeu"); }

    // Les actions ajoutées en 0.69.
    for (const char* a : {"talk", "hush", "show", "audio", "preset:3", "fx:nr_on", "out:limiter", "out:head_up", "track:solo:Musique", "track:sup:Jeu : FPS"}) CHECK(hk::validAction(a));
    for (const char* a : {"preset:4", "fx:autre", "out:autre", "track:solo:", "track:autre:Musique", "track:solo", "track::Musique"}) CHECK(!hk::validAction(a));
    CHECK(hk::repeats("out:head_up") && hk::repeats("track:hdown:Musique") && !hk::repeats("out:limiter") && !hk::repeats("track:smute:x_up") && !hk::repeats("mic"));
    CHECK(hk::stepDb(-6.f, true) == -4.f && hk::stepDb(12.f, true) == 12.f && hk::stepDb(20.f, true) == 20.f && hk::stepDb(-90.f, true) == -60.f);
    CHECK(hk::stepDb(-60.f, false) == -60.f && hk::stepDb(-90.f, false) == -90.f && hk::stepDb(0.f, false) == -2.f);
    mic.streamMute = true; mem.held.clear();                                                    // parler tant que la touche est enfoncée
    hk::run("talk", ctx, mem); CHECK(!mic.streamMute); hk::run("talk", ctx, mem); CHECK(!mic.streamMute);
    hk::run("talk", ctx, mem, true); CHECK(mic.streamMute);
    hk::run("talk", ctx, mem, true); CHECK(mic.streamMute);                                     // relâchement de trop : rien
    mic.streamMute = false; hk::run("hush", ctx, mem); CHECK(mic.streamMute); hk::run("hush", ctx, mem, true); CHECK(!mic.streamMute);
    hk::run("mic", ctx, mem, true); CHECK(!mic.streamMute);                                     // le relâchement ne compte que pour les actions tenues
    hk::run("preset:2", ctx, mem); CHECK(fx.voice.on && fx.voice.pitchSt.load() == -4.f && fx.voice.formantSt.load() == -1.5f);
    hk::run("preset:1", ctx, mem); CHECK(fx.voice.on && fx.voice.pitchSt.load() == 6.f);
    hk::run("preset:1", ctx, mem); CHECK(!fx.voice.on);                                         // second appui : voix normale
    hk::run("preset:1", ctx, mem); hk::run("preset:0", ctx, mem); CHECK(!fx.voice.on && fx.voice.pitchSt.load() == 0.f);
    hk::run("fx:reverb_on", ctx, mem); CHECK(fx.rev.on); hk::run("fx:reverb_on", ctx, mem); CHECK(!fx.rev.on);
    gone = false; music.headMute = false; music.streamMute = false; music.headDb = 0.f; music.streamDb = -6.f;
    hk::run("track:smute:Musique", ctx, mem); CHECK(music.streamMute && !music.headMute);
    hk::run("track:hmute:Musique", ctx, mem); CHECK(music.headMute);
    hk::run("track:sup:Musique", ctx, mem); hk::run("track:hdown:Musique", ctx, mem); CHECK(music.streamDb.load() == -4.f && music.headDb.load() == -2.f);
    hk::run("track:vocal:Musique", ctx, mem); hk::run("track:live:Musique", ctx, mem); hk::run("track:solo:Musique", ctx, mem); CHECK(!music.toStream && !music.toObs && music.solo);
    gone = true; hk::run("track:solo:Musique", ctx, mem); CHECK(music.solo);                     // piste retirée : on n'y touche pas
    hk::run("track:solo:Inconnue", ctx, mem);
    MasterParams master; int shown = 0, restarted = 0;
    hk::Context full{srcs, &sb, &master, &mx, [&] { ++shown; }, [&] { ++restarted; }};
    hk::run("out:head_up", full, mem); hk::run("out:stream_down", full, mem); hk::run("out:obs_up", full, mem);
    CHECK(master.outHeadDb.load() == 2.f && master.outStreamDb.load() == -2.f && master.outObsDb.load() == 2.f);
    const bool lim = master.limiterOn, bass = master.head.bassOn, lvl = master.head.levelOn;
    hk::run("out:limiter", full, mem); hk::run("out:bass", full, mem); hk::run("out:level", full, mem);
    CHECK(master.limiterOn != lim && master.head.bassOn != bass && master.head.levelOn != lvl);
    hk::run("out:limiter", ctx, mem); hk::run("show", ctx, mem); hk::run("audio", ctx, mem);      // rien de branché : sans planter
    hk::run("show", full, mem); hk::run("audio", full, mem); CHECK(shown == 1 && restarted == 1);
    {   // une piste renommée garde ses raccourcis
        hk::Store t; std::string file; t.save = [&](const std::string& x) { file = x; return true; };
        CHECK(t.set("track:solo:Musique", 0, 112, "F1").empty() && t.set("track:sup:Musique", 0, 113, "F2").empty() && t.set("track:solo:Jeu", 0, 114, "F3").empty());
        t.trackRenamed("Musique", "Spotify");
        CHECK(t.list().size() == 3 && t.list()[0].action == "track:solo:Spotify" && t.list()[1].action == "track:sup:Spotify" && t.list()[2].action == "track:solo:Jeu");
        CHECK(file.find("Spotify") != std::string::npos && file.find("Musique") == std::string::npos);
    }

    // L'API : liste, ajout, erreur lisible, retrait, saisie en cours.
    api::Directory dir; hk::Store api_; int cap = -1; api_.capture = [&](bool on) { cap = on ? 1 : 0; };
    const std::string tok = "abc123";
    auto call = [&](const std::string& line) { return api::handle(req(line, "X-Soriq-Token: abc123\r\n"), srcs, tok, 0, 0, nullptr, &sb, nullptr, &dir, nullptr); };
    CHECK(call("GET /v1/hotkeys HTTP/1.1").status == 404);                                      // moteur sans raccourcis
    dir.hot = &api_;
    CHECK(call("GET /v1/hotkeys HTTP/1.1").body == "{\"items\":[]}");
    CHECK(call("POST /v1/hotkeys?action=mic&mods=3&vk=77&key=M HTTP/1.1").status == 200 && api_.list().size() == 1);
    CHECK(call("POST /v1/hotkeys?action=cut&mods=0&vk=65&key=A HTTP/1.1").status == 400 && call("POST /v1/hotkeys?action=cut&mods=abc&vk=120 HTTP/1.1").status == 400);
    CHECK(call("POST /v1/hotkeys?action=cut HTTP/1.1").status == 400 && call("DELETE /v1/hotkeys HTTP/1.1").status == 405);
    CHECK(call("POST /v1/hotkeys/capture?on=1 HTTP/1.1").status == 200 && cap == 1 && call("POST /v1/hotkeys/capture?on=0 HTTP/1.1").status == 200 && cap == 0);
    CHECK(call("POST /v1/hotkeys?action=mic&vk=0 HTTP/1.1").status == 200 && api_.list().empty());
    CHECK(api::handle(req("GET /v1/hotkeys HTTP/1.1"), srcs, tok, 0, 0, nullptr, &sb, nullptr, &dir, nullptr).status == 401);
}

static void testPopups() {
    using namespace soriq;
    using namespace soriq::popup;
    CHECK(shortName("Microphone (2- Casque USB)") == "Casque USB");
    CHECK(shortName("Haut-parleurs (Realtek(R) Audio)") == "Realtek(R) Audio");
    CHECK(shortName("CABLE Input") == "CABLE Input");
    CHECK(shortName("Bizarre)") == "Bizarre)");
    CHECK(shortName("") == "");

    // un casque USB emporte son micro : une seule carte
    auto v = changeCards({{"mic", "Microphone (Casque USB)"}, {"head", "Haut-parleurs (2- Casque USB)"}}, false);
    CHECK(v.size() == 1 && v[0].ids.size() == 2 && v[0].name == "Casque USB" && v[0].tone == Tone::Lost);
    v = changeCards({{"mic", "Microphone (Micro USB)"}, {"head", "Haut-parleurs (Casque USB)"}}, true);
    CHECK(v.size() == 2 && v[0].tone == Tone::Back && v[0].glyph == Glyph::Mic && v[1].glyph == Glyph::Head);
    CHECK(changeCards({{"source", "Entrée ligne (Carte son)"}}, false)[0].ids[0] == "source:Entrée ligne (Carte son)");

    // nouveaux périphériques
    ArrivalWatch w;
    const std::set<std::string> mine = {"m"}, none;
    std::vector<EndpointId> a = {{"m", "Microphone (Micro USB)"}};
    CHECK(w.poll(a, mine, none, 0.0, false).empty());                 // premier passage : on apprend
    a.push_back({"o", "Haut-parleurs (Casque sans fil)"}); a.push_back({"i", "Microphone (Casque sans fil)"});
    CHECK(w.poll(a, mine, none, 20.0, false).empty());                // on attend qu'il reste
    auto got = w.poll(a, mine, none, 21.1, false);
    CHECK(got.size() == 1 && got[0] == "Casque sans fil");            // entrée + sortie : annoncé une fois
    CHECK(w.poll(a, mine, none, 25.0, false).empty());
    std::vector<EndpointId> b = {a[0]};                               // débranché puis rebranché 3 s après : faux contact, silence
    w.poll(b, mine, none, 30.0, false); w.poll(a, mine, none, 33.0, false);
    CHECK(w.poll(a, mine, none, 35.0, false).empty());
    w.poll(b, mine, none, 40.0, false); w.poll(a, mine, none, 60.0, false);   // longtemps après : on le redit
    CHECK(w.poll(a, mine, none, 61.5, false).size() == 1);
    // le matériel que Soriq est en train de retrouver n'est pas « nouveau » (autre prise, ou sa 2e moitié)
    w.poll(b, mine, {"Casque sans fil"}, 80.0, false); w.poll(a, mine, {"Casque sans fil"}, 100.0, false);
    CHECK(w.poll(a, mine, {"Casque sans fil"}, 102.0, false).empty());
    w.poll(b, mine, none, 120.0, false); w.poll(a, mine, none, 140.0, true);  // pendant le démarrage : rien
    CHECK(w.poll(a, mine, none, 142.0, false).empty());
}

static void testDeviceLink() {
    using namespace soriq;
    LinkWatch w;
    CHECK(!w.poll(true, false, 0.0) && !w.lost());                  // tout va bien : rien à faire
    CHECK(!w.poll(false, false, 0.5) && w.lost());                  // disparu : perdu, pas d'essai tant qu'il est absent
    CHECK(!w.poll(false, false, 10.0));
    CHECK(!w.poll(true, false, 20.0));                              // revenu : on laisse Windows finir son installation
    CHECK(!w.poll(true, false, 20.5));
    CHECK(w.poll(true, false, 20.7));                               // puis on essaie
    w.reopened(false, 20.7); CHECK(w.lost() && w.failedOnce());
    CHECK(!w.poll(true, false, 21.0) && w.poll(true, false, 21.3)); // 0,5 s après
    w.reopened(false, 21.3); CHECK(!w.poll(true, false, 22.2) && w.poll(true, false, 22.4));   // puis 1 s
    w.reopened(false, 22.4); w.reopened(false, 24.5); w.reopened(false, 30.0); w.reopened(false, 40.0);
    CHECK(!w.poll(true, false, 43.9) && w.poll(true, false, 44.1));  // jamais plus de 4 s d'attente
    w.reopened(true, 44.1); CHECK(!w.lost() && !w.failedOnce() && !w.poll(true, false, 45.0));
    CHECK(!w.poll(true, true, 50.0) && w.lost());                   // flux invalidé alors que le périphérique est là : on le rouvre après le même délai
    CHECK(w.poll(true, false, 50.7));
    w.reopened(true, 50.7);
    w.poll(false, false, 60.0); w.poll(true, false, 61.0); w.poll(false, false, 61.3);   // rebranché puis retiré aussitôt : le délai repart de zéro
    CHECK(!w.poll(true, false, 62.0) && !w.poll(true, false, 62.5) && w.poll(true, false, 62.7));

    CHECK(plainDeviceName("Microphone (2- USB Audio Device)") == plainDeviceName("Microphone (USB Audio Device)"));
    CHECK(plainDeviceName("Casque (12- Arctis 7)") == "casque (arctis 7)");
    CHECK(plainDeviceName("Micro (3D Audio)") == "micro (3d audio)" && plainDeviceName("Micro (") == "micro (");

    const std::set<std::string> before = {"a", "b"};                 // présents avant la coupure (« a » est celui qu'on utilise)
    CHECK(findReturned("a", "Micro (USB)", before, {{"b", "Micro (USB)"}, {"a", "Micro (USB)"}}) == 1);   // même identifiant d'abord
    CHECK(findReturned("a", "Micro (USB)", before, {{"b", "Micro (USB)"}}) == -1);                        // le 2e micro identique déjà branché n'est pas pris
    CHECK(findReturned("a", "Micro (USB)", before, {{"b", "Micro (USB)"}, {"c", "Micro (2- USB)"}}) == 1); // autre prise USB : nouvel identifiant, même nom
    CHECK(findReturned("a", "Micro (USB)", before, {{"c", "Micro (2- USB)"}, {"d", "Micro (3- USB)"}}) == -1); // deux candidats : on ne devine pas
    CHECK(findReturned("a", "Micro (USB)", before, {{"c", "Webcam (HD)"}}) == -1);

    // réglage sans identifiant (pas branché au lancement)
    const std::vector<EndpointId> devs = {{"1", "Microphone (Fifine SC3)"}, {"2", "Microphone (Webcam)"}, {"3", "Casque (2- Arctis 7)"}};
    CHECK(findConfigured("microphone (fifine sc3)", devs) == 0);
    CHECK(findConfigured("Casque (Arctis 7)", devs) == 2);          // autre prise USB
    CHECK(findConfigured("arctis", devs) == 2 && findConfigured("Microphone", devs) == -2);
    CHECK(findConfigured("Enceintes", devs) == -1 && findConfigured("", devs) == -1);
    CHECK(findConfigured("Micro", {{"a", "Micro"}, {"b", "Micro USB"}}) == 0);      // nom complet exact : jamais ambigu
    CHECK(findConfigured("Micro", {{"a", "Micro"}, {"b", "micro"}}) == -2);

    const std::string j = api::lostJson({{"mic", "Micro \"Pro\"", false}, {"head", "Casque", true}});
    CHECK(j == "[{\"role\":\"mic\",\"name\":\"Micro \\\"Pro\\\"\",\"stuck\":false},{\"role\":\"head\",\"name\":\"Casque\",\"stuck\":true}]");
    CHECK(api::lostJson({}) == "[]");
    StripSends ss; api::Source src{"Micro", &ss, [] { return 0.0; }, nullptr};
    CHECK(api::sourceJson(0, src).find("\"lost\":false") != std::string::npos);
    src.lost = [] { return true; }; CHECK(api::sourceJson(0, src).find("\"lost\":true") != std::string::npos);
}

int main() {
    testIni();
    testDucker();
    testProfiles();
    testUpdate();
    testLatencyMath();
    testMixer();
    testApi();
    testApiFx();
    testApiPads();
    testApiUi();
    testApiDynamic();
    testFeedbackGuard();
    testPng();
    testApiRenameIcon();
    testSettings();
    testTrackEq();
    testHeadBoost();
    testOpenTracks();
    testApiTeq();
    testAutoAddPolicy();
    testAppTree();
    testApiAutoAdd();
    testSettingsAuto();
    testMarker();
    testDrift();
    testDriftStall();
    testHealth();
    testHealthLead();
    testFlushDenormals();
    testRestartResync();
    testAudioGate();
    testDeviceLink(); testPopups(); testHotkeys();
    if (failures) { std::printf("%d échec(s)\n", failures); return 1; }
    std::printf("Tous les tests passent.\n");
    return 0;
}
