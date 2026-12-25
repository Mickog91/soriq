#!/bin/sh
# Recopie le cerveau du plugin depuis le plugin Ulanzi (une seule source de vérité) : sh sync.sh
cd "$(dirname "$0")" || exit 1
U=../deck-ulanzi/com.ulanzi.soriq.ulanziPlugin/plugin
for f in controller.js fader-logic.js icons.js soriq-client.js; do cp "$U/$f" "src/$f"; done
echo "cerveau synchronisé depuis le plugin Ulanzi"
