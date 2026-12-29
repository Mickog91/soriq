#!/bin/sh
# Compile le moteur Windows depuis Linux (mingw-w64). Usage : sh build_engine.sh [sortie.exe]
#   GUI=1 sh build_engine.sh Soriq.exe  : version « application » (sous-système fenêtré, aucune console, mode app toujours actif)
set -e
cd "$(dirname "$0")"
OUT=${1:-/tmp/soriq_engine.exe}
x86_64-w64-mingw32-windres -O coff win/soriq.rc -o /tmp/soriq_res.o
mkdir -p /tmp/soriq_obj /tmp/soriq_vstobj_win && rm -f /tmp/soriq_obj/*.o
for f in celt_lpc denoise kiss_fft pitch rnn rnn_data; do
  x86_64-w64-mingw32-gcc -O2 -c -DTRAINING=0 -w third_party/rnnoise/$f.c -o /tmp/soriq_obj/$f.o
done
# SDK VST3 de Steinberg (MIT, copie réduite dans third_party/vst3sdk) : compilé une fois, gardé en cache tant que le dossier ne change pas
SDK=third_party/vst3sdk
SIG=$(cd $SDK && find . -type f | sort | xargs cksum | cksum | cut -d' ' -f1)
if [ "$(cat /tmp/soriq_vstobj_win/.sig 2>/dev/null)" != "$SIG" ]; then
  rm -f /tmp/soriq_vstobj_win/*.o
  for f in $(cd $SDK && find base pluginterfaces public.sdk -name '*.cpp' ! -name '*_linux.cpp' ! -name '*_mac.mm'); do
    x86_64-w64-mingw32-g++ -std=c++17 -O2 -w -DRELEASE=1 -I$SDK -c $SDK/$f -o /tmp/soriq_vstobj_win/$(echo $f | tr '/' '_').o
  done
  echo "$SIG" > /tmp/soriq_vstobj_win/.sig
fi
rm -f "$OUT"
GUIFLAGS=""; [ -n "$GUI" ] && GUIFLAGS="-mwindows -DSORIQ_GUI"
x86_64-w64-mingw32-g++ -std=c++17 -O2 -Wall -Wextra -DRELEASE=1 -I third_party/signalsmith/stretch/include -I third_party/signalsmith/linear/include -I $SDK $GUIFLAGS -static -static-libgcc -static-libstdc++ -o "$OUT" win/soriq_engine.cpp /tmp/soriq_obj/*.o /tmp/soriq_vstobj_win/*.o /tmp/soriq_res.o \
  -lole32 -loleaut32 -luuid -lavrt -lwinmm -lws2_32 -lmmdevapi -lgdi32 -lgdiplus -lshell32 -luser32 -ladvapi32 -lwinhttp
ls -la "$OUT"
