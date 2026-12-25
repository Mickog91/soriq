# Spike 0 : mesurer ta latence réelle

But : savoir, avant de construire quoi que ce soit, combien de millisecondes il y a **vraiment** entre ta voix et ce que tu entends, sur TON matériel (micro, casque, pilotes).

> `spike0.exe` est un programme que je n'ai pas pu lancer moi-même (je n'ai pas de PC Windows ici) : je l'ai seulement compilé. Il n'est pas signé, donc Windows SmartScreen peut afficher un avertissement. Si tu préfères, recompile-le toi-même depuis `spike0.cpp` (commande dans `../README.md`). Il ne fait que lire le micro et jouer du son : il n'écrit rien sur le disque.

## 1. Lister les périphériques

Ouvre PowerShell dans le dossier du .exe :

```
.\spike0.exe list
```

Note le numéro de ton micro (ENTRÉES) et de ton casque (SORTIES). Regarde la ligne « IAudioClient3 … MINIMUM » : c'est la plus petite période que Windows accepte pour chacun.

## 2. Micro → casque en direct (30 s)

Mets le casque, puis :

```
.\spike0.exe loop --cap <n micro> --ren <n casque> --sec 30
```

Parle, applaudis. À la fin, copie-colle-moi tout le texte affiché : « RÉSULTATS ».

Si les deux appareils n'ont pas la même fréquence, le programme te le dit : mets les deux à 48 000 Hz dans Son > Propriétés > Avancé, puis relance.

## 3. Le test du claquement (le seul qui compte pour l'oreille)

1. Lance `loop` comme ci-dessus.
2. Pose ton téléphone près de toi, en enregistrement vidéo ou audio, avec l'oreillette du casque collée contre le micro du téléphone.
3. Fais un claquement de mains devant le micro, à 20 cm environ.
4. Ouvre l'enregistrement dans Audacity : tu vois deux pics, le claquement direct, puis le son du casque. L'écart entre les deux pics = ta latence micro → casque.
5. Corrige : retire environ 1 ms par 34 cm de distance supplémentaire entre ta main et le micro du téléphone par rapport au micro de la console.

Donne-moi l'écart que tu mesures.

## 4. Option : aller-retour mesuré automatiquement

Seulement si tu as une sortie qui peut être branchée sur une entrée ligne avec un câble (carte mère : sortie casque → entrée ligne) :

```
.\spike0.exe click --cap <n entrée ligne> --ren <n sortie> --sec 20
```

Baisse le volume avant (les clics sont à 20 %), ne porte pas le casque pendant ce test.
