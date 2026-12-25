# Soriq

**Chaque voix à sa place.** Une console de mixage pour Windows, pensée pour les streamers : une piste par source (micro, jeu, musique, Discord…), un retour casque sans décalage ajouté, des effets de voix, des plugins VST3, un soundboard et des plugins pour decks.

Site de présentation : https://mickog91.github.io/soriq/

## Statut

Bêta. Soriq est un projet personnel, libre et gratuit. Attends-toi à des défauts, et dis-moi ce qui coince. Il n'y a pas de support officiel : tu peux m'écrire sur [Discord](https://discord.com/users/247500679353073664) ou ouvrir un ticket (issue) sur ce dépôt.

## Télécharger

L'installeur Windows et le plugin Ulanzi sont dans la [dernière release](https://github.com/Mickog91/soriq/releases/latest) : prends `Soriq-Setup-<version>.exe` dans la liste « Assets ». L'installeur n'est pas signé : si Windows te prévient, clique sur « Informations complémentaires », puis « Exécuter quand même ».

## Contenu du dépôt

| dossier | contenu |
| --- | --- |
| `app/` | l'application : moteur audio en C++, interface web servie en local, installeur Windows, plugins de decks (Ulanzi, Stream Deck, Mirabox). Voir `app/README.md` pour le détail technique et ce qui est testé |
| `site/` | le site de présentation (HTML, CSS et JavaScript, sans outil de build), publié par GitHub Pages |

## Ce que Soriq n'envoie pas

Soriq fonctionne sur ton PC et n'envoie rien sur Internet. L'interface n'est servie qu'en local.

## Essayer le site en local

```bash
cd site && python3 -m http.server 8080
```

## Licence

[MIT](LICENSE). Les composants tiers gardent leur propre licence : RNNoise (BSD 3 clauses), Signalsmith (MIT), SDK VST3 de Steinberg (MIT). Leurs textes sont dans `app/engine/third_party/` et `app/installer/LICENCES-TIERS.txt`. VST est une marque de Steinberg Media Technologies GmbH.
