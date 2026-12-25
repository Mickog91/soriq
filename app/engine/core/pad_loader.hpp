// Charge les sons d'un dossier dans le soundboard : un pad par fichier .wav (ordre alphabétique, 64 au maximum).
// Portable (std::filesystem) : testé sous Linux avec de vrais fichiers. Un fichier abîmé est signalé et ignoré, jamais bloquant.
#pragma once
#include "lang.hpp"
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#include "soundboard.hpp"
#include "wav.hpp"

namespace soriq {

struct PadLoadReport {
    std::size_t loaded = 0;
    bool unreadable = false;               // le dossier n'existe pas ou ne se lit pas
    std::vector<std::string> messages;     // une ligne par fichier ignoré, à afficher
};

constexpr std::uintmax_t kMaxPadFileBytes = 100u * 1024u * 1024u;

inline std::string lowerAscii(std::string s) { std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); }); return s; }

inline PadLoadReport loadPadsFromFolder(Soundboard& sb, const std::string& folder) {
    namespace fs = std::filesystem;
    PadLoadReport rep;
    std::error_code ec;
    std::vector<fs::path> files;
    for (fs::directory_iterator it(fs::path(folder), ec), end; !ec && it != end; it.increment(ec)) {
        std::error_code e2;
        if (it->is_regular_file(e2) && !e2 && lowerAscii(it->path().extension().string()) == ".wav") files.push_back(it->path());
    }
    if (ec) { rep.unreadable = true; return rep; }
    std::sort(files.begin(), files.end(), [](const fs::path& a, const fs::path& b) { return lowerAscii(a.filename().string()) < lowerAscii(b.filename().string()); });
    for (const auto& f : files) {
        const std::string nm = f.stem().u8string();
        std::error_code e3; const std::uintmax_t sz = fs::file_size(f, e3);
        if (e3) { rep.messages.push_back(TR("Pad ignoré : ", "Pad skipped: ") + nm + TR(" (fichier illisible)", " (unreadable file)")); continue; }
        if (sz > kMaxPadFileBytes) { rep.messages.push_back(TR("Pad ignoré : ", "Pad skipped: ") + nm + TR(" (plus de 100 Mo)", " (over 100 MB)")); continue; }
        std::ifstream in(f, std::ios::binary);
        std::vector<std::uint8_t> bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        WavResult w = loadWavMono48k(bytes.data(), bytes.size());
        if (!w.ok) { rep.messages.push_back(TR("Pad ignoré : ", "Pad skipped: ") + nm + " (" + w.error + ")"); continue; }
        if (sb.add(nm, std::move(w.mono)) < 0) { rep.messages.push_back(TR("Pad ignoré : ", "Pad skipped: ") + nm + TR(" (64 pads au maximum)", " (64 pads maximum)")); break; }
        ++rep.loaded;
    }
    return rep;
}

}  // namespace soriq
