# Soriq pour Elgato Stream Deck et Mirabox Stream Dock

Même plugin, deux paquets : les deux logiciels parlent le même protocole.

| Paquet | Pour | Prérequis |
|---|---|---|
| `Soriq-StreamDeck.streamDeckPlugin` | Elgato Stream Deck (y compris Stream Deck +, molettes) | logiciel Stream Deck 6.4 ou plus |
| `Soriq-StreamDock-Mirabox.zip` | Mirabox Stream Dock (N1, 293, 293V3, etc.) | logiciel Stream Dock 3.10 ou plus |

Le logiciel du deck fournit lui-même Node.js 20 : rien d'autre à installer.

## Installer
- **Elgato** : double-clic sur `Soriq-StreamDeck.streamDeckPlugin`. Stream Deck propose l'installation. La catégorie « Soriq » apparaît dans la liste des actions.
- **Mirabox** : dézippe, puis dans Stream Dock importe le dossier `com.micko.soriq.sdPlugin` (ou copie-le dans le dossier des plugins de Stream Dock), et relance le logiciel.

## Utiliser
1. Lance Soriq (le plugin lit le jeton écrit par le moteur ; si besoin, indique le dossier de Soriq dans « Moteur » du panneau de réglage).
2. Glisse une action sur une touche, choisis la source dans le panneau de réglage.

Dix actions, les mêmes que sur Ulanzi : Fader (touche ou molette), Coupure casque / stream, Volume + / -, Effet (voix nette, anti-bruit, égaliseur, compresseur, voix, réverb, écho, retours casque), Voix (préréglage), Égaliseur de piste, Pad, Pads : tout arrêter, Redémarrer le moteur, Redémarrer l'audio. La touche s'allume quand l'effet est actif et le dit (moteur éteint, jeton introuvable…) si Soriq n’est pas lancé.

## Pour les développeurs
- `src/` : le plugin ; `controller.js`, `fader-logic.js`, `icons.js`, `soriq-client.js` sont copiés du plugin Ulanzi par `sh sync.sh` (un test vérifie qu'ils restent identiques).
- `node build.mjs <dossier>` génère les deux paquets. `npm test` : le vrai plugin face à un faux logiciel de deck et au moteur de test.
