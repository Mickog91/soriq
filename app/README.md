# Code de la console (Soriq)

**Soriq** : « Chaque voix à sa place. »
La console de mixage simple pour streamers : retour casque sans décalage, VST3 et soundboard.

| dossier | contenu | état |
| --- | --- | --- |
| `engine/core/` | noyau portable : calcul de latence, repère « Écoute », rattrapage de dérive entre deux horloges | testé (voir ci-dessous) |
| `engine/tests/` | tests du noyau | passent sous Linux (g++ 13) |
| `spike0/` | programme Windows de mesure de la latence réelle (WASAPI) | **compile** (mingw-w64) ; **jamais lancé** sur un vrai PC |

## Langues (français, anglais)

Le français reste la langue d'écriture. L'anglais est ajouté ainsi :

- **Page** : `engine/ui/en.json` associe chaque texte français à sa traduction. `engine/tools/ui_en.js` fabrique la page anglaise et s'arrête en listant les textes non traduits.
- **Moteur, menu, messages** : `TR("français", "English")` (ou `TRW` pour les chaînes Windows), voir `engine/core/lang.hpp`.
- **Installeur** : `LangString` dans `installer/soriq.nsi`.

Après un changement de `ui/index.html` ou de `ui/en.json` :

```bash
cd engine && (cd tools && npm ci) && python3 tools/embed_ui.py   # réécrit core/ui_page.hpp, les deux langues
```

## Tests du noyau

```bash
g++ -std=c++17 -O2 -Wall -Wextra -o core_tests engine/tests/core_tests.cpp && ./core_tests
```

Ce que couvrent les tests : conversions image → ms, seuils bon/moyen/élevé, placement automatique du repère « Écoute » (effet lent, bypass, effet de confort, seuil exact, chaîne vide), et une simulation de dérive entre deux horloges (0, ±50, ±100, ±300 ppm, avec et sans gigue de ±0,3 ms, 10 minutes simulées chacune).

Ce qu'ils ne couvrent PAS : de vrais pilotes audio, de vrais plugins VST3, le temps réel de Windows. La simulation suppose des horloges parfaitement régulières à la dérive près et une gigue uniforme.

## Tests des effets natifs (v0.5)

```bash
g++ -std=c++17 -O2 -Wall -Wextra -o fx_tests engine/tests/fx_tests.cpp && ./fx_tests
```

Gate, égaliseur, compresseur, limiteur, chaîne et repère « Écoute », mesurés sur de vrais signaux (sinus, bruit, rafales). Le moteur Windows (`engine/win/soriq_engine.cpp`) les branche mais n'a jamais tourné sous Windows.

## Tests du soundboard (v0.6)

```bash
cd app
for t in wav soundboard pad_loader; do g++ -std=c++17 -O2 -Wall -Wextra -fsanitize=address,undefined -o /tmp/${t}_tests engine/tests/${t}_tests.cpp && /tmp/${t}_tests; done
```

