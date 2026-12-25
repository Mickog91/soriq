# Soriq : installeur et mode application (v0.65)

> Chaque voix à sa place.
> La console de mixage simple pour streamers : retour casque sans décalage, VST3 et soundboard.

## Ce que ça change
- **Soriq.exe** (sous-système fenêtré) : double-clic, aucune console. Il lit `soriq.ini`, démarre le moteur audio, met une icône dans la zone de notification et ouvre la page dans une fenêtre Edge « application ».
- **soriq.ini** (à côté du .exe) est créé au premier lancement avec le micro et la sortie par défaut de Windows ; le stream va sur « CABLE Input » s'il existe. On y change les noms (un morceau suffit s'il est unique), puis on quitte et on relance.
- Journal : `soriq.log`. Si le démarrage échoue, une boîte de dialogue affiche la fin du journal.
- Icône de la zone de notification : Ouvrir Soriq / Redémarrer l'audio / Lancer avec Windows / Ouvrir le dossier / Quitter.
- **Réglages dans la page** (v0.30) : onglet Audio (micro, sortie casque, sortie stream : liste Windows, « Enregistrer et redémarrer » écrit soriq.ini), Démarrage (lancer avec Windows, ouvrir la fenêtre, port, **Quitter Soriq**), Apparence (taille de la page, animations).
- **Français et anglais** (v0.65) : clé `langue=fr` ou `langue=en` dans soriq.ini ; sans clé, français si Windows est en français, sinon anglais. L'interrupteur « English » de la page écrit cette clé. L'installeur suit la langue de Windows.
- Une seule instance : relancer Soriq ré-ouvre la fenêtre.
- `soriq_engine.exe app` fait la même chose avec une console visible (diagnostic). `soriq_engine.exe run …` reste inchangé.

## Construire
```
sh installer/make_installer.sh /tmp      # compile Soriq.exe (GUI=1) puis Soriq-Setup-0.65.exe avec NSIS
```
Prérequis : mingw-w64 et `nsis`. Installation par utilisateur dans `%LOCALAPPDATA%\Programs\Soriq` (pas d'administrateur).

## Non signé
L'installeur et l'exe ne sont pas signés : Windows SmartScreen affichera « Windows a protégé votre ordinateur » → « Informations complémentaires » → « Exécuter quand même ». Un certificat de signature de code supprime l'avertissement (payant).

## Licence
`LICENCE.txt` est la licence MIT du projet ; `LICENCES-TIERS.txt` regroupe RNNoise, Signalsmith, SDK VST3 et l'exception de runtime GCC.

## À valider sur le PC (rien de ceci n'a tourné sous Windows)
Voir test-plan.md, groupe I (installation) : I-1 à I-10.
