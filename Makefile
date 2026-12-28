TARGETS = Trivial

# Question base, built from the lots: the game opens it as 9:bases:genus
BASE = bases/genus
# lots/ holds a small sample. Your own lots, with their genus.info, go in
# lots.prives/: it is ignored by git and used instead when it exists
LOTDIR = $(if $(wildcard lots.prives/LOT*),lots.prives,lots)
LOTS = $(sort $(wildcard $(LOTDIR)/LOT*))

# Music of the About dialog: the game looks for these files next to itself
MUSIQUE = ABOUT.MJK ROCK.WBNK

IIX = iix
CHTYP = iix chtyp
COMPILE = iix compile
ASSEMBLE = iix assemble
LINK = iix link
MACGEN = iix macgen

CFLAGS = -I -P cc=-i"src"

OBJECTS = obj/startup.a obj/main.a obj/dialogs.a obj/desk.a \
	obj/jfen.a obj/os.a obj/initdesk.a obj/sounds.a obj/ticons.a \
	obj/sons.a obj/dlgdata.a

all : obj macros objects $(TARGETS) $(BASE) $(MUSIQUE) annexes

# Remove a target whose recipe failed (a failed link still writes its output)
.DELETE_ON_ERROR:

.PHONY: all objects base annexes clean
clean:
	rm -f $(TARGETS) $(MUSIQUE)
	rm -rf obj macros

obj macros:
	mkdir $@

objects: $(OBJECTS)

Trivial: $(OBJECTS)
	$(LINK) \
	obj/startup obj/main obj/dialogs obj/desk obj/jfen obj/os \
	obj/initdesk obj/sounds obj/ticons obj/sons obj/dlgdata \
	keep=$@
	$(CHTYP) -t s16 $@

obj/%.ROOT: obj/%.A

macros/startup.mac: src/startup.asm
	$(MACGEN) src/startup.asm $@ 2/ainclude/m16.= 2/appleutil/m16.Util2

obj/startup.a: src/startup.asm macros/startup.mac src/trivial.pak.asm
	$(ASSEMBLE) src/startup.asm keep=obj/$$

# The structs in typedefs.h are shared by every module: rebuild all the C
# objects when any header changes
C_OBJECTS = obj/main.a obj/dialogs.a obj/desk.a obj/jfen.a obj/os.a \
	obj/initdesk.a obj/sounds.a

$(C_OBJECTS): $(wildcard src/*.h)

obj/main.a: src/main.c src/trivial.h src/initdesk.h
	$(COMPILE) $(CFLAGS) src/main.c keep=obj/$$

obj/dialogs.a: src/dialogs.c src/dialogs.h
	$(COMPILE) $(CFLAGS) src/dialogs.c keep=obj/$$

obj/desk.a: src/desk.c src/trivial.h
	$(COMPILE) $(CFLAGS) src/desk.c keep=obj/$$

obj/jfen.a: src/jfen.c src/trivial.h
	$(COMPILE) $(CFLAGS) src/jfen.c keep=obj/$$

obj/os.a: src/os.c src/trivial.h
	$(COMPILE) $(CFLAGS) src/os.c keep=obj/$$

obj/initdesk.a: src/initdesk.c src/initdesk.h
	$(COMPILE) $(CFLAGS) src/initdesk.c keep=obj/$$

obj/sounds.a: src/sounds.c src/sounds.h src/trivial.h
	$(COMPILE) $(CFLAGS) src/sounds.c keep=obj/$$

obj/ticons.a: src/ticons.asm src/fond.pak.asm
	$(ASSEMBLE) src/ticons.asm keep=obj/$$

obj/sons.a: src/sons.asm src/clap.asm
	$(ASSEMBLE) src/sons.asm keep=obj/$$

macros/dlgdata.mac: src/dlgdata.asm
	$(MACGEN) src/dlgdata.asm $@ 2/ainclude/m16.= 2/appleutil/m16.Util2

obj/dlgdata.a: src/dlgdata.asm macros/dlgdata.mac
	$(ASSEMBLE) src/dlgdata.asm keep=obj/$$

# Files supplied with the game: git does not keep the IIgs file types.
# Trivial.Icons only matches music files whose aux type is $6367
annexes:
	$(CHTYP) -t 0xBA -a 0x0100 annexes/TOOL069
	$(CHTYP) -t 0xCA -a 0x0000 annexes/Trivial.Icons
	$(CHTYP) -t 0x06 -a 0x6367 annexes/ABOUT.MJK
	$(CHTYP) -t 0x06 -a 0x6367 annexes/ROCK.WBNK

$(MUSIQUE): %: annexes/%
	cp annexes/$* $@
	$(CHTYP) -t 0x06 -a 0x6367 $@

# Tools used to build the question base
obj/append obj/merge: obj/%: tools/%.c src/typedefs.h | obj
	$(COMPILE) $(CFLAGS) tools/$*.c keep=obj/$$
	$(LINK) obj/$* keep=$@

base: $(BASE)

# append asks for a confirmation before creating a new base
$(BASE): $(LOTS) $(LOTDIR)/genus.info obj/append obj/merge
	rm -f obj/genus obj/genus.ind obj/genus.data
	for lot in $(LOTS); do \
		echo o | $(IIX) obj/append obj/genus $$lot || exit 1; \
	done
	cp $(LOTDIR)/genus.info obj/genus.info
	$(IIX) obj/merge obj/genus
	mkdir -p bases
	cp obj/genus $@
