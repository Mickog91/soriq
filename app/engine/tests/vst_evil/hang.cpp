// Faux plugin qui ne rend jamais la main au chargement.
#include <unistd.h>
extern "C" bool ModuleEntry(void*) { for (;;) sleep(1); return true; }
extern "C" void* GetPluginFactory() { return nullptr; }
