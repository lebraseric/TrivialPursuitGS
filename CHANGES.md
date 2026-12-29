# Historique des versions

*English version below.*

## 1.03 (29/12/2026)

Les parties sauvegardées et les bases de questions des versions précédentes restent compatibles.

### Jeu

- Le jeu est en français et en anglais. Au premier lancement, il choisit le français si le tableau de bord de l'Apple IIgs est réglé en français (langue d'affichage ou clavier), l'anglais sinon.
- Le dernier article du menu Jeu change de langue à tout moment, même en cours de partie. Ce choix est retenu dans le fichier `Trivial.Prefs`.
- Les questions suivent la langue du jeu : `bases/genus` en français, `bases/genus.en` en anglais. Sans base anglaise, le jeu en anglais utilise la base française.
- Les boutons des dialogues d'ouverture, de sauvegarde et d'alerte sont dans la langue du jeu, et non plus dans celle du système.
- Les guillemets des questions suivent la langue de la base : « » en français, “ ” en anglais.
- Une réponse contenant un ü est comparée comme avec un u.
- Le plateau pouvait s'afficher en noir, selon l'endroit où le jeu était chargé en mémoire.
- Le jeu plantait au lancement si le dossier `System:Tools` contenait un autre `TOOL069` que celui du dossier `annexes`, par exemple celui qui joue les musiques de SoundSmith. Le jeu ne modifie pas ce fichier et ne l'utilise plus.
- `TOOL069` se place maintenant à côté du jeu, avec `ABOUT.MJK` et `ROCK.WBNK` : il n'y a plus rien à copier dans `System:Tools` pour entendre la musique du dialogue « A propos ». Sans ce fichier à côté du jeu, celui de `System:Tools` est utilisé, si c'est le bon.
- La musique du dialogue « A propos » pouvait bloquer le jeu, selon l'état de la mémoire.
- L'article « Edition... » du menu Questions s'appelle maintenant « Participer... ».
- Instructions : les noms des menus et des boutons sont ceux de l'écran, et la page 5 indique dans quel cas le joueur juge lui-même sa réponse.

### Création de bases

- `make all` construit aussi une base d'exemple de 60 questions en anglais, à partir du dossier `lots/en`.
- L'en-tête des bases indique leur langue et le codage de leurs textes. Pour une base en anglais, ajoutez la ligne `L:EN` au fichier `.info` lu par `merge`.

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

## 1.03 (29 December 2026)

Saved games and question bases from earlier versions remain compatible.

### Game

- The game is in French and English. The first time it runs, it chooses French if the Apple IIgs Control Panel is set to French (display language or keyboard layout), and English otherwise.
- The last item of the Game menu changes the language at any time, even during a game. This choice is remembered in the `Trivial.Prefs` file.
- The questions follow the language of the game: `bases/genus` in French, `bases/genus.en` in English. Without an English base, the game in English uses the French one.
- The buttons of the open, save and alert dialogs are in the language of the game, no longer in that of the system.
- Quotation marks in questions follow the language of the base: « » in French, “ ” in English.
- An answer containing ü is compared as if it had a plain u.
- The board could appear black, depending on where the game was loaded in memory.
- The game crashed at launch if the `System:Tools` folder held a different `TOOL069` from the one in the `annexes` folder, such as the one that plays SoundSmith songs. The game does not change that file and no longer uses it.
- `TOOL069` now goes next to the game, with `ABOUT.MJK` and `ROCK.WBNK`: there is no longer anything to copy to `System:Tools` to hear the music of the About dialog. Without this file next to the game, the one in `System:Tools` is used, if it is the right one.
- The music of the About dialog could freeze the game, depending on the state of memory.
- In French, the "Edition..." item of the Questions menu is now called "Participer...".
- French instructions: the names of the menus and buttons match the screen, and page 5 says when players judge their own answer.

### Building question bases

- `make all` also builds a sample base of 60 questions in English, from the `lots/en` folder.
- The header of a base gives its language and the coding of its texts. For a base in English, add the line `L:EN` to the `.info` file read by `merge`.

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
