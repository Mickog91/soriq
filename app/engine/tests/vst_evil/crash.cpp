// Faux plugin qui plante dès qu'on le charge (pour vérifier que l'examen à part protège le moteur).
extern "C" bool ModuleEntry(void*) { *(volatile int*)0 = 1; return true; }
extern "C" void* GetPluginFactory() { return nullptr; }
