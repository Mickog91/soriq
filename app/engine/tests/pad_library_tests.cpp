// Tests de la bibliothèque de sons (ajout / renommage / retrait à chaud), du soundboard à emplacements, de la lecture du corps HTTP et des réglages.
// g++ -std=c++17 -O2 -Wall -Wextra -pthread -o pad_library_tests tests/pad_library_tests.cpp && ./pad_library_tests
#include <cstdio>
#include <fstream>
#include <cmath>
#include "../core/pad_library.hpp"
#include "../core/http_lite.hpp"
#include "../core/settings.hpp"
using namespace soriq;
namespace fs = std::filesystem;

static int failures = 0;
#define CHECK(c) do{ if(!(c)){ std::printf("ÉCHEC ligne %d : %s\n",__LINE__,#c); ++failures; } }while(0)

static void put32(std::string& b, std::uint32_t v) { for (int i = 0; i < 4; ++i) b.push_back(static_cast<char>((v >> (8 * i)) & 255)); }
static void put16(std::string& b, std::uint16_t v) { b.push_back(static_cast<char>(v & 255)); b.push_back(static_cast<char>(v >> 8)); }
static std::string wav(int rate, std::size_t frames, double hz = 440, int amp = 8000) {
    std::string d; for (std::size_t i = 0; i < frames; ++i) put16(d, static_cast<std::uint16_t>(static_cast<std::int16_t>(amp * std::sin(2 * 3.14159265 * hz * static_cast<double>(i) / rate))));
    std::string b = "RIFF"; put32(b, 36 + static_cast<std::uint32_t>(d.size())); b += "WAVEfmt "; put32(b, 16); put16(b, 1); put16(b, 1); put32(b, static_cast<std::uint32_t>(rate)); put32(b, static_cast<std::uint32_t>(rate * 2)); put16(b, 2); put16(b, 16);
    b += "data"; put32(b, static_cast<std::uint32_t>(d.size())); return b + d;
}
static float peak(const std::vector<float>& v) { float m = 0; for (float x : v) m = std::max(m, std::fabs(x)); return m; }

