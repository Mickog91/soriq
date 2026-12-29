<div align="center">

<img src="site/img/logo.svg" alt="Logo Soriq" width="120" height="120">

# Soriq

**Chaque voix à sa place.**<br>
La console de mixage Windows pensée pour les streamers.

[![Version](https://img.shields.io/github/v/release/Mickog91/soriq?label=version&color=FF2E9A)](https://github.com/Mickog91/soriq/releases/latest)
[![Windows 10 et 11](https://img.shields.io/badge/Windows-10%20%7C%2011-21E6D1)](#télécharger)
[![Licence MIT](https://img.shields.io/badge/licence-MIT-7B2FF7)](LICENSE)

### [Télécharger Soriq](https://github.com/Mickog91/soriq/releases/latest)

[Site de présentation](https://mickog91.github.io/soriq/) · [Discord](https://discord.com/users/247500679353073664) · [Signaler un souci](https://github.com/Mickog91/soriq/issues)

<br>

<img src="site/assets/01-mixeur-simple.webp" alt="Le mixeur de Soriq en vue Simple : une piste par source, avec les sorties Casque et Vocal à droite" width="100%">

</div>

À partir de la version 0.65, l'application existe en français et en anglais (*also available in English*).

Ton micro, ton jeu, Discord et ta musique vont chacun où il faut. Tu choisis ce que **tu** entends (Casque), ce que **Discord** entend (Vocal) et, si tu veux, ce que **ton stream** reçoit (Live).

## En images

<table>
<tr>
<td width="50%" valign="top">
<img src="site/assets/02-mixeur-avance.webp" alt="Mixeur en vue Avancée avec la chaîne d'effets du micro">
<p><b>Vue Avancée</b><br>Un égaliseur par piste et toute la chaîne du micro d'un coup d'œil.</p>
</td>
<td width="50%" valign="top">
<img src="site/assets/03-voix-chaine.webp" alt="Page Voix avec voix nette, changeur de voix, anti-bruit, égaliseur et compresseur">
<p><b>Ta voix</b><br>Voix nette (IA), anti-bruit, égaliseur, compresseur, changeur de voix, écho, réverb et 4 plugins VST3.</p>
</td>
</tr>
<tr>
<td width="50%" valign="top">
<img src="site/assets/08-sources.webp" alt="Page Sources avec les applications détectées et les sources actives">
<p><b>Sources</b><br>Soriq repère les applications qui jouent du son. Un clic, et tu as une piste.</p>
</td>
<td width="50%" valign="top">
<img src="site/assets/09-sante.webp" alt="Page Santé avec le temps de chaque étape du traitement du son">
<p><b>Santé</b><br>Le temps de chaque étape du traitement, et un rapport à copier en cas de souci.</p>
</td>
</tr>
</table>

<img src="site/assets/07-soundboard.webp" alt="Page Soundboard avec trois pads" width="100%">

**Soundboard** : un pad par son, avec sa destination (Casque, Vocal, Live), son volume, une option Boucle et un bouton « Tout arrêter ».

<sub>Captures de la vraie application, avec des données d'exemple.</sub>

**Aussi dans Soriq**

- **Ducking** : la musique baisse toute seule quand tu parles.
- **Profils** : un jeu de réglages par type de live, à exporter et à partager.
- **Raccourcis clavier**, y compris un effet de voix tant que tu maintiens la touche.
- **VOD sans musique** sur une 3e sortie, avec un câble virtuel de plus.
- **« Pourquoi on ne m'entend pas ? »** : un bouton cherche la panne et propose la réparation.
- **Mise à jour en un clic** : Soriq télécharge la nouvelle version, l'installe et redémarre, après ton accord.

## Télécharger

1. Ouvre la [dernière release](https://github.com/Mickog91/soriq/releases/latest) et prends **`Soriq-Setup-<version>.exe`** dans la liste « Assets ».
2. L'installeur n'est pas signé : si Windows affiche « Windows a protégé votre ordinateur », clique sur « Informations complémentaires », puis « Exécuter quand même ».
3. L'installation se fait pour ton compte, sans droits administrateur.
4. Un assistant en 6 étapes règle ton micro, ton casque et ton vocal au premier lancement.

**Il te faut** Windows 11, ou Windows 10 version 2004 ou plus récente, et un câble audio virtuel gratuit (non inclus) pour envoyer ta voix à Discord. La sortie Live en demande un second.

## Decks

Le plugin **Ulanzi D200X** pilote les faders, les coupures, les effets, les pads, le volume général, le limiteur et les plugins VST3. Il est dans la même release. Les plugins **Stream Deck** et **Mirabox** sont en préparation.

## Vie privée

Soriq fonctionne sur ton PC : l'audio et les réglages restent chez toi, et l'interface n'est servie qu'en local. Soriq va sur Internet pour deux choses, toutes les deux chez GitHub. À partir de la version 0.66, il demande à l'ouverture s'il existe une nouvelle version (tu peux le couper dans Réglages, À propos). À partir de la version 0.70, il télécharge cette version quand tu cliques sur « Installer la mise à jour », puis vérifie le fichier avec l'empreinte publiée dans la release.

## Statut

Bêta. Soriq est un projet personnel, libre et gratuit. Attends-toi à des défauts, et dis-moi ce qui coince. Il n'y a pas de support officiel : tu peux m'écrire sur [Discord](https://discord.com/users/247500679353073664) ou ouvrir un ticket (issue) sur ce dépôt.

## Pour les développeurs

| Dossier | Contenu |
| --- | --- |
| [`app/`](app) | Moteur audio en C++, interface web servie en local, installeur Windows, plugins de decks. Le détail technique et ce qui est testé sont dans [`app/README.md`](app/README.md). |
| [`site/`](site) | Site de présentation en HTML, CSS et JavaScript, sans outil de build, publié par GitHub Pages. |

Essayer le site en local :

```bash
cd site && python3 -m http.server 8080
```

## Licence

[MIT](LICENSE). Les composants tiers gardent leur propre licence : RNNoise (BSD 3 clauses), Signalsmith (MIT), SDK VST3 de Steinberg (MIT). Leurs textes sont dans [`app/engine/third_party/`](app/engine/third_party) et [`app/installer/LICENCES-TIERS.txt`](app/installer/LICENCES-TIERS.txt). VST est une marque de Steinberg Media Technologies GmbH.
