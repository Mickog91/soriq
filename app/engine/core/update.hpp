// Mise à jour depuis l'application : télécharge l'installeur de la release GitHub, vérifie son empreinte, le lance.
// Rien ne part sans un clic dans la page, et l'adresse est fixée ici : la page ne choisit que le numéro de version.
// Partie portable (testée sous Linux) ; le téléchargement et le lancement Windows sont dans win/updater.hpp.
#pragma once
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include "http_lite.hpp"
#include "lang.hpp"

namespace soriq { namespace update {

constexpr const char* kBaseUrl = "https://github.com/Mickog91/soriq/releases/download/";
constexpr uint64_t kMaxSums = 64 * 1024, kMaxSetup = 64 * 1024 * 1024;

// « 0.70 » ou « 0.70.1 » → un nombre comparable ; 0 si ce n'est pas un numéro de version.
inline uint64_t verNum(const std::string& v) {
    uint64_t part[3] = {0, 0, 0}; size_t n = 0, digits = 0;
    for (char c : v) {
        if (c >= '0' && c <= '9') { if (++digits > 4) return 0; part[n] = part[n] * 10 + static_cast<uint64_t>(c - '0'); }
        else if (c == '.' && digits && n < 2) { ++n; digits = 0; }
        else return 0;
    }
    if (!digits || n < 1) return 0;
    return part[0] * 100000000ull + part[1] * 10000ull + part[2];
}

class Sha256 {
public:
    void add(const void* data, size_t n) {
        const uint8_t* p = static_cast<const uint8_t*>(data); total_ += n;
        while (n) {
            const size_t k = 64 - used_ < n ? 64 - used_ : n; std::memcpy(buf_ + used_, p, k); used_ += k; p += k; n -= k;
            if (used_ == 64) { block(); used_ = 0; }
        }
    }
    std::string hex() {   // à appeler une seule fois
        const uint64_t bits = total_ * 8; const uint8_t one = 0x80, zero = 0; add(&one, 1); while (used_ != 56) add(&zero, 1);
        uint8_t len[8]; for (int i = 0; i < 8; ++i) len[i] = static_cast<uint8_t>(bits >> (56 - 8 * i));
        add(len, 8);
        char out[65]; for (int i = 0; i < 8; ++i) std::snprintf(out + 8 * i, 9, "%08x", static_cast<unsigned>(h_[i]));
        return std::string(out, 64);
    }
private:
    static uint32_t rot(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }
    void block() {
        static const uint32_t k[64] = {
            0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
            0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
            0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
            0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
        uint32_t w[64];
        for (int i = 0; i < 16; ++i) w[i] = (uint32_t(buf_[4 * i]) << 24) | (uint32_t(buf_[4 * i + 1]) << 16) | (uint32_t(buf_[4 * i + 2]) << 8) | uint32_t(buf_[4 * i + 3]);
        for (int i = 16; i < 64; ++i) w[i] = w[i - 16] + (rot(w[i - 15], 7) ^ rot(w[i - 15], 18) ^ (w[i - 15] >> 3)) + w[i - 7] + (rot(w[i - 2], 17) ^ rot(w[i - 2], 19) ^ (w[i - 2] >> 10));
        uint32_t v[8]; std::memcpy(v, h_, sizeof v);
        for (int i = 0; i < 64; ++i) {
            const uint32_t t1 = v[7] + (rot(v[4], 6) ^ rot(v[4], 11) ^ rot(v[4], 25)) + ((v[4] & v[5]) ^ (~v[4] & v[6])) + k[i] + w[i];
            const uint32_t t2 = (rot(v[0], 2) ^ rot(v[0], 13) ^ rot(v[0], 22)) + ((v[0] & v[1]) ^ (v[0] & v[2]) ^ (v[1] & v[2]));
            v[7] = v[6]; v[6] = v[5]; v[5] = v[4]; v[4] = v[3] + t1; v[3] = v[2]; v[2] = v[1]; v[1] = v[0]; v[0] = t1 + t2;
        }
        for (int i = 0; i < 8; ++i) h_[i] += v[i];
    }
    uint32_t h_[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    uint8_t buf_[64] = {0}; size_t used_ = 0; uint64_t total_ = 0;
};

inline std::string sha256(const std::string& s) { Sha256 h; h.add(s.data(), s.size()); return h.hex(); }

// Empreinte d'un fichier dans un SHA256SUMS.txt (« <64 hexa>  nom » ou « <64 hexa> *nom ») ; vide si absent ou mal formé.
inline std::string sumFor(const std::string& sums, const std::string& file) {
    size_t a = 0;
    while (a < sums.size()) {
        size_t b = sums.find('\n', a); if (b == std::string::npos) b = sums.size();
        std::string line = sums.substr(a, b - a); a = b + 1;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.size() < 66 || line[64] != ' ' || (line[65] != ' ' && line[65] != '*') || line.substr(66) != file) continue;
        std::string h = line.substr(0, 64);
        for (char& c : h) { if (c >= 'A' && c <= 'F') c = static_cast<char>(c - 'A' + 'a'); if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return ""; }
        return h;
    }
    return "";
}

struct Env {
    std::string current;                 // version installée
    std::string base = kBaseUrl;
    // Télécharge `url` (au plus `max` octets) dans `out` ; progress(reçus, total ou 0) renvoie faux pour abandonner.
    std::function<bool(const std::string& url, uint64_t max, std::string& out, const std::function<bool(uint64_t, uint64_t)>& progress)> fetch;
    std::function<bool(const std::string& name, const std::string& data)> install;   // écrit l'installeur et le lance ; vrai s'il a démarré
    std::function<void()> quit;          // ferme Soriq pour que l'installeur remplace le programme
    int graceMs = 2500;                  // le temps de lire à l’écran que la fenêtre va se fermer, avant que le moteur parte
};

class Updater {
public:
    explicit Updater(Env env) : env_(std::move(env)) {}
    Updater(const Updater&) = delete;
    Updater& operator=(const Updater&) = delete;
    ~Updater() { abort_ = true; if (worker_.joinable()) worker_.join(); }

