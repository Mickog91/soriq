// Réglage du processeur pour un fil audio temps réel : les nombres « dénormalisés » (très proches de zéro) sont traités comme zéro.
// Sans ça, une queue d'écho ou de réverb, un plugin VST3 ou un filtre qui s'éteint peut coûter 10 à 100 fois plus de calcul
// d'un coup, et dépasser le tampon de 3 ms du casque. À appeler au début de CHAQUE fil audio (le réglage est propre à chaque fil).
#pragma once
#if defined(__SSE__) || defined(_M_X64) || defined(__x86_64__)
#include <xmmintrin.h>
#if defined(__SSE3__) || defined(_M_X64) || defined(__x86_64__)
#include <pmmintrin.h>
#endif
#endif

namespace soriq {

// Renvoie true si le processeur a accepté le réglage (x86 avec SSE).
inline bool flushDenormalsToZero() {
#if defined(__SSE__) || defined(_M_X64) || defined(__x86_64__)
    _MM_SET_FLUSH_ZERO_MODE(_MM_FLUSH_ZERO_ON);
#if defined(__SSE3__) || defined(_M_X64) || defined(__x86_64__)
    _MM_SET_DENORMALS_ZERO_MODE(_MM_DENORMALS_ZERO_ON);
#endif
    return true;
#else
    return false;
#endif
}

}  // namespace soriq
