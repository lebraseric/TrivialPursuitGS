# Historique des versions

*English version below.*

## 1.02 (28/12/2026)

Les parties sauvegardées avec la version 1.01 restent compatibles.

### Jeu

- Sauvegarde : une erreur disque est maintenant signalée, et la partie en cours n'est plus perdue quand une sauvegarde ou une ouverture échoue ou est annulée.
- Questions épuisées : la base est réinitialisée et une nouvelle question est posée. Auparavant, le résultat du tour était imprévisible.
- La dernière question de la base peut enfin être posée.
- Une base de questions illisible est refusée avec un message, et les questions très longues ne débordent plus en mémoire.
- Le dé respecte le réglage « Son inactif » et revient à son état initial au début d'une nouvelle partie.
- Un mot plus large que la ligne est coupé au lieu de bloquer l'affichage.
- La musique du dialogue « A propos » est facultative : s'il manque un fichier nécessaire, le jeu fonctionne sans elle et le message « Tool 069 introuvable » n'apparaît plus. Elle respecte le réglage « Son inactif », et les effets sonores du jeu ne l'abîment plus. Les fichiers nécessaires sont fournis dans le dossier `annexes`.
- Le fichier d'icônes pour le Finder, `Trivial.Icons`, est fourni dans le dossier `annexes`. `README.md` indique où copier chaque fichier.

### Compilation

- Les sources se compilent avec ORCA/C 2.2 et ORCA/M 2.1, notamment sur Mac avec GoldenGate et `make`.
- Corrections liées à ORCA/C 2.2 : noms de fichiers à l'ouverture et à la sauvegarde, reconnaissance des réponses exactes, liste des fichiers dans les dialogues d'ouverture.
- `make all` construit aussi une base d'exemple de 60 questions. La base complète de la version 1.01 n'est pas fournie dans les sources.

### Outils de création de bases

- `append` vérifie tout le lot avant de modifier la base, et refuse les caractères qui ne peuvent pas être codés.
- `merge` donne lui-même à la base le bon type de fichier.
- `control` et `corrige` ne se bloquent plus et ne plantent plus sur des lots incorrects.

## 1.01 (15/12/1990)

Première version publiée, en logiciel gratuit.

---

# Release history

## 1.02 (28 December 2026)

Games saved with version 1.01 remain compatible.

### Game

- Saving: disk errors are now reported, and the current game is no longer lost when a save or an open fails or is cancelled.
- When the questions run out, the base is reset and a new question is asked. Previously, the outcome of the turn was unpredictable.
- The last question in the base can now be asked.
- An unreadable question base is refused with a message, and very long questions no longer overflow in memory.
- The die respects the sound setting, and is reset when a new game starts.
- A word wider than the line is split instead of freezing the display.
- The music in the About dialog is optional: if a file it needs is missing, the game runs without it and the "Tool 069 introuvable" message no longer appears. The music respects the sound setting, and the game's sound effects no longer damage it. The files it needs are supplied in the `annexes` folder.
- The Finder icon file, `Trivial.Icons`, is supplied in the `annexes` folder. `README.md` says where to copy each file.

### Building

- The sources build with ORCA/C 2.2 and ORCA/M 2.1, including on a Mac with GoldenGate and `make`.
- Fixes related to ORCA/C 2.2: file names when opening and saving, recognition of exact answers, file lists in the open dialogs.
- `make all` also builds a sample base of 60 questions. The full base from version 1.01 is not included in the sources.

### Question base tools

- `append` checks the whole lot before changing the base, and refuses characters that cannot be encoded.
- `merge` sets the file type of the base itself.
- `control` and `corrige` no longer hang or crash on invalid lots.

## 1.01 (15 December 1990)

First public release, as freeware.
