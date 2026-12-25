// Lecture de fichiers WAV et mise en forme pour le soundboard : tout est converti en MONO, flottant, 48 kHz.
// Portable (travaille sur un tampon mémoire, aucune dépendance Windows) : testé sous Linux avec des fichiers fabriqués.
// Formats lus : PCM entier 8 / 16 / 24 / 32 bits, flottant 32 / 64 bits, mono à 8 canaux (moyenne des canaux),
// en-tête classique ou « extensible ». Les fichiers abîmés sont REFUSÉS avec un message (jamais de plantage).
// Pas de MP3 / OGG ici (voir features.csv).
#pragma once
#include "lang.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace soriq {

struct WavResult {
    bool ok = false;
    std::string error;
    std::vector<float> mono;     // échantillons dans [-1, 1] environ
    int sampleRate = 0, channels = 0, bits = 0; bool isFloat = false;
};

constexpr std::size_t kWavMaxSeconds = 300;   // au-delà, un « pad » n'a plus de sens (et la mémoire suit)

namespace wavdetail {
inline std::uint32_t u32(const std::uint8_t* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | (static_cast<std::uint32_t>(p[3]) << 24); }
inline std::uint16_t u16(const std::uint8_t* p) { return static_cast<std::uint16_t>(p[0] | (p[1] << 8)); }
inline WavResult fail(const std::string& m) { WavResult r; r.error = m; return r; }
}  // namespace wavdetail

inline WavResult parseWav(const std::uint8_t* d, std::size_t size) {
    using namespace wavdetail;
    if (!d || size < 12 || std::memcmp(d, "RIFF", 4) != 0 || std::memcmp(d + 8, "WAVE", 4) != 0) return fail(TR("ce n'est pas un fichier WAV", "this is not a WAV file"));
    int tag = 0, ch = 0, bits = 0, block = 0; std::uint32_t rate = 0; bool haveFmt = false;
    const std::uint8_t* data = nullptr; std::size_t dataLen = 0;
    std::size_t pos = 12;
    while (pos + 8 <= size) {
        const std::uint8_t* c = d + pos; const std::uint32_t len = u32(c + 4);
        const std::size_t body = pos + 8;
        const std::size_t avail = size - body;
        if (std::memcmp(c, "fmt ", 4) == 0) {
            if (len < 16 || avail < 16) return fail(TR("bloc fmt trop court", "fmt chunk too short"));
            tag = u16(d + body); ch = u16(d + body + 2); rate = u32(d + body + 4); block = u16(d + body + 12); bits = u16(d + body + 14);
            if (tag == 0xFFFE) {                                   // « extensible » : le vrai format est dans le sous-type
                if (len < 40 || avail < 40) return fail(TR("bloc fmt extensible trop court", "extensible fmt chunk too short"));
                tag = u16(d + body + 24);
            }
            haveFmt = true;
        } else if (std::memcmp(c, "data", 4) == 0) {
            data = d + body; dataLen = len > avail ? avail : len;  // taille annoncée trop grande (fichier coupé, ou 0xFFFFFFFF) : on lit ce qui existe
            break;
        }
        const std::size_t step = static_cast<std::size_t>(len) + (len & 1);   // les blocs sont alignés sur 2 octets
        if (step > avail) break;
        pos = body + step;
    }
    if (!haveFmt) return fail(TR("bloc fmt absent", "missing fmt chunk"));
    if (!data) return fail(TR("bloc data absent", "missing data chunk"));
    if (ch < 1 || ch > 8) return fail(TR("nombre de canaux non géré (1 à 8)", "unsupported number of channels (1 to 8)"));
    if (rate < 8000 || rate > 384000) return fail(TR("fréquence d'échantillonnage non gérée", "unsupported sample rate"));
    const bool isFloat = tag == 3, isPcm = tag == 1;
    if (!isFloat && !isPcm) return fail(TR("format non géré (seuls PCM et flottant sont lus ; MP3 et compressés non)", "unsupported format (only PCM and float are read; MP3 and compressed formats are not)"));
    if (isPcm && bits != 8 && bits != 16 && bits != 24 && bits != 32) return fail(TR("PCM : profondeur non gérée", "PCM: unsupported bit depth"));
    if (isFloat && bits != 32 && bits != 64) return fail(TR("flottant : profondeur non gérée", "float: unsupported bit depth"));
    const int bytes = bits / 8;
    if (block != ch * bytes) return fail(TR("bloc fmt incohérent", "inconsistent fmt chunk"));
    const std::size_t frames = dataLen / static_cast<std::size_t>(block);
    if (frames == 0) return fail(TR("aucun échantillon", "no samples"));
    if (frames > kWavMaxSeconds * rate) return fail(TR("fichier trop long (5 minutes au maximum)", "file too long (5 minutes maximum)"));

    WavResult r; r.sampleRate = static_cast<int>(rate); r.channels = ch; r.bits = bits; r.isFloat = isFloat;
    r.mono.resize(frames);
    for (std::size_t i = 0; i < frames; ++i) {
        double acc = 0;
        for (int c = 0; c < ch; ++c) {
            const std::uint8_t* p = data + i * block + c * bytes; double v;
            if (isFloat) {
                if (bits == 32) { std::uint32_t u = u32(p); float f; std::memcpy(&f, &u, 4); v = f; }
                else { std::uint64_t u = static_cast<std::uint64_t>(u32(p)) | (static_cast<std::uint64_t>(u32(p + 4)) << 32); double f; std::memcpy(&f, &u, 8); v = f; }
                if (!std::isfinite(v)) v = 0;
            } else if (bits == 8) v = (static_cast<int>(p[0]) - 128) / 128.0;
            else if (bits == 16) v = static_cast<std::int16_t>(u16(p)) / 32768.0;
            else if (bits == 24) { std::int32_t s = (p[0] << 8) | (p[1] << 16) | (static_cast<std::int32_t>(p[2]) << 24); v = (s >> 8) / 8388608.0; }
            else v = static_cast<std::int32_t>(u32(p)) / 2147483648.0;
            acc += v;
        }
        r.mono[i] = static_cast<float>(acc / ch);
    }
    r.ok = true;
    return r;
}

