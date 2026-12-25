// Banc d'essai du coût de chaque effet (sous Linux, un cœur). Compiler : voir code/README.md (rnnoise + signalsmith -I).
#include <chrono>
#include <cstdio>
#include <cmath>
#include <vector>
#include "../core/fx.hpp"
#include "../core/denoise.hpp"
#include "../core/voicechange.hpp"
using namespace soriq;
int main() {
    const float sr = 48000.f; const size_t total = 480000;
    std::vector<float> sig(total); unsigned r = 1; for (size_t i = 0; i < total; ++i) { r = r * 1664525u + 1013904223u; float nz = ((r >> 8) & 0xffff) / 32768.f - 1.f; sig[i] = 0.2f * std::sin(2 * 3.14159f * 180.f * i / sr) * (0.5f + 0.5f * std::sin(i / 9000.f)) + 0.01f * nz; }
    for (size_t bs : {96, 480}) {
        struct Cfg { const char* name; bool nr, voice, comp, echo, rev; };
        Cfg cfgs[] = {{"rien", 0,0,0,0,0},{"voix nette (IA) seule",1,0,0,0,0},{"changeur seul",0,1,0,0,0},{"gate+eq+comp seuls",0,0,1,0,0},{"echo seul",0,0,0,1,0},{"reverb seule",0,0,0,0,1},{"TOUT allume",1,1,1,1,1}};
        for (auto& c : cfgs) {
            VoiceDenoiser nr; nr.init(); VoiceChanger vc; vc.init(sr); FxChain ch; ch.init(sr);
            FxParams fp; fp.gate.on = fp.eq.on = fp.comp.on = c.comp; fp.echo.on = c.echo; fp.rev.on = c.rev; fp.rev.mixPct = 30.f;
            auto v = sig; auto t0 = std::chrono::steady_clock::now();
            for (size_t i = 0; i < total; i += bs) { size_t n = std::min(bs, total - i); float* x = v.data() + i;
                nr.process(x, n, c.nr, 0.8f); vc.process(x, n, c.voice, 6.f, 3.f); ch.process(x, n, fp, kFxCount); ch.ambience(x, n, fp, c.echo, c.rev); }
            double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            std::printf("bloc %3zu | %-24s %7.1f ms / 10 s  = %.2f %% d'un coeur\n", bs, c.name, ms, ms / 100.0);
        }
    }
}
