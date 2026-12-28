# CLAUDE.md

Guidance for Claude Code (claude.ai/code) when working in this repository.

## What this is

A French-language Trivial Pursuit game for the Apple IIgs, written in 1989-1990 in ORCA/C and ORCA/M (65816) assembly, and since updated to build with ORCA/C 2.2 and ORCA/M 2.1. It is a GS/OS desktop application running in 320-mode Super Hi-Res, driven by the IIgs Toolbox (System 5.0 or later). UI text, identifiers and comments are in French: keep new ones French too.

## Building

Cross-compile on macOS with [GoldenGate](https://juiced.gs/store/golden-gate/) (`iix` on the PATH, libraries in `/Library/GoldenGate`):

```sh
make all      # objects in obj/, generated macros in macros/, application: ./Trivial,
              # question base: bases/genus
make base     # question base only
make clean
```

Build facts:

- A new source file must be added in three places in the `Makefile` (four for C, see `C_OBJECTS` below): `OBJECTS`, the link command, and its own compile rule. A missing one shows up as `Unresolved reference` errors at link time.
- The linker writes its output even when it fails; `.DELETE_ON_ERROR` removes it so the next `make` retries.
- Every C object depends on all of `src/*.h` in the `Makefile`, because the structs in `typedefs.h` are shared by every module. A new C source file must also be added to `C_OBJECTS`: objects built with different struct layouts link without any error and misbehave at run time.
- Object names mix `.a` and `.A`; this works because the macOS filesystem is case-insensitive.
- `obj/startup` must stay first in the link: it holds the initialization segment.
- The linker produces file type EXE ($B5, an ORCA shell program), so the `Makefile` then runs `iix chtyp -t s16` to make `Trivial` a GS/OS application (S16, $B3) that the Finder can launch.
- `keep=obj/$` is ORCA syntax (`$` = source base name), written `$$` in the `Makefile`.
- `MAKE.ORCA` and `TRIVIAL.LNK` are the original native scripts. They use the 1990 disk layout and are out of date (`sounds.c` is missing, for example).
- `bases/genus` is generated with `append` and `merge` (built in `obj/`) and is not tracked. Edit the lots, never the base. `make clean` leaves it in place.
- The lots come from `lots.prives/` when it exists, otherwise from `lots/`, a sample of 60 questions. **Never commit or publish `lots.prives/` or `bases/`**: they hold the original questions, which must stay out of this public repository.
- `dist/` (ignored) holds the release files. Build them from a fresh clone, so that they contain the sample base and not the private one. The bootable image (`-boot.po`) adds a minimal System 6.0.1 and the fonts the game loads (Geneva 10 and 12, Venice 12 and 14, Times 9); the game is named `Trivial.SYS16` there so that GS/OS starts it. Publish clean builds, not copies that an emulator has opened: it writes to them.

`make` builds `append` and `merge` in `obj/` for the question base. `control` and `corrige` have no make target. Each tool is a single file:

```sh
iix compile -I -P cc=-i"src" tools/merge.c 'keep=obj/$'
iix link obj/merge keep=merge
```

`annexes/` holds the files supplied with the game: `TOOL069`, the music, `Trivial.Icons` (Finder icons, type $CA) and `MJUKE.H`. The `annexes` target restores their file types, which git does not keep. `ABOUT.MJK` and `ROCK.WBNK` in the project root are ignored copies made by `make`, because the game looks for them next to itself: edit the ones in `annexes/`. `Trivial.Icons` matches files by name, type and aux type, so the music files need aux type $6367.

There are no automated tests. Checking behaviour means running `Trivial` in an emulator or on real hardware, with the question base (see below). A successful compile and link is not evidence that the UI works.

## Source layout

| File | Role |
| --- | --- |
| `src/startup.asm` | Initialization segment, run by the System Loader before the rest loads: unpacks the splash picture (`trivial.pak.asm`) straight to $E12000 |
| `src/main.c` | Globals, menu definitions, startup, `TaskMaster` event loop, menu dispatch, new game, quit |
| `src/initdesk.c` | Tool set startup and shutdown (`StartUpTools`), fatal error reporting (`SysErr`) |
| `src/desk.c` | The board: `cases[]` graph, legal moves, clicks on squares, turn outcome, drawing the desktop |
| `src/jfen.c` | Right-hand players window (modeless dialog): names, wedges, die, next player |
| `src/dialogs.c` | All modal dialogs: question/answer, answer matching, names, scores, instructions, about, open/save |
| `src/os.c` | Question base access and decoding, saved games |
| `src/sounds.c` | Sound on/off menu item, sample playback (`FFStartSound`), optional music of the About dialog |
| `src/outil69.h` | Calls of the Music Juke-box (Tool069) used by the game: same numbers as the original 1988 `MJUKE.H`, with ANSI prototypes |
| `src/dlgdata.asm` | Templates for the base info and theme choice dialogs |
| `src/ticons.asm` | Icons, and the packed board image `fondEcran` (from `fond.pak.asm`) |
| `src/sons.asm` | Sample data: `clap`, `dice`, `decu`, `yeah` |
| `src/typedefs.h`, `src/trivial.h` | Shared types and constants; `extern` declarations for globals and assembly data |
| `src/*.spch.c` | 1990 "SpeechToolKit" variant, K&R C, **not built**; leave alone unless asked |

`*.pak.asm`, `clap.asm`, `dice.asm`, `decu.asm` and `yeah.asm` are generated hex dumps (from a tool called TOSOURCE). Do not read or edit them by hand.

## How the game works

**Startup** (`main`): start tools → menus → `DecompacteFond` unpacks the board into `imageHdl` → `DessineFond` is installed as the desktop drawing routine → open the question base → players window → event loop.

**The board is the desktop, not a window.** `DessineFond` is called back by the Window Manager and redraws the board, the current player's face and the candidate squares from the global state. To update the board, change the state and call `RedessineFond()`. It is a Toolbox callback, so it sets the data bank register itself (`phb/phk/plb` ... `plb`); keep that.

**State** lives in two globals: `pJeu` (`PJeu`, the saved game: difficulty, die, turn, step, players) and `jeu` (`Jeu`, the session: file path, `nouveau` = never saved, `action` = unsaved changes).

**Turn cycle** (`pJeu.etape`):

1. `LANCER_DE`: clicking the die or pressing Return calls `LanceDe`, which rolls and calls `Chemins` to fill `pJeu.dest[]`.
2. `CHOISIR_CASE`: `ClickBureau` accepts a click on one of those squares, moves the player, then calls `Question`.
3. A right answer lets the player roll again; a wrong one calls `JoueurSuivant`.

**`cases[]` in `desk.c`** describes the 73 squares: type, centre x/y, and up to 6 neighbours (`-1` = none, compared as `0xff` because the field is a `Byte`).

- High nibble of `type`: 0 normal, 1 wedge square (QG), 2 centre, 3 roll again.
- Low nibble: theme 0-5, or the marker icon (6 centre, 7 die).
- `Explore` follows every path of exactly N steps without turning straight back. No position gives more than 7 destinations, which is exactly `MAXDEST`: there is no bounds check, so recheck this if the board changes.

**Winning**: a player with all six wedges (`camemberts == 0x3f`) on the centre square gets a question on the theme they have played least. Before that, the centre offers a free choice of theme.

**Answer matching** (`Compare` in `dialogs.c`): both strings are upper-cased with accents and some punctuation removed. An exact match is accepted (2); any common run of 4 characters is "probably right" (1) and the player confirms; otherwise it is "probably wrong" (0).

### Index conventions that are easy to mix up

- Themes are 0-5 in `cases[]`, `total[]`, `camemberts` and `ChoixTheme()`, but 1-6 in `DoQuestRep()`, `tQuestion.qSujet` and the question files.
- `pJeu.de` is 0-5 for faces 1-6; 6 means "click to roll".
- `pJeu.diff` is 1-3 (questions up to that level) or 4 (level 3 only).
- Player checkboxes are dialog items 1-6 for players 0-5.
- Menu item IDs (256-262, 270-278) are embedded in the `Menus[]` strings and repeated in `ExecMenu`, `DoSetDiff`, `Coche` and `sounds.c`.

## Data files

Integers are little-endian. Structs are written to disk as they are in memory, so **changing `PJeu` or `tInfoRec` breaks existing files**. `int`, `Word` and `Boolean` are 16-bit, and there is no padding.

**Saved game**: type $F6, aux type $6367. A version word (`VERSION`, $0100), then `PJeu`.

**Question base**: type $F5, aux type $6367. The open dialog lists only that type. `tools/merge.c` sets it, but transferred files often lose it: restore it with `iix chtyp -t 0xF5 -a 0x6367 <base>`. Opened at `9:bases:genus`, that is `bases/genus` next to the application; if that fails, the user is asked to locate one. `make` builds it from the lots.

1. Word: size of `tInfoRec` (214), then the `tInfoRec`.
2. Word: offset of the first question text.
3. Index, 7 bytes per question: `typeQuest` byte, card number word, text offset long. In `typeQuest`, bits 0-2 are the theme (1-6) and bits 3-5 the difficulty (1-3). Bit 7 means "already asked" and is only set in memory.
4. Per question: length word, then question and answer packed as 5-bit codes.

**Text packing**: three 5-bit codes per 16-bit word, stored high byte first, lowest bit unused. Codes 0 and 1 are escapes to the second and third tables of `litc()` in `os.c`. The encoder is `code()` in `tools/append.c`; the two must stay in step.

**Building a base**, starting from a text file (a "lot", such as those in `lots/`; `make base` runs steps 3 and 4 on them):

```text
GENUS
#card,theme,difficulty
Question
Réponse
```

1. `corrige -t lot > sorted`: sort by card, then theme.
2. `control lot`: check sequence and values, print statistics.
3. `append base lot`: encode and append to `base.ind` and `base.data`. The whole lot is checked first: a character that the packing cannot encode (such as `/`), a line over 254 characters or a missing answer stops it with the line number, and the base is left untouched. A base holds at most 9331 questions.
4. `merge base`: combine `base.info`, `base.ind` and `base.data` into `base`. The `#:` count in `base.info` must match the index.

In question text, `<` toggles italics and `"` becomes French guillemets when drawn (`Ecrit`).

## Character encodings

Source files are pure ASCII. Do not type accented characters into them. There are two conventions:

- **Strings drawn by QuickDraw or the Toolbox**: Mac OS Roman octal escapes, such as `\216` é, `\217` è, `\210` à, `\220` ê, `\235` ù, `\215` ç.
- **Text-mode output, `tools/` and question lots**: French ISO 646, where `{` is é, `}` is è, `@` is à, `|` is ù, `\` is ç and `[` is °. In lots, `^` and `~` before a vowel give a circumflex and a diaeresis.

## ORCA/C and Toolbox notes

- `"\p..."` is a Pascal string (length byte first). Player names in `pJeu` are Pascal strings; theme names and decoded questions are C strings.
- In `LETextBox2` and `AlertWindow` strings, `\1` starts a style command: `\1S` style, `\1J` justification, `\1C` colour, each followed by a word. Instruction pages end with `\33`.
- Toolbox callbacks are declared `pascal` and wrapped in `#pragma databank 1` / `0`, because the Toolbox does not set the data bank register. A callback that returns a value (the Standard File filters) also needs `#pragma toolparms 1` / `0`, or the result never reaches the stack; it can then no longer be called from C. Toolbox errors are in `_toolErr`.
- Assembly symbols shared with C need `objcase on`, since C names are case-sensitive.
- Sound samples are a length word followed by raw 8-bit data. `FFStartSound` works in 256-byte pages, so a partial last page is dropped.
- The About dialog music (`MJ...` calls, Music Juke-box, Tool069) is optional and must stay silent when anything is missing. It needs `TOOL069` in `System:Tools`, and `ABOUT.MJK` and `ROCK.WBNK` next to the application. All three are in `annexes/`. `MJUKE.H`, also there, is the original 1988 header, kept for reference and not used. ORCA/C looks in the project root before `src/`: never put a header in the root with the name of one in `src/`. Go through `OuvreMusique` and the related functions in `sounds.c`, never call `MJ...` directly: the tool calls `SysFailMgr` (fatal) when the Note Synthesizer (Tool025) is missing or memory runs out.
- `MJStartUp` and `MJShutDown` start and stop the Sound Tool Set themselves. `MJMount` fills the 64 KB of sound RAM with the wave bank for the whole session, so `JoueSon` plays its samples in pages $80-$81, which the music does not use.

## Reference documentation

The sibling repository `../appleiigs-tech-doc` holds the Apple IIgs manuals as cross-linked Markdown. Check it for Toolbox and GS/OS behaviour rather than relying on memory.

| Need | Where |
| --- | --- |
| Toolbox calls | `toolbox-reference/md/` |
| GS/OS calls, file types, load segments (OMF) | `gsos-reference/md/` (`ch07`, `appE`, `appF`) |
| Super Hi-Res, sound hardware, memory map, 65816 | `hardware-reference/md/` |
| Soft switches such as $C029, vectors | `firmware-reference/md/` (`appE`, `appD`) |
| Device drivers | `gsos-device-driver-reference/md/` |
| ORCA/C compiler and libraries | `orca_c/` |

- Each manual has an `index.md`, and a `registry.json` that maps a call name to its file and anchor. To find a call: `grep -n '"name": "TaskMaster"' -A 4 ../appleiigs-tech-doc/toolbox-reference/md/registry.json`.
- Toolbox chapters 3-25 come from Volumes 1-2. Chapters 26-52 come from Volume 3 and cover System 5.0 changes, so check both. `AlertWindow` and `StartUpTools`, for example, are only in chapters 52 and 51.
- Values marked `[?]` were hard to read in the scan: cross-check them.
- `orca_c/ORCA_C_2.2_Manual.txt` uses CR line endings, so `grep` sees a single line. Convert it first: `LC_ALL=C tr '\r' '\n' < ORCA_C_2.2_Manual.txt`.
