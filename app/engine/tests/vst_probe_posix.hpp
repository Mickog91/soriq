// Examen d'un plugin dans un processus à part, version Linux (les tests et le serveur de test). Le moteur Windows fait la même chose avec CreateProcess.
// Le programme hôte doit appeler vstProbeMainIfRequested(argc, argv) tout au début de main().
#pragma once
#include <sys/wait.h>
#include <unistd.h>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <string>
#include <thread>
#include "../core/vstrack.hpp"

// Si la ligne de commande demande un examen (--vst-probe …), le fait et renvoie vrai (le programme doit alors quitter avec *code).
inline bool vstProbeMainIfRequested(int argc, char** argv, int* code) {
    if (argc >= 8 && std::strcmp(argv[1], "--vst-probe") == 0) {
        *code = soriq::vst::probeMain(argv[2], std::atoi(argv[3]), std::atoi(argv[4]), std::strcmp(argv[5], "-") == 0 ? "" : soriq::settings::dec(argv[5]), 48000.0, argv[6]);
        return true;
    }
    return false;
}

inline std::string vstProbePosix(const std::string& path, int mode, int effect, const std::string& effName, std::string& out, int timeoutMs = 20000) {
    char self[4096]; const ssize_t n = readlink("/proc/self/exe", self, sizeof self - 1); if (n <= 0) return "examen impossible";
    self[n] = 0;
    static std::atomic<int> counter{0};
    const std::string outFile = "/tmp/soriq-probe-" + std::to_string(getpid()) + "-" + std::to_string(counter++) + ".txt";
    ::remove(outFile.c_str());
    const std::string m = std::to_string(mode), e = std::to_string(effect), nm = effName.empty() ? "-" : soriq::settings::enc(effName);
    const pid_t pid = fork();
    if (pid < 0) return "examen impossible";
    if (pid == 0) {
        const char* args[] = {self, "--vst-probe", path.c_str(), m.c_str(), e.c_str(), nm.c_str(), outFile.c_str(), "x", nullptr};
        execv(self, (char* const*)args); _exit(127);
    }
    int status = 0; bool done = false;
    for (int i = 0; i < timeoutMs / 10; ++i) { if (waitpid(pid, &status, WNOHANG) == pid) { done = true; break; } std::this_thread::sleep_for(std::chrono::milliseconds(10)); }
    if (!done) { kill(pid, SIGKILL); waitpid(pid, &status, 0); return "le plugin ne répond pas (plus de " + std::to_string(timeoutMs / 1000) + " s) : abandonné, le moteur n'a pas été touché"; }
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) return "ce plugin plante dès son chargement : refusé (examiné à part, le moteur n'a pas été touché)";
    std::string txt; if (!soriq::vst::readFile(outFile, txt, 1 << 20)) return "résultat d'examen illisible";
    ::remove(outFile.c_str());
    if (txt.compare(0, 4, "ERR\t") == 0) { std::string msg = txt.substr(4); while (!msg.empty() && (msg.back() == '\n' || msg.back() == '\r')) msg.pop_back(); return msg; }
    out = txt; return "";
}