    std::string json() {
        std::lock_guard<std::mutex> g(mx_);
        return std::string("{\"state\":\"") + state_ + "\",\"percent\":" + std::to_string(percent_) + ",\"version\":\"" + version_ + "\",\"message\":\"" + http::jsonEscape(message_) + "\"}";
    }

    // GET /v1/app/update : où en est-on ; POST /v1/app/update?v=0.71 : télécharger et installer cette version.
    std::pair<int, std::string> handle(const http::Request& r) {
        if (r.method == "GET") return {200, json()};
        if (r.method != "POST") return fail(405, TR("GET ou POST seulement", "GET or POST only"));
        const auto it = r.query.find("v");
        const std::string v = it == r.query.end() ? std::string() : it->second;
        if (!verNum(v)) return fail(400, TR("numéro de version invalide", "invalid version number"));
        if (verNum(v) <= verNum(env_.current)) return fail(400, TR("cette version n’est pas plus récente que la tienne", "this version is not newer than yours"));
        {
            std::lock_guard<std::mutex> g(mx_);
            if (busy_) return {409, std::string("{\"error\":\"") + TR("mise à jour déjà en cours", "an update is already running") + "\"}"};
            busy_ = true; state_ = "download"; percent_ = 0; version_ = v; message_.clear();
        }
        if (worker_.joinable()) worker_.join();   // un essai précédent terminé par un échec
        worker_ = std::thread([this, v] { run(v); });
        return {200, json()};
    }

private:
    static std::pair<int, std::string> fail(int status, const std::string& m) { return {status, "{\"error\":\"" + http::jsonEscape(m) + "\"}"}; }
    void set(const char* state, const std::string& message = "") { std::lock_guard<std::mutex> g(mx_); state_ = state; message_ = message; if (std::strcmp(state, "failed") == 0) busy_ = false; }

    void run(const std::string& v) {
        const std::string name = "Soriq-Setup-" + v + ".exe", dir = env_.base + "v" + v + "/";
        const char* netFail = TR("Téléchargement impossible. Vérifie ta connexion, ou passe par la page de téléchargement.", "Download failed. Check your connection, or use the download page.");
        std::string sums, data;
        const auto alive = [this](uint64_t, uint64_t) { return !abort_.load(); };
        if (!env_.fetch(dir + "SHA256SUMS.txt", kMaxSums, sums, alive)) return set("failed", netFail);
        const std::string want = sumFor(sums, name);
        if (want.empty()) return set("failed", TR("Cette release ne donne pas d’empreinte pour l’installeur. Rien n’a été installé.", "This release has no checksum for the installer. Nothing was installed."));
        const bool got = env_.fetch(dir + name, kMaxSetup, data, [this](uint64_t done, uint64_t total) {
            if (total) { std::lock_guard<std::mutex> g(mx_); percent_ = static_cast<int>(done >= total ? 100 : done * 100 / total); }
            return !abort_.load(); });
        if (!got) return set("failed", netFail);
        if (data.size() < 2 || data.compare(0, 2, "MZ") != 0 || sha256(data) != want)
            return set("failed", TR("Le fichier téléchargé ne correspond pas à la release. Rien n’a été installé.", "The downloaded file does not match the release. Nothing was installed."));
        if (abort_) return set("failed", netFail);
        { std::lock_guard<std::mutex> g(mx_); percent_ = 100; }
        set("install");
        for (int waited = 0; waited < env_.graceMs && !abort_; waited += 50) std::this_thread::sleep_for(std::chrono::milliseconds(50));
        if (abort_) return set("failed", netFail);
        if (!env_.install(name, data)) return set("failed", TR("Windows ou ton antivirus a bloqué l’installeur. Passe par la page de téléchargement.", "Windows or your antivirus blocked the installer. Use the download page."));
        if (env_.quit) env_.quit();
    }

    Env env_;
    std::mutex mx_;
    std::string state_ = "idle", version_, message_;
    int percent_ = 0;
    bool busy_ = false;
    std::atomic<bool> abort_{false};
    std::thread worker_;
};

}}  // namespace soriq::update
