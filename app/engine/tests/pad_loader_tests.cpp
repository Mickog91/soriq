// Tests du chargement d'un dossier de sons.  g++ -std=c++17 -O2 -Wall -Wextra -o pad_loader_tests tests/pad_loader_tests.cpp && ./pad_loader_tests
#include <cstdio>
#include "../core/pad_loader.hpp"
using namespace soriq;
namespace fs = std::filesystem;

static int failures = 0;
#define CHECK(c) do{ if(!(c)){ std::printf("ÉCHEC ligne %d : %s\n",__LINE__,#c); ++failures; } }while(0)

using Bytes = std::vector<std::uint8_t>;
static void put32(Bytes& b, std::uint32_t v) { for (int i = 0; i < 4; ++i) b.push_back((v >> (8 * i)) & 255); }
static void put16(Bytes& b, std::uint16_t v) { b.push_back(v & 255); b.push_back(v >> 8); }
static Bytes wav16(int rate, std::size_t frames) {
    Bytes d; for (std::size_t i = 0; i < frames; ++i) put16(d, (std::uint16_t)(std::int16_t)(8000 * std::sin(2 * 3.14159265 * 440 * i / rate)));
    Bytes b; for (char c : std::string("RIFF")) b.push_back(c); put32(b, 36 + (std::uint32_t)d.size()); for (char c : std::string("WAVEfmt ")) b.push_back(c);
    put32(b, 16); put16(b, 1); put16(b, 1); put32(b, rate); put32(b, rate * 2); put16(b, 2); put16(b, 16); for (char c : std::string("data")) b.push_back(c); put32(b, (std::uint32_t)d.size());
    b.insert(b.end(), d.begin(), d.end()); return b;
}
static void write(const fs::path& p, const Bytes& b) { std::ofstream o(p, std::ios::binary); o.write((const char*)b.data(), (std::streamsize)b.size()); }

int main() {
    const fs::path root = fs::temp_directory_path() / "soriq_pad_test"; fs::remove_all(root); fs::create_directories(root / "dossier");
    const fs::path d = root / "dossier";
    write(d / "b.wav", wav16(44100, 22050));                       // 0,5 s à 44,1 kHz : doit sortir à 48 kHz, 0,5 s
    write(d / "A.WAV", wav16(48000, 4800));                        // extension en majuscules
    write(d / "é accentué.wav", wav16(48000, 2400));
    write(d / "notes.mp3", wav16(48000, 100));                     // pas un .wav : ignoré sans bruit
    write(d / "texte.txt", {'h', 'i'});
    { Bytes mp3 = wav16(48000, 100); mp3[20] = 0x55; mp3[21] = 0; write(d / "d.wav", mp3); }   // MP3 déguisé en WAV (format 0x55) : refusé avec message
    write(d / "vide.wav", {});
    write(d / "casse.wav", {'R', 'I', 'F', 'F', 1, 2, 3});
    fs::create_directories(d / "dossier.wav");                     // un dossier qui s'appelle « .wav » : ignoré
    { std::ofstream o(d / "enorme.wav", std::ios::binary); o.seekp(101ll * 1024 * 1024); o.put(0); }   // 101 Mo (fichier creux) : refusé avant lecture

    Soundboard sb;
    PadLoadReport r = loadPadsFromFolder(sb, d.string());
    CHECK(!r.unreadable);
    CHECK(r.loaded == 3 && sb.size() == 3);
    CHECK(sb.size() == 3 && sb.pad(0).name == "A" && sb.pad(1).name == "b" && sb.pad(2).name == "é accentué");   // ordre alphabétique sans tenir compte des majuscules
    CHECK(sb.size() == 3 && std::fabs(sb.pad(1).seconds() - 0.5) < 0.001);                                       // 44,1 kHz -> 48 kHz : même durée
    CHECK(sb.size() == 3 && std::fabs(sb.pad(0).seconds() - 0.1) < 0.001);
    auto has = [&](const char* needle) { for (const auto& m : r.messages) if (m.find(needle) != std::string::npos) return true; return false; };
    CHECK(has("Pad ignoré : d (") && has("MP3"));
    CHECK(has("Pad ignoré : vide (") && has("Pad ignoré : casse (") && has("Pad ignoré : enorme (plus de 100 Mo)"));
    CHECK(r.messages.size() == 4);                                                                               // rien pour .mp3, .txt et le dossier

    // dossier vide, dossier absent, « dossier » qui est en fait un fichier
    fs::create_directories(root / "vide");
    { Soundboard s; auto e = loadPadsFromFolder(s, (root / "vide").string()); CHECK(!e.unreadable && e.loaded == 0 && e.messages.empty()); }
    { Soundboard s; auto e = loadPadsFromFolder(s, (root / "nexiste-pas").string()); CHECK(e.unreadable && e.loaded == 0); }
    { Soundboard s; auto e = loadPadsFromFolder(s, (d / "b.wav").string()); CHECK(e.unreadable); }
    // plus de 64 fichiers : les 64 premiers, avec un message
    fs::create_directories(root / "beaucoup");
    for (int i = 0; i < 70; ++i) { char n[32]; std::snprintf(n, sizeof n, "p%03d.wav", i); write(root / "beaucoup" / n, wav16(48000, 480)); }
    { Soundboard s; auto e = loadPadsFromFolder(s, (root / "beaucoup").string()); CHECK(e.loaded == 64 && s.size() == 64 && s.pad(0).name == "p000" && s.pad(63).name == "p063"); CHECK(e.messages.size() == 1 && e.messages[0].find("64 pads") != std::string::npos); }
    fs::remove_all(root);
    if (failures) { std::printf("%d échec(s)\n", failures); return 1; }
    std::printf("Tous les tests de chargement de pads passent.\n");
    return 0;
}