int main() {
    // --- noms ---
    CHECK(cleanPadName("  Coup / de \"feu\"?  ") == "Coup de feu");
    CHECK(cleanPadName("...") .empty());
    CHECK(cleanPadName("CON") != "CON");
    CHECK(cleanPadName("a<b>c|d:e*f") == "a b c d e f");
    { std::string longName(200, 'a'); CHECK(cleanPadName(longName).size() <= 60); }
    CHECK(cleanPadName("Éléphant 🎺 ça va") == "Éléphant 🎺 ça va");
    { std::string u = ""; for (int i = 0; i < 100; ++i) u += "é"; const std::string c = cleanPadName(u); CHECK(c.size() == 120); CHECK(c.size() % 2 == 0); }   // jamais de caractère coupé en deux

    const fs::path root = fs::temp_directory_path() / "soriq_padlib_test"; fs::remove_all(root); fs::create_directories(root);
    const std::string dir = root.string();
    Soundboard sb(48000.f);

    // --- ajout ---
    const PadOp a = addPadFromWav(sb, dir, "Klaxon", wav(44100, 22050));
    CHECK(a.ok && a.id == 0 && a.name == "Klaxon");
    CHECK(fs::exists(root / "Klaxon.wav"));
    CHECK(std::fabs(sb.pad(0).seconds() - 0.5) < 0.01);                       // 44,1 kHz ramené à 48 kHz : 0,5 s
    const PadOp b = addPadFromWav(sb, dir, "klaxon", wav(48000, 4800));      // même nom (casse différente) : « (2) »
    CHECK(b.ok && b.name == "klaxon (2)" && b.id == 1);
    CHECK(fs::exists(root / "klaxon (2).wav"));
    CHECK(!addPadFromWav(sb, dir, "Faux", "pas un wav du tout").ok);
    CHECK(!addPadFromWav(sb, dir, "Vide", "").ok);
    CHECK(sb.count() == 2);
    { std::string mp3 = wav(48000, 100); mp3[20] = 0x55; mp3[21] = 0; CHECK(!addPadFromWav(sb, dir, "MP3", mp3).ok); }   // MP3 déguisé
    CHECK(addPadFromWav(sb, dir, "///", wav(48000, 480)).ok);                  // nom vide après nettoyage : un nom par défaut
    CHECK(sb.count() == 3);
    { const PadOp x = addPadFromWav(sb, dir, "../../evasion", wav(48000, 480)); CHECK(x.ok); CHECK(!fs::exists(root.parent_path() / "evasion.wav")); CHECK(x.name.find("..") == std::string::npos && x.name.find('/') == std::string::npos); }

    // --- renommage ---
    const PadOp r = renamePad(sb, dir, 0, "Corne de brume");
    CHECK(r.ok && r.name == "Corne de brume" && sb.nameOf(0) == "Corne de brume");
    CHECK(fs::exists(root / "Corne de brume.wav") && !fs::exists(root / "Klaxon.wav"));
    CHECK(renamePad(sb, dir, 0, "corne de brume").ok && sb.nameOf(0) == "corne de brume");  // même nom, autre casse : pas de « (2) » contre soi-même
    { const PadOp x = renamePad(sb, dir, 1, "corne DE brume"); CHECK(x.ok && x.name == "corne DE brume (2)"); }
    CHECK(!renamePad(sb, dir, 40, "x").ok);

    // --- retrait : les autres identifiants ne bougent pas, la place est réutilisée ---
    CHECK(removePad(sb, dir, 1).ok);
    CHECK(!sb.has(1) && sb.has(0) && sb.has(2) && sb.count() == 3);
    CHECK(!fs::exists(root / "corne DE brume (2).wav"));
    CHECK(!removePad(sb, dir, 1).ok);
    { const PadOp x = addPadFromWav(sb, dir, "Nouveau", wav(48000, 480)); CHECK(x.ok && x.id == 1); }

    // --- lecture à chaud : retirer un pad en cours de lecture ne plante pas et ne laisse pas de bruit ---
    {
        Soundboard s2(48000.f); std::vector<float> tone(48000 * 4, 0.5f);
        const int i0 = s2.add("A", tone), i1 = s2.add("B", tone); CHECK(i0 == 0 && i1 == 1);
        SoundboardPath ph = s2.makePath(), ps = s2.makePath();
        std::vector<float> o(480, 0.f), o2(480, 0.f);
        s2.play(0); s2.play(1);
        for (int k = 0; k < 20; ++k) { std::fill(o.begin(), o.end(), 0.f); s2.renderStrip(ph, true, o.data(), o.size()); std::fill(o.begin(), o.end(), 0.f); std::fill(o2.begin(), o2.end(), 0.f); s2.renderStrip(ps, false, o.data(), o.size(), false, o2.data()); }
        CHECK(peak(o) > 0.1f && peak(o2) > 0.1f);                              // vocal ET live entendent le pad par défaut
        CHECK(s2.pad(0).progress() > 0.0);
        s2.pad(0).toObs.store(false); s2.pad(1).toObs.store(false);
        for (int k = 0; k < 30; ++k) { std::fill(o.begin(), o.end(), 0.f); std::fill(o2.begin(), o2.end(), 0.f); s2.renderStrip(ps, false, o.data(), o.size(), false, o2.data()); }
        CHECK(peak(o) > 0.1f); CHECK(peak(o2) < 1e-4f);                         // pad retiré du live : plus rien dans la sortie live, le vocal continue
        s2.pad(0).toObs.store(true);
        for (int k = 0; k < 30; ++k) { std::fill(o.begin(), o.end(), 0.f); std::fill(o2.begin(), o2.end(), 0.f); s2.renderStrip(ps, false, o.data(), o.size(), false, o2.data()); }
        CHECK(peak(o2) > 0.1f);
        s2.pad(0).toStream.store(false); s2.pad(1).toStream.store(false);        // plus de vocal mais encore du live (pad 0)
        for (int k = 0; k < 30; ++k) { std::fill(o.begin(), o.end(), 0.f); std::fill(o2.begin(), o2.end(), 0.f); s2.renderStrip(ps, false, o.data(), o.size(), false, o2.data()); }
        CHECK(peak(o) < 1e-4f && peak(o2) > 0.1f);
        s2.remove(0);                                                           // retrait en pleine lecture
        for (int k = 0; k < 30; ++k) { std::fill(o.begin(), o.end(), 0.f); std::fill(o2.begin(), o2.end(), 0.f); s2.renderStrip(ph, true, o.data(), o.size()); s2.renderStrip(ps, false, o.data(), o.size(), false, o2.data()); }
        CHECK(!s2.has(0) && s2.has(1) && s2.count() == 1);
        const int i2 = s2.add("C", tone); CHECK(i2 == 0);                       // l'emplacement est réutilisé : le nouveau pad ne reprend pas la lecture de l'ancien
        for (int k = 0; k < 10; ++k) { std::fill(o.begin(), o.end(), 0.f); s2.renderStrip(ph, true, o.data(), o.size()); }
        CHECK(!s2.pad(0).playing());
    }
    { Soundboard s3(48000.f); std::vector<float> t(100, 0.1f); int n = 0; for (int i = 0; i < 70; ++i) if (s3.add("p" + std::to_string(i), t) >= 0) ++n; CHECK(n == 64); CHECK(s3.add("de trop", t) < 0); }   // 64 sons au plus

    // --- réglages : seuls les vrais pads sont sauvegardés, avec leur destination live ---
    {
        settings::Store st; Soundboard s4(48000.f); std::vector<float> t(4800, 0.1f);
        s4.add("Un", t); s4.add("Deux", t); s4.add("Trois", t); s4.remove(1);
        s4.pad(2).toObs.store(false); s4.pad(2).gainDb.store(-7.f);
        CHECK(s4.count() == 2 && s4.nameOf(2) == "Trois" && !s4.pad(2).toObs.load());
    }

    // --- corps HTTP : lu uniquement pour l'envoi d'un son avec le bon jeton ---
    {
        const std::string body(5000, 'x');
        auto feed = [](std::string data) { auto pos = std::make_shared<std::size_t>(0); return [data, pos](char* b, std::size_t cap) { const std::size_t n = std::min<std::size_t>(std::min<std::size_t>(cap, 1000), data.size() - *pos); std::memcpy(b, data.data() + *pos, n); *pos += n; return static_cast<int>(n); }; };
        const std::string head = "POST /v1/pads/upload?name=a HTTP/1.1\r\nHost: x\r\nX-Soriq-Token: jeton\r\nContent-Length: 5000\r\n\r\n";
        const http::Request ok = http::parse(http::readRaw(feed(head + body), "jeton"));
        CHECK(ok.ok && ok.body.size() == 5000 && ok.query.at("name") == "a");
        const http::Request bad = http::parse(http::readRaw(feed(head + body), "autre"));   // mauvais jeton : le corps n'est pas lu
        CHECK(bad.ok && bad.body.size() < 5000);
        const http::Request other = http::parse(http::readRaw(feed("POST /v1/state HTTP/1.1\r\nX-Soriq-Token: jeton\r\nContent-Length: 5000\r\n\r\n" + body), "jeton"));
        CHECK(other.ok && other.body.size() < 5000);                                           // autre route : jamais de corps
        const http::Request big = http::parse(http::readRaw(feed("POST /v1/pads/upload HTTP/1.1\r\nX-Soriq-Token: jeton\r\nContent-Length: 99999999999\r\n\r\n" + body), "jeton"));
        CHECK(big.ok && big.body.size() < 5000);                                               // trop gros : refusé sans lire
        const http::Request viaQuery = http::parse(http::readRaw(feed("POST /v1/pads/upload?token=jeton&name=b HTTP/1.1\r\nContent-Length: 5000\r\n\r\n" + body), "jeton"));
        CHECK(viaQuery.ok && viaQuery.body.size() == 5000);
    }

    fs::remove_all(root);
    if (failures) { std::printf("%d échec(s).\n", failures); return 1; }
    std::printf("Tous les tests de la bibliothèque de sons passent.\n");
    return 0;
}
