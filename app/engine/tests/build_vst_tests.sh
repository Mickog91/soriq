#!/bin/sh
# Compile les tests VST3 sous Linux : copie réduite du SDK de Steinberg + hôte Soriq + faux plugins « méchants ».
# Plugins d'exemple (vrais plugins VST3 compilés depuis le SDK de Steinberg, licence MIT) : voir README, section « VST3 ».
#   SORIQ_VST_DIR=/chemin/vers/VST3/Release   (dossier qui contient again-sample-accurate.vst3, mda-vst3.vst3, adelay.vst3 …)
set -e
cd "$(dirname "$0")/.."
SDK=third_party/vst3sdk; OBJ=/tmp/soriq_vst_obj; EVIL=/tmp/soriq_vst_evil
mkdir -p $OBJ $EVIL
if [ ! -f $OBJ/.done ]; then
  rm -f $OBJ/*.o
  for f in $(cd $SDK && find base pluginterfaces public.sdk -name '*.cpp' ! -name '*_win32.cpp' ! -name '*_mac.mm'); do
    g++ -std=c++17 -O2 -w -DRELEASE=1 -I$SDK -c $SDK/$f -o $OBJ/$(echo $f | tr '/' '_').o
  done
  touch $OBJ/.done
fi
for n in crash hang nofactory; do
  mkdir -p $EVIL/$n.vst3/Contents/x86_64-linux
  g++ -shared -fPIC -o $EVIL/$n.vst3/Contents/x86_64-linux/$n.so tests/vst_evil/$n.cpp
done
echo "pas un plugin" > $EVIL/junk.vst3
OUT=${1:-/tmp/vst_tests}; shift || true
g++ -std=c++17 -O1 -g -DRELEASE=1 -Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers -I$SDK -I. "$@" tests/vst_tests.cpp $OBJ/*.o -o $OUT -ldl -pthread
echo "OK : $OUT"
