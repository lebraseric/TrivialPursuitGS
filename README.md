# Trivial Pursuit pour l'Apple IIgs

<img src="images/plateau.png" alt="Le plateau de jeu et la liste des joueurs / The game board and the list of players" width="640">

Ceci est le jeu Trivial Pursuit pour l'Apple IIgs. À l'époque, en 1989, mon ami Stéphane et moi avons commencé à programmer ce jeu. Il a ensuite été publié en tant que logiciel gratuit en 1990.

Le jeu est en français et en anglais. Au premier lancement, il choisit le français si le tableau de bord de l'Apple IIgs est réglé en français (langue d'affichage ou clavier), l'anglais sinon. Le dernier article du menu Jeu passe d'une langue à l'autre, et le jeu retient ce choix dans le fichier `Trivial.Prefs`.

La compilation à partir des sources nécessite un Apple IIgs avec GS/OS 5.0 ou ultérieur et ORCA/C installé. Alternativement, vous pouvez utiliser la couche d'émulation GoldenGate afin d'effectuer une compilation croisée sur un PC ou un Mac moderne. La version actuelle se compile avec ORCA/C 2.2 et ORCA/M 2.1 ; seule la version d'origine de 1990 (commit 2eef67c) nécessite ORCA/C 1.1.

Avec GoldenGate, `make all` produit l'application `Trivial` et deux petites bases d'exemple de 60 questions, `bases/genus` en français et `bases/genus.en` en anglais, construites à partir des textes des dossiers `lots` et `lots/en`. Elles suffisent pour essayer le jeu ; pour utiliser vos propres questions, placez vos lots et leur fichier `genus.info` dans un dossier `lots.prives` (en français) ou `lots.prives/en` (en anglais, avec la ligne `L:EN` dans `genus.info`).

### Téléchargement

La [page des versions](https://github.com/lebraseric/TrivialPursuitGS/releases) propose le jeu prêt à l'emploi : une archive ShrinkIt (`.SHK`), une image de disque ProDOS (`.po`) et une image de disque amorçable (`-boot.po`) qui lance directement le jeu.

### Installation

`make all` prépare aussi les fichiers du dossier `annexes` et leur redonne leur type de fichier, que git ne conserve pas. Copiez les fichiers en conservant ces types :

| Fichier | Destination |
| --- | --- |
| `Trivial` et le dossier `bases` | Le même dossier, au choix |
| `ABOUT.MJK` et `ROCK.WBNK` (facultatifs) | À côté de `Trivial` |
| `annexes/TOOL069` (facultatif) | Le dossier `System:Tools` du disque de démarrage |
| `annexes/Trivial.Icons` (facultatif) | Le dossier `Icons` à la racine du disque de démarrage |

**Musique.** Le dialogue « A propos » peut jouer une musique, grâce au Music Juke-box de Stephan Hadinger. Il faut pour cela `TOOL069`, `ABOUT.MJK` et `ROCK.WBNK`. S'il en manque un, le jeu fonctionne normalement, sans musique. Si votre dossier `System:Tools` contient déjà un autre `TOOL069`, ne le remplacez pas sans en garder une copie : d'autres programmes utilisent ce numéro, notamment pour jouer les musiques de SoundSmith. Le jeu fonctionne avec lui, sans musique. `TOOL069` et son en-tête C d'origine, `annexes/MJUKE.H`, sont © 1988 Stephan Hadinger.

**Icônes.** `Trivial.Icons` donne leurs icônes dans le Finder au jeu, aux bases de questions, aux parties sauvegardées et aux fichiers de musique. Le Finder lit ce fichier à son lancement : redémarrez après l'avoir copié. Si une icône n'apparaît pas, vérifiez le type du fichier concerné.

**Polices.** Le jeu utilise Geneva 10 et 12, Venice 12 et 14 et Times 9. Si l'une d'elles manque dans le dossier `System:Fonts` du disque de démarrage, le système la remplace par une autre : le jeu fonctionne, mais son affichage est moins soigné. Ces polices font partie du système de l'Apple IIgs.

## English introduction

This is a Trivial Pursuit game for the Apple IIgs. Back then, in 1989, my friend Stéphane and I started programming this game. It was then released as freeware in 1990.

The game is in French and English. The first time it runs, it chooses French if the Apple IIgs Control Panel is set to French (display language or keyboard layout), and English otherwise. The last item of the Game menu switches between the two languages, and the game remembers this choice in the `Trivial.Prefs` file.

Compiling from source requires an Apple IIgs with GS/OS 5.0 or later and ORCA/C installed. Alternatively, you can use the GoldenGate emulation layer in order to cross-compile on a modern PC or Mac. The current version compiles with ORCA/C 2.2 and ORCA/M 2.1; only the original 1990 release (commit 2eef67c) requires ORCA/C 1.1.

With GoldenGate, `make all` produces the `Trivial` application and two small sample bases of 60 questions, `bases/genus` in French and `bases/genus.en` in English, built from the text files in the `lots` and `lots/en` folders. They are enough to try the game; to use your own questions, put your lots and their `genus.info` file in a `lots.prives` folder (in French) or `lots.prives/en` (in English, with the line `L:EN` in `genus.info`).

### Download

The [releases page](https://github.com/lebraseric/TrivialPursuitGS/releases) has the game ready to use: a ShrinkIt archive (`.SHK`), a ProDOS disk image (`.po`) and a bootable disk image (`-boot.po`) that starts straight into the game.

### Installation

`make all` also prepares the files in the `annexes` folder and restores their file types, which git does not keep. Copy the files with these types intact:

| File | Destination |
| --- | --- |
| `Trivial` and the `bases` folder | Any folder, both in the same one |
| `ABOUT.MJK` and `ROCK.WBNK` (optional) | Next to `Trivial` |
| `annexes/TOOL069` (optional) | The `System:Tools` folder of the startup disk |
| `annexes/Trivial.Icons` (optional) | The `Icons` folder at the root of the startup disk |

**Music.** The About dialog can play music, using Stephan Hadinger's Music Juke-box. This requires `TOOL069`, `ABOUT.MJK` and `ROCK.WBNK`. If any of them is missing, the game runs normally, without music. If your `System:Tools` folder already holds a different `TOOL069`, do not replace it without keeping a copy: other programs use this number, notably to play SoundSmith songs. The game works with it, without music. `TOOL069` and its original C header, `annexes/MJUKE.H`, are © 1988 Stephan Hadinger.

**Icons.** `Trivial.Icons` gives the game, the question bases, the saved games and the music files their icons in the Finder. The Finder reads this file when it starts: restart after copying it. If an icon does not appear, check the type of the file concerned.

**Fonts.** The game uses Geneva 10 and 12, Venice 12 and 14, and Times 9. If one of them is missing from the `System:Fonts` folder of the startup disk, the system substitutes another: the game works, but does not look as good. These fonts are part of the Apple IIgs system software.