Plugin Ulanzi (Node 20, serveur de test compilé d'abord) :

```bash
g++ -std=c++17 -O2 -pthread -o /tmp/api_server_linux engine/tests/api_server_linux.cpp
cd deck-ulanzi/com.ulanzi.soriq.ulanziPlugin && npm install && node --test test/
node test/inspector.chromium.mjs     # panneaux de réglage dans un vrai navigateur (Playwright)
```

## Spike 0 (à lancer sur le PC de Mike)

Voir `spike0/LISEZ-MOI.md`.

## Reconstruire spike0.exe

Sous Windows (MSYS2 / mingw-w64) :

```bash
g++ -std=c++17 -O2 -static -static-libgcc -static-libstdc++ -o spike0.exe spike0/spike0.cpp -lole32 -loleaut32 -luuid -lavrt -lwinmm
```

Sous Linux avec le compilateur croisé (`g++-mingw-w64-x86-64-posix`) : même commande avec `x86_64-w64-mingw32-g++`.

## Page « Vue Simple » servie par le moteur (v0.7)

```bash
cd app/engine && python3 tools/embed_ui.py        # regénère core/ui_page.hpp (page + CSP à empreintes) après toute modif de ui/index.html
g++ -std=c++17 -O2 -pthread -o /tmp/api_server_linux tests/api_server_linux.cpp
cd ../../e2e && CHROMIUM_PATH=<chemin de chrome> SERVER=/tmp/api_server_linux node --test soriq-ui.test.mjs
```
14 tests dans un vrai Chromium (dont la voix nette) (affichage, curseurs, effets, pads, limiteur, calibration, sécurité inter-sites et rebinding DNS, accessibilité axe, mobile). Le serveur de test Linux contient un réglage de niveau (`/test/level?v=`) qui n'existe que là.

## Voix nette (anti-bruit par réseau de neurones) — v0.8

Sur le chemin stream seulement (le casque reste instantané ; +20 ms sur le stream). Moteur : RNNoise v0.1.1 (BSD-3, `engine/third_party/rnnoise/`, texte de licence `COPYING` à conserver), enveloppé dans `engine/core/denoise.hpp`.

```bash
cd app/engine
# tests du filtre (objets RNNoise compilés à part, une fois)
mkdir -p /tmp/rnbuild2 && for f in third_party/rnnoise/*.c; do gcc -O2 -c -DTRAINING=0 -w -o /tmp/rnbuild2/$(basename $f .c).o $f; done
g++ -std=c++17 -O2 -Wall -Wextra -o /tmp/denoise_tests tests/denoise_tests.cpp /tmp/rnbuild2/*.o && /tmp/denoise_tests
# moteur Windows (compilateur croisé) : RNNoise + moteur d'un coup
sh build_engine.sh /tmp/soriq_engine.exe
```
Console du moteur : touche `n` = voix nette allumée/éteinte. Page : bouton « Voix nette (IA) » + curseur « Force voix nette IA (%) ». API : `POST /v1/sources/{id}/fx?nr_on=toggle&nr_amount_pct=80`.

Plugin Ulanzi v0.3 : nouvelle action « Effet » (voix nette, anti-bruit, égaliseur, compresseur) qui s'allume quand l'effet est actif. Tests : `node --test test/` (38) + `node test/inspector.chromium.mjs`.

## Réverbération — v0.9

Classe `Reverb` dans `engine/core/fx.hpp` (Freeverb, domaine public), appelée après la chaîne d'effets sur chaque chemin ; elle ADDITIONNE l'écho à la voix directe (aucun retard).

```bash
cd app/engine && g++ -std=c++17 -O2 -Wall -Wextra -fsanitize=address,undefined -o /tmp/reverb_tests tests/reverb_tests.cpp && /tmp/reverb_tests
```
Console : `r` = réverb. API : `POST /v1/sources/{id}/fx?reverb_on=toggle&reverb_mix_pct=25&reverb_size_pct=50&reverb_damp_pct=50&reverb_predelay_ms=0`. (v0.10 : l'ancien interrupteur « réverb casque » est supprimé, voir plus bas.)

## Changeur de voix, écho, pré-délai, types de salle — v0.10

Principe : **chaque effet allumé s'entend dans le stream**. Un seul interrupteur facultatif par source, `fx_monitor_on` (« m'entendre avec écho et réverb »), les ajoute aussi au casque ; la voix directe y reste instantanée et le changeur de voix n'y est jamais.

- `engine/core/fx.hpp` : `Echo` (tampon 1,1 s, délai qui glisse, filtre dans la boucle de retour), pré-délai dans `Reverb` (0–200 ms), `FxChain::ambience()` (écho puis réverb), `VoiceParams`, `EchoParams`, `ReverbParams`.
- `engine/core/voicechange.hpp` : `VoiceChanger` (Signalsmith Stretch, licence MIT, vendored dans `engine/third_party/signalsmith/`) ; stream seulement, +50 ms quand il est allumé, aucun retard ni calcul éteint. Ordre sur le stream : voix nette → changeur → gate/égaliseur/compresseur → écho → réverb.
- API : `echo_on`, `echo_time_ms` 20–1000, `echo_feedback_pct` 0–90, `echo_mix_pct`, `echo_damp_pct`, `voice_on`, `voice_pitch_st` ±12, `voice_formant_st` ±6, `reverb_predelay_ms` 0–200, `fx_monitor_on`.
- Console du moteur : `v` voix, `p` préréglage suivant (femme → homme grave → très grave), `o` écho, `r` réverb, `h` « m'entendre ».
- Plugin Ulanzi v0.5 : l'action « Effet » propose voix, réverb, écho et « m'entendre » ; nouvelle action « Voix (préréglage) ».

```bash
cd app/engine
INC="-I third_party/signalsmith/stretch/include -I third_party/signalsmith/linear/include"
g++ -std=c++17 -O2 -Wall -Wextra -fsanitize=address,undefined $INC -o /tmp/vc_ok tests/voicechange_tests.cpp && /tmp/vc_ok
g++ -std=c++17 -O2 -Wall -Wextra -fsanitize=address,undefined -o /tmp/reverb_tests tests/reverb_tests.cpp && /tmp/reverb_tests   # réverb + pré-délai + écho
sh build_engine.sh /tmp/soriq_engine.exe    # ajoute déjà les -I de Signalsmith
```
Licences tierces à garder avec le programme : RNNoise (BSD 3 clauses, `third_party/rnnoise/COPYING`), Signalsmith Stretch et Linear (MIT, `third_party/signalsmith/*/LICENSE.txt`).

## v0.11 : écoute de la voix changée au casque + charge mesurée

- `fx_voice_monitor_on` (API) / touche console `w` / bouton « M'entendre avec ma voix changée » : le casque reçoit la voix transformée À LA PLACE de la voix directe (instance `voiceH` du changeur), donc +50 ms dans le casque tant que le changeur est allumé. Indépendant de « m'entendre avec écho et réverb » (`fx_monitor_on`). La règle « qui entend quoi » est dans `core/fx.hpp` (`headHearsVoice/Echo/Reverb`, `streamHearsVoice`) et testée sur les 32 combinaisons.
- État : `load` = `{head_pct, stream_pct, process_pct}` (temps passé à calculer dans chaque fil audio et CPU du processus, en % d'un cœur, mesuré chaque seconde par le moteur) ; affiché dans la page (section Sorties) et dans la console.
- Banc d'essai de coût : `engine/tests/bench_cost.cpp` (mesures du 05/12 : tout allumé ≈ 2,5 % d'un cœur sous Linux).


## v0.11b : moins de CPU à vide (affichage console)
Relevés de Mike (Ryzen 7 7800X3D) : tout éteint, casque 1,1 % + stream 0,2 % mais « moteur » 6,2 % d'un cœur ; tout allumé 12 % (0,9 % du PC dans le Gestionnaire).
Les fils audio ne pèsent que ~1,3 % ; le reste (~5 %) vient d'ailleurs. Hypothèse : la ligne d'état de la console était réécrite 16 fois par seconde (écriture console coûteuse sous Windows).
Correctif : rafraîchissement 4 fois par seconde (ou aussitôt après une touche). Non vérifié sous Windows : à confirmer par un nouveau relevé « tout éteint ».

## v0.11c : compteur de charge lissé
Relevé après v0.11b (tout éteint) : « total » entre 3 et 11 % d'un cœur (soit ~0,2–0,7 % du PC). La mesure saute parce que Windows ne compte le temps CPU d'un processus qu'à ~15 ms près. Correctif : moyenne glissante (~5 s) sur les trois chiffres du compteur. Le moteur n'est pas jugé lourd (0,9 % du PC tout allumé).

## v0.12 : Vue Avancée
Même page, même moteur (aucun changement d'API) : bouton « Vue Avancée » en haut (choix retenu dans le navigateur).
- Table de mixage : une tranche par source (VU-mètre d'entrée, faders verticaux Casque et Stream, double-clic = 0 dB, coupures séparées) + tranche « Sorties » (VU-mètres écrits, limiteur, plafond, charge).
- Routage : tableau sources × (Casque, Stream).
- Effets dans l'ordre du signal : voix nette → changeur → anti-bruit → égaliseur → compresseur → écho → réverb, chacun avec « Marche » et TOUS ses réglages de l'API (attaque, relâchement, atténuation du gate, fréquence des médiums, attaque/relâchement du compresseur…), préréglages de voix/salle/écho, deux « m'entendre ».
- Le Soundboard est déplacé (pas dupliqué) dans la vue active.
- Limites : 2 sorties seulement, pas de solo/mono, pas de fenêtre dédiée, design à peaufiner à la fin.
Tests : `cd e2e && CHROMIUM_PATH=… SERVER=/tmp/api_server_linux node --test soriq-ui.test.mjs` (28 tests).


## v0.13 : sources ajoutées à chaud (applications, jeux, périphériques)

Dans la page (Vue Simple et Vue Avancée) : « Ajouter une source » → une application ou un jeu (liste des programmes qui ont une session audio) ou un périphérique d'entrée. Chaque source ajoutée a ses réglages « Je l'entends » (casque) et « Le stream l'entend », ses coupures, et un bouton « Retirer ».

Moteur :
- une application est captée par processus (API Windows « Process Loopback », Windows 10 version 2004 ou plus récent) : on reçoit son son avant ta sortie Windows ; elle continue de jouer sur sa propre sortie ;
- un périphérique est lu en partagé (48 kHz flottant, conversion par Windows sinon) ;
- les sources ajoutées sont dans une table de taille fixe lue par les fils casque et stream ; un retrait coupe en fondu (50 ms) puis les fils la sautent ; son numéro n'est jamais réutilisé ;
- quand une application se tait, Windows n'envoie plus de données : le moteur pose du silence au rythme de l'horloge pour que la file ne se vide pas ;
- garde anti-boucle : l'entrée « CABLE Output » est refusée quand le stream part vers « CABLE In ».

API : `GET /v1/devices`, `GET /v1/apps`, `POST /v1/sources/add?kind=app|device&key=…&name=…`, `POST /v1/sources/N/remove`. `/v1/state` donne `kind` et `removable` pour chaque source.

Tests : `core_tests` (API + garde), 36 tests Chromium (`cd e2e && … node --test soriq-ui.test.mjs`), serveur de test avec faux annuaire (Spotify, Discord, DeadByDaylight refusé, 2 périphériques). Le moteur compile (`sh build_engine.sh`) mais n'a PAS été lancé sur Windows : voir test-plan.md D-12 à D-18.

## v0.14 : logo des applications et renommage
- `core/png.hpp` : encodeur PNG (RGBA, deflate « stocké ») + base64, sans dépendance ; testé en aller-retour avec un décodeur indépendant.
- API : `GET /v1/sources/{id}/icon` (JSON `{"icon":"data:image/png;base64,…"}`), `has_icon` dans l'état, `icon` dans `/v1/apps`, `POST /v1/sources/{id}/rename?name=…` (1 à 64 octets UTF-8, sans caractère de contrôle, espaces de bord retirés ; valable pour toutes les sources).
- Page : la CSP gagne `img-src data:` (rien d'externe) ; logo 24 px devant chaque application, pastille avec la première lettre en repli ; bouton « Renommer » (champ à la place du titre, Entrée ou clic ailleurs valide, Échap annule) dans les deux vues.
- Windows : l'icône du `.exe` du processus (`SHGetFileInfoW` → `GetDIBits` → PNG), mémorisée par chemin. Compilée, non testée sur Windows. Limite : une appli du Store peut donner une icône générique.
- Limite connue : les noms changés et les sources ajoutées ne survivent pas à un redémarrage du moteur (pas encore de sauvegarde des réglages).
- Pictogrammes : devinés par la page d'après le nom d'origine (`orig_name` dans l'état, fixé au premier renommage) : micro, casque, enceinte, câble virtuel, ligne, webcam, écran, carte son, signal de test, soundboard. Tracés SVG propres au projet, sans image externe.

## v0.15 : sauvegarde des réglages
- `core/settings.hpp` : le fichier `soriq-reglages.txt` (à côté du .exe, ou `--settings CHEMIN`, désactivable par `--no-save`) ne contient que des requêtes d'API ; au lancement on les rejoue par `api::handle`, donc elles passent par la même validation que la page. Un fichier abîmé ou trafiqué ne peut rien de plus que la page.
- Sauvegardé : niveaux et coupures casque / stream, effets du micro, noms choisis, limiteur, réglages des pads, périphériques ajoutés. Écriture toutes les secondes si quelque chose a changé (fichier temporaire puis remplacement) et à l'arrêt.
- Au lancement : les périphériques ajoutés reviennent tout seuls ; les applications jamais (leur numéro de processus change), mais leurs réglages et leur nom reviennent dès que tu les rajoutes. Une source retirée n'est plus rajoutée, mais ses réglages restent. Les sources absentes gardent leur entrée (128 au plus, les plus anciennes absentes d'abord).
- Appariement : micro et autres entrées par nom d'origine ; périphérique par identifiant Windows ; application par nom de .exe (deux instances du même .exe partagent leurs réglages).
- Limite : les coupures sont restaurées aussi.


## v0.16 : égaliseur de piste
Sous chaque piste « application » ou « périphérique » (pas le micro, le bip ni le soundboard) : 5 bandes (Basses = étagère grave 40–300 Hz, Bas-médiums, Médiums, Présence = cloches, Aigus = étagère aiguë 4–16 kHz), ±12 dB, fréquence réglable par bande (échelle log), gain d'entrée −12/+6 dB, 7 préréglages (Plat, Boost basses, Basses + aigus, Voix claire, Jeu / bruits de pas, Cinéma, Musique douce ; chacun baisse le gain d'entrée de la moitié du plus gros boost pour éviter la saturation), courbe en direct. Même réglage dans le casque et le stream, latence nulle.
- `core/trackeq.hpp` : filtres (un jeu par chemin casque / stream), `teqResponseDb` (même formule que la page).
- API : `POST /v1/sources/{id}/teq?teq_on=1&teq_b1_db=8&teq_b1_hz=90&teq_preamp_db=-3` ; l'état contient `"teq":{…}` pour les pistes qui en ont.
- Sauvegarde : 9e champ de la ligne `src` de `soriq-reglages.txt` (les fichiers v0.15 se lisent toujours).
- Moteur : traité juste après la lecture de la source, avant le fader, uniquement pour les sources ajoutées à chaud.

## Plugin Ulanzi 0.7 : touches de deck pour les sources ajoutées
- **Une touche reste attachée à sa source**, même renommée dans Soriq ou si l'ordre des sources change d'un lancement à l'autre : le plugin enregistre le nom d'origine (Spotify.exe, nom du périphérique) et non plus le numéro. Les touches faites avant (nom affiché seul) continuent de marcher. Source absente (appli fermée) : la touche affiche « SOURCE ? » et n'envoie rien ailleurs ; elle reprend toute seule au retour de l'appli.
- Panneau de réglage : liste « 3 — Spotify.exe · application », une source choisie mais absente reste affichée « (hors ligne) ».
- **Nouvelle action « Égaliseur de piste »** : marche/arrêt, ou un réglage prêt (Boost basses, Basses + aigus, Voix claire, Jeu / bruits de pas, Cinéma, Musique douce, mêmes valeurs que la page). Un deuxième appui sur le réglage actif éteint l'égaliseur sans perdre les curseurs. Réservée aux applis et périphériques ajoutés (la liste du panneau ne montre qu'eux).
- Les actions Fader, Coupure, Volume +/-, Effet marchent déjà sur n'importe quelle source de la liste, y compris les applis ajoutées.

## v0.17 : ajout automatique des applications qui jouent du son
Un interrupteur dans « Ajouter une source » (éteint par défaut, sauvegardé). Allumé, une application qui joue du son depuis 2 passages de suite (≈ 2 s : un « ding » ne suffit pas) est ajoutée toute seule comme source, une par seconde au plus ; ses réglages sont retrouvés par son nom de programme.
- **Jamais ajoutés tout seuls** : OBS, Streamlabs, TikTok LIVE Studio, Twitch Studio, Voicemeeter, les services Windows et Soriq lui-même (leur son renvoyé dans le stream ferait une boucle). On peut toujours les ajouter à la main.
- **Retirer une application à la main** la met dans la liste « Retirées à la main » (elle joue encore, elle ne doit pas revenir) ; « Réautoriser » ou l'ajouter à la main la sort de la liste. La liste est sauvegardée.
- **Application relancée** (nouveau numéro de processus, même programme) : l'ancienne source morte est retirée et la nouvelle ajoutée ; ses curseurs sont retrouvés.
- **Garde-fous** : un seul processus par programme à la fois ; échec d'ajout (appli sans session audio) = nouvel essai 30 s plus tard ; 16 ajouts automatiques au plus par lancement (les numéros de piste ne sont jamais réutilisés), la page le dit.
- API : `GET /v1/auto_add`, `POST /v1/auto_add?on=1|0|toggle&forget=programme.exe|all` ; `/v1/state` contient `"auto_add":{"on","limit","ignored":[…]}`.
- Sauvegarde : lignes `auto\t1` et `autoignore\tprogramme.exe` dans `soriq-reglages.txt` (les anciens fichiers se lisent toujours).
- Code : `core/autoadd.hpp` (politique, testée sous Linux), fil d'une seconde dans `win/soriq_engine.cpp`.

## v0.18 : plugins VST3 sur le micro
Jusqu'à **4 plugins VST3** en série sur le micro (compresseur, désaccordeur, bruit…), au choix dans la page (« Plugins VST3 sur le micro », dans les deux vues).
- **Où ils se placent** : après gate / égaliseur / compresseur natifs, avant écho et réverb. Le **stream** les reçoit toujours (si l'emplacement est « Actif »). Le **casque** reste direct, sans plugin ni retard ; il n'entend un plugin que si tu coches « Aussi dans mon casque » (une 2e copie du plugin, avec le même réglage ; la page affiche le retard annoncé par le plugin).
- **Choix d'un plugin** : liste des fichiers .vst3 trouvés dans les dossiers VST3 habituels de Windows (`Common Files\VST3`, `%LOCALAPPDATA%\Programs\Common\VST3`) + les dossiers que tu ajoutes (8 au plus). Un fichier qui contient plusieurs effets demande lequel charger. Seuls les plugins 64 bits fonctionnent ; VST2 non géré ; instruments écartés.
- **Réglages** : curseurs dans la page pour tous les réglages du plugin (valeur en texte du plugin : « −12,0 dB »…), et bouton « Fenêtre du plugin » (sa propre interface) sous Windows. L'état complet (dont le réglage fait juste avant de quitter) est gardé dans `soriq-vst-N.bin` ; les emplacements dans `soriq-vst.txt`, à côté du moteur. `--no-save` : rien n'est gardé.
- **Sécurité** : un plugin est d'abord **examiné dans un processus à part** (arrêté au bout de 20 s) : s'il plante ou se fige, le moteur et le stream continuent et l'emplacement affiche l'erreur (Réessayer / Retirer). Un repère est écrit juste avant chaque vrai chargement : si le moteur plante quand même, au lancement suivant le plugin n'est **pas rechargé tout seul** (avis + « Réessayer »). Un plugin en panne en cours d'usage laisse passer le son tel quel (50 blocs en échec de suite = coupé). Les sons NaN / énormes d'un plugin sont bornés avant de sortir. Le fil audio ne prend jamais de verrou bloquant : pire cas mesuré pendant des remplacements de plugin = 0,05 ms.
- **Fils** : tout ce qui touche à la vie d'un plugin (chargement, état, fenêtre, déchargement) se fait sur UN fil « principal VST3 » (boucle de messages Windows) ; le fil audio n'appelle que `process`.
- API : `GET /v1/vst`, `GET /v1/vst/plugins?rescan=1`, `GET /v1/vst/classes?path=`, `POST /v1/vst/slots/N?path=&effect=&effect_name=|clear=1|retry=1|on=1|0|toggle|head=1|0|toggle`, `GET /v1/vst/slots/N/params`, `POST /v1/vst/slots/N/param?id=&v=` (0 à 1), `POST /v1/vst/slots/N/editor?open=1|0`, `POST /v1/vst/folders?add=|remove=`, `POST /v1/vst/dismiss` ; `/v1/state` contient `"vst"`. Un chemin qui ne vient pas de la liste des plugins trouvés est refusé.
- Code : `core/vst3host.hpp` (hôte : module, instance, état), `core/vstrack.hpp` (les 4 emplacements, sauvegarde, repère de plantage, examen), `win/vsteditor.hpp` (Windows : fenêtre, processus d'examen, fil principal), SDK VST3 de Steinberg (MIT) dans `third_party/vst3sdk`.
- Tests (Linux, de VRAIS plugins compilés depuis le SDK : gain, 30 effets mda…) : `sh tests/build_vst_tests.sh /tmp/vst_tests` puis `SORIQ_VST_DIR=… SORIQ_EVIL_DIR=/tmp/soriq_vst_evil /tmp/vst_tests` ; faux plugins « méchants » (plante au chargement, se fige, n'est pas un plugin) dans `tests/vst_evil/`.
- **Pas encore essayé sur Windows** : la fenêtre du plugin, le processus d'examen Windows et la boucle de messages sont écrits sans PC Windows (ils compilent avec mingw).

## v0.19 : section « Dans ton logiciel de stream » (allégée en 0.56)
Section de Réglages > Stream (Vue Simple et Vue Avancée), visible quand le moteur connaît ses périphériques :
- **0.56 : mode d'emploi retiré de l'onglet** (schéma, 4 étapes, « Copier le nom »). C'était un doublon : le nom du périphérique lu par OBS est déjà dans Réglages > Audio (« Lu par OBS ») et dans l'assistant. Le seul conseil qui n'existait nulle part ailleurs (couper « Audio du bureau » et « Micro/Auxiliaire » dans OBS, sinon doublon et micro sans effets) est maintenant dans la dernière étape de l'assistant (`#wiz-obs-tip`).
- **Tableau** (tout ce qui reste de l'onglet) : chaque piste de Soriq → son périphérique (micro réel) ou son application, et « Dans le live ? » / « Dans le vocal ? » (dB ou Coupé). Un renommage de piste ne change pas le périphérique affiché. Les cellules d'une ligne sont alignées (contrôlé par `soriq-obs.test.mjs`), corrigé en 0.56.
- Limite honnête : tout arrive mélangé sur une seule entrée de ton logiciel de stream (une seule sortie stream). Une piste OBS par source demanderait un câble virtuel par source : pas prévu.
- API : `GET /v1/state` contient `"routing":{"mic","head","stream","obs_device"}` ; `obs_device` vient de `cableOtherEnd()` (`core/feedback_guard.hpp`, « Input »/« In » → « Output », « 16ch » retiré, vide si le nom ne suit pas la convention).
- Tests : `core_tests` (cableOtherEnd), `e2e/soriq-obs.test.mjs` (6).

## v0.20 : retours d'essai du 07/12 (soir)
- **Ajout auto** : « retirée à la main » ne valait pas seulement pour la session : l'appli restait ignorée pour toujours (réglages sauvegardés), donc Spotify & co n'étaient plus ajoutés. Maintenant l'oubli se fait tout seul dès que le programme est fermé (plus aucune session audio pendant 5 s) ; ouvert mais en pause, il reste ignoré. La console écrit une fois « X joue du son mais tu l'avais retirée ». La liste « Ajouter une source » marque ces applis (« retirée à la main ») avec un bouton Réautoriser.
- **Liste des sources automatique** : applications toutes les 2 s, périphériques toutes les 5 s, sans clignotement (la liste n'est redessinée que si elle change, le focus clavier est gardé). Le bouton « Actualiser » reste.
- **Grésillements + retard de voix qui s'installent** : cause = la file entre capture et sortie restait pleine après un à-coup (un fil audio en retard de quelques centaines de ms) et ne se vidait qu'à 1 ms par seconde ; file pleine = retard + craquements en continu jusqu'au redémarrage. `DriftReader` jette maintenant le surplus d'un coup (plus de 30 ms au-dessus de la cible → retour à la cible + 3 ms, fondu de 64 images, intégrateur remis à zéro). Reproduit par `testDriftStall` (sans rattrapage : 175 ms de retard qui restent pour un à-coup de 200 ms ; avec : 2 ms). La page affiche « Retard rattrapé N fois » si cela arrive (`load.catchups`).
- **Gain jusqu'à +60 dB** (au lieu de +12) sur toutes les pistes (casque et stream), les pads, la page, les touches Ulanzi. Le limiteur de sortie reste actif (plafond réglable) : il protège casque et stream.

## v0.22 : « ça s'emballe » : ce que ton rapport a montré, et trois nouveautés

Le rapport de v0.21 disait : calcul court (0,91 ms sur 3 ms), mais 22 % de réveils en retard (écarts de 11 à 16 ms = un tic du minuteur Windows) et 2242 rattrapages. Donc pas un problème de calcul : le fil audio est réveillé tard.

- **Marge réelle du casque** : le moteur lit l'horloge de la carte son (IAudioClock) et compare les images déjà remises à la carte à celles qu'elle a déjà jouées. Négatif = la carte a manqué de données = « trou » audible. La page affiche « trous », « marge mini » et un histogramme des retards (2×, 4×, 8×, plus).
- **Rattrapages par source** : tableau (casque / stream) avec nombre de rattrapages, ms jetés, plage de remplissage de la file, manques.
- **Anti-étranglement Windows** : le moteur demande à Windows de ne pas le brider (économie d'énergie, regroupement des réveils) et de garder un minuteur à 1 ms. Ligne « Réglage Windows : … » au lancement.
- Verdict en trois niveaux : vert / orange (réveils irréguliers mais aucun trou mesuré) / rouge (trou ou cycle trop long).

- **Bouton « Redémarrer le moteur audio »** (en-tête de la page) : confirmation en deux temps, puis le moteur s'arrête proprement (flux audio, API, réglages sauvegardés) et se relance lui-même avec la même ligne de commande ; la page attend son retour et se recharge seule (nouveau jeton). Même effet que fermer puis relancer à la main. API : `POST /v1/engine/restart` (jeton obligatoire, POST seulement).
- **Touche deck Ulanzi « Redémarrer le moteur »** (plugin 0.8.0) : même ordre, sans ouvrir la page. Double appui : le 1er affiche « CONFIRMER ? » (orange, 4 s), le 2e envoie l'ordre ; la touche reste « EN COURS » (violette) pendant la coupure du moteur, puis revient à « PRÊT » quand il répond de nouveau (le plugin relit le nouveau jeton tout seul). Moteur éteint : la touche l'indique et n'envoie rien. Moteur avant 0.22b : « MOTEUR trop ancien ». Tests : plugin.test.mjs (3 nouveaux), host.test.mjs, inspector.chromium.mjs.

## v0.22c : deux niveaux de redémarrage (léger, et complet en secours)
- **« Redémarrer l'audio » (léger)** : un clic, sans confirmation, sans recharger la page. Le moteur met ses fils audio en pause (`core/audio_gate.hpp`, sans verrou), ferme puis rouvre les flux Windows (micro exclusif, casque exclusif, stream partagé, entrées `--src`), remet les files en phase (`DriftReader::resync`, `ProducerClock::reset`, voir `core/drift_ring.hpp`), repose le premier tampon du casque en silence et relâche tout. Les sources ajoutées à chaud (applications) gardent leur capture : seule leur file est vidée. Le programme, la page, le jeton, les plugins VST3 et les réglages ne bougent pas. Les compteurs de « Santé audio » repartent de zéro.
- **Si Windows refuse** (périphérique encore occupé après 6 essais, format ou taille de tampon changés, fils qui ne répondent pas en 3 s) : le moteur se relance **entièrement** tout seul (même chemin que « Redémarrer le moteur »), et la page, comme la touche du deck, passent en attente du retour du moteur. Jamais de reprise sur des flux à moitié rouverts.
- **« Redémarrer le moteur » (complet)** : inchangé (confirmation, arrêt propre, relance du programme, page rechargée, nouveau jeton). À garder pour le cas où le léger ne suffit pas.
- API : `POST /v1/audio/restart` (lance, répond tout de suite `{"restarting":true,"mode":"audio"}`) ; `GET /v1/audio/restart` (état : `idle|running|done|failed`, `count`, `last_ms`, `message`). Jeton obligatoire, hôte et origine contrôlés comme le reste.
- **Deck Ulanzi (plugin 0.9.0)** : nouvelle touche **« Redémarrer l'audio »** (un seul appui : « EN COURS » violet, puis « FAIT 0,x s » cyan, puis « PRÊT »). La touche « Redémarrer le moteur » devient « (complet) » et garde son double appui.
- Le temps réel du redémarrage léger n'est **pas mesuré** : seul un PC Windows peut le dire (la page et la touche affichent la durée mesurée par le moteur).
- Tests (Linux) : `core_tests` (`testRestartResync` : 16 scénarios de pause de 0,3 s et 1,5 s, producteur rouvert ou non, aucun manque, aucun retard résiduel, aucun rattrapage ; `testAudioGate` : fils garés, aucun cycle pendant la pause, reprise, délai dépassé, arrêt pendant une pause ; routes API ; propre sous ASAN/UBSAN/TSAN), e2e `soriq-restart` (6 tests : léger sans rechargement ni relance, échec → relance complète, API), plugin (56 tests), inspecteurs.
- **Pas encore essayé sur Windows** : la réouverture des flux (`softRestartAudio` dans `win/soriq_engine.cpp`) compile avec mingw mais n'a jamais tourné sur une vraie carte son. `spike0.cpp` : `HR(...)` lance désormais une exception au lieu de quitter quand `gHrThrows` est levé (uniquement pendant la réouverture), comportement inchangé ailleurs.

Limite : la mesure de marge dépend de la précision de GetPosition du pilote de la carte son ; si elle est grossière, les valeurs de marge seront arrondies mais un « trou » (négatif) reste un vrai signal.

## v0.21 : « le moteur s'emballe » : mesurer au lieu de deviner
Retour d'essai : mieux qu'avant, mais le moteur « s'emballe » de temps en temps et les grésillements reviennent. Je n'ai pas pu reproduire sur Linux ; plutôt que de deviner, cette version (1) enlève une cause probable et (2) mesure ce qui se passe, pour que le prochain retour dise exactement où ça coince.
- **Nombres dénormalisés** (`core/rt_thread.hpp`) : chaque fil audio met maintenant le processeur en mode « les nombres presque nuls valent zéro » (FTZ + DAZ). Une queue d'écho ou de réverb, un filtre ou surtout un plugin VST3 qui s'éteint peut sinon coûter 10 à 100 fois plus de calcul d'un coup et dépasser le tampon de 3 ms du casque. Les effets maison s'en protégeaient déjà à la main (`flushTiny`) ; les plugins, RNNoise et le changeur de voix, non. Testé (mutation : sans FTZ ou sans DAZ, un test échoue). **Effet réel sur ton PC non mesuré.**
- **Santé audio** (`core/audio_health.hpp`) : pour le casque et pour le stream, chaque cycle est chronométré étape par étape (lecture des sources, égaliseur de piste, anti-bruit, voix changée, gate/égaliseur/compresseur, plugins VST3, écho + réverb, gain, pads, limiteur, envoi à la carte son). On compte : cycles lents (plus de la moitié du tampon), **coupures certaines** (calcul plus long que le tampon), **réveils en retard** (Windows relance le fil plus d'une fois et demie la période après le précédent : ce n'est pas du calcul, c'est le système). Sans verrou ni allocation dans le fil audio, sans écriture à l'écran.
- **Page** : bloc « Santé audio » sous la charge : verdict en une phrase (vert / rouge / « mesure en cours »), une ligne par sortie, détail par étape sur les 10 dernières secondes (l'étape la plus lente en couleur), bouton **Copier le rapport** (texte à coller dans la conversation) et **Remettre à zéro**.
- **Console** : quand un cycle dépasse son temps, une ligne `[!] casque : un cycle a duré X ms pour un tampon de Y ms (étape la plus lente : …)` (au plus une fois toutes les 5 s par sortie).
- **API** : `audio_health` dans `GET /v1/state`, `POST /v1/audio_health/reset` (remet aussi à zéro le compteur « retard rattrapé »).
- Serveur de test Linux : `SORIQ_FAKE_HEALTH=clean|spike` simule des cycles (3 ms exactement) pour tester la page.

## Plugin Ulanzi 0.10.0 : Vocal / Live et touche « Part vers »
- **Noms** alignés sur Soriq 0.36 : « STREAM » devient « VOCAL » sur les icônes ; les listes des panneaux disent « Vocal et live (ce que j'envoie) » (le curseur et la coupure « stream » du moteur agissent sur le vocal ET le live) ; textes d'aide fr/en à jour.
- **Nouvelle action « Part vers (vocal ou live) »** : une source + une destination ; un appui bascule `to_stream` (Vocal) ou `to_obs` (Live) de la source, sans toucher au casque ni aux volumes. La touche s'allume (ACTIF) quand la source part vers cette sortie, barrée orange (COUPÉ) sinon. Sans 2e câble réglé dans Soriq (`master.obs_on` faux) ou avec un moteur sans routage : « 2E CÂBLE ? » / « MOTEUR sans routage », et rien n'est envoyé.
- Le « Solo casque » n'existait pas côté deck : rien à retirer. Tests : `node --test test/` (62) + `node test/inspector.chromium.mjs` + `e2e/soriq-pi.test.mjs` (7).

## Plugin Ulanzi 0.10.1 : jeton trouvé dans le dossier de l'installeur
Le plugin cherche maintenant `soriq-token.txt` aussi dans `%LOCALAPPDATA%\Programs\Soriq` (là où Soriq-Setup installe Soriq.exe). Avant, un vieux soriq-token.txt oublié sur le Bureau ou dans Téléchargements donnait « JETON REFUSÉ » alors que le bon fichier n'était pas cherché. Messages d'aide de l'inspecteur mis à jour.

## Soundboard 0.38 : sons ajoutés depuis la page
- Dossier des sons : `sons=` dans `soriq.ini`, sinon `<dossier de Soriq.exe>\sons` (créé au lancement). Chaque `.wav` du dossier est un pad (64 au plus).
- `POST /v1/pads/upload?name=…` (corps = un WAV, 40 Mo au plus, jeton obligatoire) ajoute un son à chaud ; `/v1/pads/{id}/rename?name=…` et `/v1/pads/{id}/remove` le renomment / le retirent (le fichier suit). Les identifiants des autres pads ne bougent pas.
- Par pad : `to_head`, `to_stream`, `to_obs` (Live), `gain_db`, `loop` ; `progress` (0–1) pour la barre de lecture.
- La page décode MP3/OGG/M4A/FLAC avec le navigateur et envoie du WAV mono ; le moteur ne lit que du WAV.
- Tests : `tests/pad_library_tests.cpp`, `e2e/soriq-soundboard.test.mjs`.

## Plugin Ulanzi 0.11.0 : Soundboard
- **Touche Pad** : barre de progression pendant la lecture, trois points en bas (casque cyan, vocal rose, live violet ; pleins = le son y va, le point Live n'existe que si la sortie Live est active), « ∞ » quand le pad est en boucle.
- **Nouvelle touche « Pad : où il sort »** : allume / coupe la sortie d'un pad vers le casque, le vocal ou le live (un pad peut aller à plusieurs endroits : une touche par endroit).
- **Nouvelle touche « Pad : volume + / - »** : pas fixe (0,5 à 12 dB), borné à −30 / +6 dB comme sur la page.
- Un pad est retrouvé par son **nom** : si tu le renommes dans Soriq, la touche affiche « PAD ? » jusqu'à ce que tu le rechoisis dans son panneau. Un pad retiré ne fait jamais jouer un autre son.
- Demande Soriq 0.38 ou plus (les destinations et la progression des pads datent de la 0.38).
- Tests : `node --test test/*.test.mjs` (69), `node test/inspector.chromium.mjs`.

## Plugin Ulanzi 0.12.0 : réglages généraux, VST3, tout couper
Cinq nouvelles touches, toutes pilotées par le moteur (rien n'est inventé côté plugin) :
- **Volume général (molette ou touche)** : le niveau d'une sortie entière (casque, vocal ou live), de −60 à +12 dB comme le moteur (`/v1/master`, `out_head_db` / `out_stream_db` / `out_obs_db`). Molette = pas choisi, molette enfoncée = pas fin de 0,5 dB, appui = retour à 0 dB. Envois groupés comme pour les faders.
- **Volume général + / - (touche)** : même chose par pas fixe, une touche par sens.
- **Limiteur et renfort casque (interrupteur)** : trois interrupteurs au choix : limiteur, booster de basses du casque, égalisation du niveau sonore du casque. La touche montre l'état réel.
- **Plugin VST3 (allumé / éteint)** : un des 4 emplacements du micro (`/v1/vst/slots/N?on=toggle`). Emplacement vide, en chargement ou en erreur : rien n'est envoyé et la touche le dit (« VIDE », « … », « ERREUR »).
- **Tout couper** : coupe d'un appui toutes les sources (casque, vocal et live) ; le 2e appui remet chaque source comme avant (une source déjà coupée le reste), comme le bouton de la page.
- La sortie Live demande le 2e câble : sans lui, la touche affiche « 2E CÂBLE ? » et n'envoie rien. Un moteur trop ancien (sans `master` ou sans VST3) affiche « MOTEUR trop ancien » / « VST3 ? indisponible ».
- Tests : `node --test test/*.test.mjs` (81, dont des tests contre le vrai code de l'API et un vrai plugin VST3 si le dossier d'essai existe), `node test/inspector.chromium.mjs`.


## Égaliseur « comme avant » (0.39)

Deux préréglages ajoutés à l'égaliseur de piste, gain d'entrée à 0 dB : « Comme avant : musique, jeu » (basses +8 dB, aigus +4 dB) et « Comme avant : alertes, sons Windows » (aigus +4 dB).
Ils sont appliqués une seule fois par piste d'application (au premier ajout, ou au premier lancement après la mise à jour si l'égaliseur était éteint et à plat) : musique/jeu pour la plupart des applis, aigus seuls pour TikTok LIVE Studio / OBS, rien pour Discord et les applis de discussion ni pour les périphériques. Le fichier de réglages garde la mémoire « déjà proposé » (lignes `teqdone`), donc un « Plat » choisi par l'utilisateur reste à plat.


## Renfort du casque (0.40)

Carte « Renfort du casque » dans le bloc Sorties : « Booster de basses » (étagère grave, 0 à +12 dB, 40 à 250 Hz) et « Égalisation du niveau sonore » (compresseur sans anticipation, seuil −24 dBFS, rapport jusqu'à 4:1, compensation jusqu'à +6 dB). Ils remplacent les améliorations de la sortie Windows, que le mode exclusif contourne.
Casque seulement (jamais le vocal ni le live), allumés par défaut (6 dB / 80 Hz / 60 %, les réglages relevés sur la sortie Windows de l'utilisateur), latence nulle, fondu de 5 ms à l'allumage. Réglages dans `/v1/master` (`head_bass_on`, `head_bass_db`, `head_bass_hz`, `head_level_on`, `head_level_pct`), sauvegardés avec le reste.

## Mémoire des pistes (0.42)

Les applications qui étaient sur le mixeur à la fermeture sont notées dans le fichier de réglages (lignes `open`). Au lancement, elles passent « en attente » (liste `waiting` de `/v1/state`, bloc « En attente » de la page Sources) : le moteur les rajoute dès que leur programme a une session audio, même muette, sans toucher à l'ajout automatique. Leurs réglages suivent le nom du programme. Une piste retirée à la main n'est pas notée ; `POST /v1/waiting/forget?name=Programme.exe` oublie une piste en attente. Un fichier d'avant 0.42 reprend les applications qui étaient actives.

## Finition visuelle (0.44)

Bloc CSS final de `ui/index.html` : halos néon retirés (ombres lumineuses mises à `none`), bordures fines blanches à 7 %, états actifs en teinte légère, titres plus sobres. L'identité rose / cyan / violet est conservée.

## Slogan (0.45)

Sous le logo de la page : « Chaque voix à sa place. » (`.tagline` dans `ui/index.html`). Le descriptif long sert dans l'accueil de l'installeur, les propriétés du .exe, le LISEZ-MOI et ce README.

## Installeur aux couleurs de l'application (0.46)

`installer/make_art.py` fabrique `welcome.bmp` (164×314) et `header.bmp` (150×57) avec Pillow et rsvg-convert ; `make_installer.sh` le lance avant `makensis`. `soriq.nsi` règle `MUI_BGCOLOR` / `MUI_TEXTCOLOR` (fond #0D0A18, texte #F3F0FA) pour l'accueil, la fin et le bandeau du haut. Les pages standard (licence, dossier, progression) gardent les contrôles Windows clairs : NSIS ne les recolore pas sans plugin.

## Écran d'ouverture et démarrage silencieux (0.48)

- `ui/index.html` : `#splash` (logo, « soriq », 6 voies avec curseur et vumètre animés en CSS, slogan). Montré une fois par fenêtre (`sessionStorage`), pas dans un navigateur piloté (`navigator.webdriver`) sauf avec `?splash=1`, clic ou touche pour passer, version fixe d'une seconde si les animations sont réduites.
- `win/appmode.hpp` : `--silencieux` sur la ligne de commande = pas de fenêtre ni de bulle, seulement l'icône de la zone de notification. L'entrée de démarrage de Windows (`Run\Soriq`) l'ajoute ; relancer Soriq à la main ouvre la fenêtre normalement.
- `installer/soriq.nsi` : démarrage avec Windows activé à la première installation (valeur `AutostartInit`) ; aux mises à jour, rien n'est réactivé s'il avait été coupé.

## Fenêtre centrée puis grande (0.49)

`win/appmode.hpp` : `openUi` ouvre `--app=…/?app=1`, puis un fil retrouve la fenêtre Edge (classe `Chrome_WidgetWin_1`, titre contenant « Soriq ») et la centre sur son écran. Quand l'animation d'ouverture finit, la page (seulement avec `?app=1`) appelle `POST /v1/window/maximize` et le moteur fait `ShowWindow(SW_MAXIMIZE)`. Le serveur de test répond « ok » sans toucher à rien.

## Assistant et visite refaits (0.50)

L'assistant de premier lancement passe à 6 étapes (micro, casque, vocal, live facultatif, récapitulatif), en tutoiement et en phrases courtes. Les listes de périphériques rangent « Ton matériel » avant les « Câbles virtuels ». Quand Windows n'a aucun câble virtuel (ou pas de 2e câble pour le live), un encart propose un lien de téléchargement et un bouton « Actualiser la liste » qui relit les périphériques ; le même encart est dans Réglages > Audio. La visite guidée suit maintenant tout ce qui a été ajouté : renfort du casque, égaliseur de la Vue Avancée, page Sources (ajout automatique, pistes en attente), démarrage silencieux. Le serveur de test accepte `SORIQ_FAKE_NOCABLE=1` et `/test/cables?n=0|1|2` pour simuler 0, 1 ou 2 câbles installés.

## Les pistes de la veille, visibles tout de suite (0.53)

Un programme qui était sur le mixeur et qui tourne déjà au lancement est rattaché par son processus (capture de l'arbre de processus), sans attendre qu'il ait joué du son. Un programme pas encore lancé apparaît sur le Mixeur sous forme de carte « En attente » (avec « Ne plus la garder »), puis devient une vraie piste avec ses réglages dès qu'il démarre.

## Les pistes restent comme de vraies pistes, même programme fermé (0.54)

Une piste d'application n'est plus une « tuile en attente » : c'est une vraie piste (curseurs Casque et Vocal, couper, « Part vers », égaliseur, renommer), marquée « Programme fermé » tant que le programme ne tourne pas. Au lancement, chaque programme noté dans le fichier de réglages (lignes `open`) reçoit sa piste, silencieuse : pas de capture, mais un fil qui fournit du silence, donc les lecteurs du casque et du stream restent sains. Les réglages faits pendant la fermeture sont sauvegardés comme les autres.

Toutes les secondes, le moteur regarde si le programme d'une piste en historique tourne (avec ou sans session audio, par son processus racine) : si oui, la capture se rebranche sur place (même carte, mêmes réglages, pas de doublon) ; si un programme branché se ferme, sa piste repasse « hors ligne » au lieu de disparaître. Ajouter à la main un programme dont la piste est en historique reprend ses réglages. L'état expose `offline` pour chaque source ; la liste `waiting` reste dans l'API mais est vide en pratique. « Retirer » supprime la piste pour de bon (elle ne revient plus).

## Qualité du son à travers les plugins VST3 (mesures)

`tests/vst_quality.cpp` mesure ce que l'hôte VST3 fait au son d'une voix synthétique (−20 dBFS RMS, blocs de 3 ms) avec de vrais plugins du SDK : latence annoncée et mesurée, gain, test de nullité (gain et retard compensés), distorsion + bruit à 1 kHz, réponse en fréquence (100 Hz à 15 kHz), bruit ajouté sur du silence, même résultat quelle que soit la taille des blocs, coût CPU par bloc. Compiler : `g++ -std=c++17 -O2 -DRELEASE=1 -Ithird_party/vst3sdk -I. tests/vst_quality.cpp /tmp/soriq_vst_obj/*.o -o /tmp/vst_quality -ldl -pthread`, puis `SORIQ_VST_DIR=… /tmp/vst_quality [--all]`.

Résultat : un plugin neutre (SpecMeter, Dynamics au réglage d'usine, Gain à 0 dB) ressort **identique bit à bit** (nullité −332 dB, THD+N −155 dB = bruit de calcul en 32 bits, réponse plate, aucun bruit sur le silence, blocs de 144 / 480 / 4800 images identiques). Toute différence de qualité vient donc du plugin lui-même et de ses réglages, pas de l'hôte. Coût : 1 à 8 µs en moyenne par bloc de 3 ms (crête 73 µs, soit 2,4 % du temps disponible). Attention : « mda MultiBand » ajoute 36 échantillons (0,75 ms) sans les annoncer ; un plugin qui ment sur sa latence décale le casque s'il est écouté avec le plugin.


## v0.59 : une appli, c'est plusieurs processus

Windows n'ouvre une session audio que dans le processus qui joue (OBS : `obs64.exe` ou son processus de page web `obs-browser-page.exe` ; Discord : plusieurs `Discord.exe`). Avant, Soriq captait le processus cliqué : si l'appli changeait de processus, la piste restait muette.

- **Une ligne par appli.** `core/apptree.hpp` (testé sous Linux, `core_tests`) remonte de parent en parent tant que le parent est « la même appli » (même programme, ou programme du même dossier d'installation, jamais un lanceur ou le dossier Program Files lui-même, parent plus ancien que l'enfant) et trouve la racine. La liste des applis (`/v1/apps`) réunit les processus d'un même arbre sous leur racine (« joue du son » si l'un d'eux joue), et `POST /v1/sources/add?kind=app&key=…` capte toujours la racine, quel que soit le processus donné. La capture Windows suit déjà l'arbre (mode « ce processus et ses enfants »).
- **Filet de sécurité.** Si la piste est muette alors qu'une autre racine du même programme joue (3 passages de suite), `/v1/state` donne `"other":{"key":…,"name":…}`. La carte (Mixeur et Vue Avancée) affiche « Le son passe maintenant par un autre processus de … » avec un bouton **Basculer** : `POST /v1/sources/N/switch?key=PROCESSUS`. La piste capte le nouveau processus sans perdre ses réglages.
- Tests : `core_tests` (testAppTree), `e2e/soriq-processus.test.mjs` (2 ; serveur de test lancé avec `SORIQ_FAKE_SIBLING=1` : un 2e Discord). Le côté Windows (photo des processus, fusion, basculement) compile mais n'a pas tourné sur un vrai PC : voir test-plan.md P-1 à P-5.

## v0.62 : vocabulaire « logiciel de stream »
Soriq s'adresse à tous les logiciels de stream (OBS, Streamlabs, Meld Studio, TikTok LIVE Studio…). Plus aucun texte visible ne dit « OBS » seul :
onglet Réglages > Stream, fiche « Dans ton logiciel de stream », « Lu par ton logiciel de stream », messages « Sortie live : … », libellés des plugins de deck.
Les identifiants internes (`to_obs`, `OBS_ON`…) ne changent pas.

## v0.63 : « Soriq » avec majuscule, message bêta
Le nom s'écrit « Soriq » (en-tête de l'appli, écran de démarrage, images de l'installeur, site). Le panneau « Version bêta : un souci ? » dit qu’il n’y a pas de support officiel, avec contact possible sur Discord.