// Rééchantillonnage par sinc fenêtrée (Blackman), à la fois pour monter et pour descendre en fréquence.
// Quand on descend (ex. 96 kHz -> 48 kHz) le noyau s'élargit : les fréquences qui n'existent plus sont filtrées avant, pas repliées.
inline std::vector<float> resampleMono(const std::vector<float>& in, int inRate, int outRate) {
    if (in.empty() || inRate <= 0 || outRate <= 0) return {};
    if (inRate == outRate) return in;
    const double ratio = static_cast<double>(inRate) / outRate;
    const std::size_t outN = static_cast<std::size_t>(std::llround(static_cast<double>(in.size()) / ratio));
    const double scale = std::min(1.0, 1.0 / ratio);           // coupure relative à la fréquence d'entrée
    const double half = 16.0 / scale;                          // demi-largeur du noyau, en échantillons d'entrée
    const double pi = 3.14159265358979323846;
    std::vector<float> out(outN);
    for (std::size_t i = 0; i < outN; ++i) {
        const double t = static_cast<double>(i) * ratio;
        const long lo = static_cast<long>(std::floor(t - half)) + 1, hi = static_cast<long>(std::floor(t + half));
        double acc = 0, wsum = 0;
        for (long j = lo; j <= hi; ++j) {
            const double dx = t - static_cast<double>(j);
            const double x = pi * scale * dx;
            const double sinc = std::fabs(x) < 1e-12 ? 1.0 : std::sin(x) / x;
            const double u = dx / half;
            const double win = std::fabs(u) >= 1.0 ? 0.0 : 0.42 + 0.5 * std::cos(pi * u) + 0.08 * std::cos(2 * pi * u);
            const double w = scale * sinc * win;
            wsum += w;
            if (j >= 0 && j < static_cast<long>(in.size())) acc += w * in[static_cast<std::size_t>(j)];
        }
        out[i] = static_cast<float>(wsum != 0 ? acc / wsum : 0.0);   // noyau normalisé : niveau inchangé ; hors du fichier, les échantillons comptent pour zéro
    }
    return out;
}

// Fichier WAV en mémoire -> mono 48 kHz prêt à jouer.
inline WavResult loadWavMono48k(const std::uint8_t* d, std::size_t size) {
    WavResult r = parseWav(d, size);
    if (!r.ok) return r;
    if (r.sampleRate != 48000) r.mono = resampleMono(r.mono, r.sampleRate, 48000);
    if (r.mono.empty()) { r.ok = false; r.error = TR("fichier trop court", "file too short"); }
    return r;
}

}  // namespace soriq
