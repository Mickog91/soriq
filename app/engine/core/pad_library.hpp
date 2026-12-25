// Bibliothèque de sons du soundboard : le dossier de sons de Soriq, géré depuis la page (v0.38).
// Ajouter un son = la page décode le fichier (WAV, MP3, OGG…) et envoie un WAV ; on le range dans le dossier sous son nom, puis il
// devient un pad à chaud. Renommer / retirer un pad renomme / supprime son fichier. Au lancement suivant, le dossier est relu (pad_loader.hpp).
// Portable (std::filesystem), testé sous Linux avec de vrais fichiers.
#pragma once
#include "lang.hpp"
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include "pad_loader.hpp"

namespace soriq {

// Nom de pad sûr pour un nom de fichier : sans / \ : * ? " < > | ni caractère de contrôle, sans point ni espace aux bouts, 60 caractères au plus.
inline std::string cleanPadName(const std::string& in) {
    std::string t;
    for (unsigned char c : in) {
        if (c < 0x20 || c == 0x7f || c == '/' || c == '\\' || c == ':' || c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|') t += ' ';
        else t += static_cast<char>(c);
    }
    std::string o; bool sp = true;                                  // espaces multiples réduits à un seul, aucun au début
    for (char c : t) { if (c == ' ') { if (!sp) o += ' '; sp = true; } else { o += c; sp = false; } }
    while (!o.empty() && (o.back() == ' ' || o.back() == '.')) o.pop_back();
    while (!o.empty() && (o.front() == '.' || o.front() == ' ')) o.erase(o.begin());
    for (std::size_t k; (k = o.find("..")) != std::string::npos;) o.erase(k, 1);   // jamais de « .. » dans un nom
    // 60 caractères (UTF-8 : on ne coupe jamais au milieu d'un caractère)
    std::size_t chars = 0, cut = o.size();
    for (std::size_t i = 0; i < o.size(); ++i) { if ((static_cast<unsigned char>(o[i]) & 0xC0) != 0x80) { if (++chars > 60) { cut = i; break; } } }
    o = o.substr(0, cut);
    while (!o.empty() && (o.back() == ' ' || o.back() == '.')) o.pop_back();
    // noms réservés de Windows
    std::string low = lowerAscii(o);
    for (const char* r : {"con", "prn", "aux", "nul", "com1", "com2", "com3", "com4", "lpt1", "lpt2", "lpt3"}) if (low == r) o += " son";
    return o;
}

// Ce nom, ou « nom (2) », « nom (3) »… s'il est déjà pris par un autre pad (comparaison sans tenir compte des majuscules : Windows).
inline std::string uniquePadName(const Soundboard& sb, const std::string& base, int exceptId = -1) {
    auto taken = [&](const std::string& n) {
        const std::string l = lowerAscii(n);
        for (std::size_t i = 0; i < sb.size(); ++i) if (sb.has(i) && static_cast<int>(i) != exceptId && lowerAscii(sb.nameOf(i)) == l) return true;
        return false;
    };
    if (!taken(base)) return base;
    for (int k = 2; k < 1000; ++k) { const std::string c = base + " (" + std::to_string(k) + ")"; if (!taken(c)) return c; }
    return base + " (copie)";
}

struct PadOp { bool ok = false; int id = -1; std::string name, error; };

inline std::filesystem::path padFilePath(const std::string& folder, const std::string& name) {
    return std::filesystem::u8path(folder) / std::filesystem::u8path(name + ".wav");
}

// Ajoute un son reçu (octets d'un fichier WAV) : le range dans le dossier et en fait un pad.
inline PadOp addPadFromWav(Soundboard& sb, const std::string& folder, const std::string& rawName, const std::string& bytes) {
    namespace fs = std::filesystem;
    PadOp r;
    if (folder.empty()) { r.error = TR("Pas de dossier de sons.", "No sounds folder."); return r; }
    std::string base = cleanPadName(rawName); if (base.empty()) base = "Son";
    if (bytes.empty()) { r.error = TR("Fichier vide.", "Empty file."); return r; }
    if (bytes.size() > kMaxPadFileBytes) { r.error = TR("Fichier trop gros (plus de 100 Mo).", "File too large (over 100 MB)."); return r; }
    WavResult w = loadWavMono48k(reinterpret_cast<const std::uint8_t*>(bytes.data()), bytes.size());
    if (!w.ok) { r.error = TR("Son illisible : ", "Unreadable sound: ") + w.error; return r; }
    if (sb.count() >= Soundboard::kMaxPads) { r.error = TR("64 pads au maximum : retire-en un d'abord.", "64 pads maximum: remove one first."); return r; }
    const std::string name = uniquePadName(sb, base);
    std::error_code ec; fs::create_directories(fs::u8path(folder), ec);
    const fs::path file = padFilePath(folder, name);
    { std::ofstream out(file, std::ios::binary | std::ios::trunc); out.write(bytes.data(), static_cast<std::streamsize>(bytes.size())); if (!out) { r.error = TR("Impossible d'écrire le son dans le dossier de sons.", "Cannot write the sound to the sounds folder."); std::error_code e2; fs::remove(file, e2); return r; } }
    const int id = sb.add(name, std::move(w.mono));
    if (id < 0) { std::error_code e2; fs::remove(file, e2); r.error = TR("Impossible d'ajouter ce son (vide, ou 64 pads au maximum).", "Cannot add this sound (empty, or 64 pads maximum)."); return r; }
    r.ok = true; r.id = id; r.name = name; return r;
}

inline PadOp renamePad(Soundboard& sb, const std::string& folder, std::size_t id, const std::string& rawName) {
    namespace fs = std::filesystem;
    PadOp r; r.id = static_cast<int>(id);
    if (!sb.has(id)) { r.error = TR("Pad inconnu.", "Unknown pad."); return r; }
    std::string base = cleanPadName(rawName); if (base.empty()) { r.error = TR("Nom vide.", "Empty name."); return r; }
    const std::string old = sb.nameOf(id);
    if (base == old) { r.ok = true; r.name = old; return r; }
    const std::string name = uniquePadName(sb, base, static_cast<int>(id));
    if (!folder.empty()) {
        std::error_code ec; const fs::path from = padFilePath(folder, old), to = padFilePath(folder, name);
        if (fs::exists(from, ec)) { fs::rename(from, to, ec); if (ec) { r.error = TR("Impossible de renommer le fichier du son.", "Cannot rename the sound file."); return r; } }
    }
    sb.rename(id, name);
    r.ok = true; r.name = name; return r;
}

inline PadOp removePad(Soundboard& sb, const std::string& folder, std::size_t id) {
    namespace fs = std::filesystem;
    PadOp r; r.id = static_cast<int>(id);
    if (!sb.has(id)) { r.error = TR("Pad inconnu.", "Unknown pad."); return r; }
    const std::string name = sb.nameOf(id);
    if (!folder.empty()) {
        std::error_code ec; const fs::path file = padFilePath(folder, name);
        if (fs::exists(file, ec)) { fs::remove(file, ec); if (ec) { r.error = TR("Impossible de supprimer le fichier du son.", "Cannot delete the sound file."); return r; } }
    }
    sb.remove(id);
    r.ok = true; r.name = name; return r;
}

}  // namespace soriq
