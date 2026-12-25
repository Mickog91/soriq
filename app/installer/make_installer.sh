#!/bin/sh
# Construit Soriq-Setup-<version>.exe depuis Linux. Prérequis : mingw-w64 et nsis (apt install nsis).
# Usage : sh make_installer.sh [dossier_de_sortie]   (compile d'abord Soriq.exe en version fenêtrée)
set -e
cd "$(dirname "$0")"
OUT=${1:-/tmp}
(cd ../engine && GUI=1 sh build_engine.sh "$OUT/Soriq.exe")
T=../engine/third_party
{ printf "\357\273\277"; echo "Composants libres inclus dans Soriq"; echo
  echo "=== RNNoise (réduction de bruit) ==="; cat $T/rnnoise/COPYING; echo
  echo "=== Signalsmith Stretch (changement de voix) ==="; cat $T/signalsmith/stretch/LICENSE.txt; echo
  echo "=== Signalsmith Linear ==="; cat $T/signalsmith/linear/LICENSE.txt; echo
  echo "=== SDK VST3 de Steinberg (hébergement des plugins VST3) ==="; cat $T/vst3sdk/LICENSE.txt; echo
  echo "=== Bibliothèques du compilateur (MinGW-w64, libstdc++, libgcc) ==="
  echo "Liées statiquement. libstdc++ et libgcc sont sous GPLv3 avec l'exception « GCC Runtime Library Exception »,"
  echo "qui autorise leur utilisation dans un programme sous une autre licence. MinGW-w64 : licence ZPL / domaine public."
} > LICENCES-TIERS.txt
python3 make_art.py
makensis -V2 -DEXE="$OUT/Soriq.exe" soriq.nsi
mv Soriq-Setup-*.exe "$OUT/"
ls -la "$OUT"/Soriq-Setup-*.exe
