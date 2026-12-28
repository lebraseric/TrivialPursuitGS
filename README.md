# Trivial Pursuit pour l'Apple IIgs

Ceci est le jeu Trivial Pursuit pour l'Apple IIgs. A l'époque, en 1989, mon ami Stéphane et moi avons commencé à programmer ce jeu. Il a ensuite été publié en tant que logiciel gratuit en 1990.

Notez que jusqu'à présent, le jeu est exclusivement en français !

La compilation à partir des sources nécessite un Apple IIgs avec GS/OS 5.0 ou ultérieur et ORCA/C installé. Alternativement, vous pouvez utiliser la couche d'émulation GoldenGate afin d'effectuer une compilation croisée sur un PC ou un Mac moderne. La version actuelle se compile avec ORCA/C 2.2 et ORCA/M 2.1 ; seule la version d'origine de 1990 (commit 2eef67c) nécessite ORCA/C 1.1.

Avec GoldenGate, `make all` produit l'application `trivial` et une petite base d'exemple de 60 questions, `bases/genus`, construite à partir des textes du dossier `lots`. Elle suffit pour essayer le jeu ; pour utiliser vos propres questions, placez vos lots et leur fichier `genus.info` dans un dossier `lots.prives`. Pour jouer, copiez `trivial` et le dossier `bases` au même endroit, en conservant les types de fichiers.

Le dialogue « A propos » peut jouer une musique, grâce au Music Juke-box de Stephan Hadinger. Pour l'entendre, copiez `TOOL069` dans le dossier `System:Tools` du disque de démarrage, puis `ABOUT.MJK` et `ROCK.WBNK` à côté de `trivial`. Ces fichiers sont fournis ici, et `make all` leur redonne leur type de fichier, que git ne conserve pas. S'il en manque un, le jeu fonctionne normalement, sans musique. `TOOL069` et son en-tête C d'origine, `MJUKE.H`, sont © 1988 Stephan Hadinger.

## English introduction

This is Trivial Pursuit game for the Apple IIgs. Back then, in 1989, my friend Stéphane and I started programming this game. It was then released as freeware in 1990.

Note that so far, the game is exclusively in French!

Compiling from source requires an Apple IIgs with GS/OS 5.0 or later and ORCA/C installed. Alternatively, you can use the GoldenGate emulation layer in order to cross-compile on a modern PC or Mac. The current version compiles with ORCA/C 2.2 and ORCA/M 2.1; only the original 1990 release (commit 2eef67c) requires ORCA/C 1.1.

With GoldenGate, `make all` produces the `trivial` application and a small sample base of 60 questions, `bases/genus`, built from the text files in the `lots` folder. It is enough to try the game; to use your own questions, put your lots and their `genus.info` file in a `lots.prives` folder. To play, copy `trivial` and the `bases` folder to the same place, keeping their file types.

The About dialog can play music, using Stephan Hadinger's Music Juke-box. To hear it, copy `TOOL069` to the `System:Tools` folder of the startup disk, and `ABOUT.MJK` and `ROCK.WBNK` next to `trivial`. These files are supplied here, and `make all` restores their file types, which git does not keep. If any of them is missing, the game runs normally, without music. `TOOL069` and its original C header, `MJUKE.H`, are © 1988 Stephan Hadinger.
