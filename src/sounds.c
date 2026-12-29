/*
 *  Trivial Pursuit GS
 *
 *  Sound management
 */

#include <types.h>
#include <sound.h>
#include <menu.h>
#include <gsos.h>
#include <locator.h>
#include <loader.h>
#include <memory.h>
#include <string.h>
#include "trivial.h"
#include "sounds.h"
#include "textes.h"
#include "outil69.h"

/* Memoire son des effets : une zone que la musique n'utilise pas, car elle
   garde sa banque de sons en memoire son pendant toute la partie */
#define TAMPON_DOC 0x8000

/* Bloc que l'outil demande : verrouille, fixe, en banc 0, sans alignement */
#define TAILLE_PAGES 512L
#define BANC_0       0xC001
#define MAX_CALES    16

#define SON          8          /* numero du Sound Tool Set */
#define MUSIQUE      69         /* numero du Music Juke-box */
#define NB_FONCTIONS 18         /* y compris le compte lui-meme */
/* Nouvel identifiant memoire, de type application : le systeme refuse d'en creer
   un du type des outils (0x4000), avec l'erreur 0x0301 */
#define ID_OUTIL     0x1000

#define MEM_MUSIQUE 80000L      /* pour charger la banque de sons (64 Ko) */

static Boolean musiqueOuverte = FALSE, musiqueChargee = FALSE;
static Word idOutil = 0;        /* l'outil charge du dossier du jeu, sinon 0 */

void DoActiveSon(void)
{
         if (sonActif) {
                sonActif=FALSE;
                SetMItemName(TXT(T_SON_INACTIF), 278);
         }
         else {
                sonActif=TRUE;
                SetMItemName(TXT(T_SON_ACTIF), 278);
        }
}

void JoueSon(DataBlock *son, Word vitesse, Word generateur)
{
        static SoundParamBlock sonParms;

        sonParms.waveStart = son->data;
        sonParms.waveSize = son->length/256;
        sonParms.freqOffset = vitesse;
        sonParms.docBuffer = TAMPON_DOC;
        sonParms.bufferSize = 0;
        sonParms.volSetting = 250;
        sonParms.nextWavePtr = 0;
        FFStopSound(0x0001 << generateur);
        FFStartSound(0x0001 | generateur << 8 | generateur << 12, (Pointer)&sonParms);
}

static Boolean Present(GSString32 *chemin)
{
        static FileInfoRecGS info;

        info.pCount = 2;
        info.pathname = (GSString255Ptr)chemin;
        GetFileInfoGS(&info);
        return !_toolErr;
}

/* Verifie que cet outil 69 est bien le Music Juke-box attendu. Il en existe un
   autre, dont le StartUp n'a qu'un parametre : l'appeler decale la pile et plante.
   La table d'un outil commence par le nombre de ses fonctions, puis donne l'adresse
   moins 1 de chacune ; celle-ci est suivie du nom de l'auteur */
static Boolean OutilConnu(LongWord *table)
{
        static char auteur[] = "Stephan HADINGER";
        /* lda 7,s  sta >mode  lda 9,s  sta >id : deux parametres */
        static Byte debut[] = { 0xA3, 0x07, 0x8F, 0xA3, 0x09, 0x8F };
        Pointer code;

        if (!table || *table != NB_FONCTIONS
            || memcmp((Pointer)(table + NB_FONCTIONS) + 9, auteur, sizeof(auteur) - 1))
                return FALSE;
        code = (Pointer)((table[2] & 0x00ffffff) + 1);
        return !memcmp(code, debut, 3) && !memcmp(code + 6, debut + 3, 3);
}

/* Libere l'outil charge du dossier du jeu */
static void LibereOutil(void)
{
        if (idOutil)
                UserShutDown(idOutil, 0);
        idOutil = 0;
}

/* Installe le Music Juke-box comme outil prive de l'application : celui du dossier
   du jeu, sinon celui de System:Tools. L'outil 69 du systeme n'est pas modifie, car
   d'autres programmes utilisent ce numero */
static Boolean InstalleOutil(void)
{
        static GSString32 fichier = { 9, "9:TOOL069" };
        InitialLoadOutputRec charge;
        Pointer table;

        charge = InitialLoad2(ID_OUTIL, (Pointer)&fichier, 1, 1);
        if (!_toolErr) {
                idOutil = charge.userID;
                table = charge.startAddr;
                if (!OutilConnu((LongWord *)table))
                        LibereOutil();
        }
        if (!idOutil) {
                LoadOneTool(MUSIQUE, 0x0100);
                if (_toolErr)
                        return FALSE;
                table = GetTSPtr(sysTool, MUSIQUE);
                if (_toolErr || !OutilConnu((LongWord *)table))
                        return FALSE;
        }
        SetTSPtr(userTool, MUSIQUE, table);
        if (_toolErr) {
                LibereOutil();
                return FALSE;
        }
        return TRUE;
}

/* Le Music Juke-box prend 512 octets en banc 0 sans demander qu'ils soient alignes
   sur une page, puis les donne au Sound Tool Set et au Note Synthesizer, qui
   l'exigent : sinon, le jeu se bloque ou plante des que la musique joue. Le
   Memory Manager donne deux fois de suite la meme place : on essaie donc avant
   l'outil, en placant des cales tant que la place n'est pas alignee. Retourne
   FALSE si c'est impossible */
static Boolean AlignePage(Word id, Handle *cales, Word *nCales)
{
        Handle essai;
        Word ecart;

        while (*nCales < MAX_CALES) {
                essai = NewHandle(TAILLE_PAGES, id, BANC_0, 0L);
                if (_toolErr)
                        return FALSE;   /* l'outil ferait une erreur fatale */
                ecart = (Word)(LongWord)*essai & 0xff;
                DisposeHandle(essai);
                if (!ecart)
                        return TRUE;
                cales[*nCales] = NewHandle(256L - ecart, id, BANC_0, 0L);
                if (_toolErr)
                        return FALSE;
                (*nCales)++;
        }
        return FALSE;
}

/* Demarre le Music Juke-box, qui demarre lui-meme le Sound Tool Set. Retourne
   FALSE sans rien signaler s'il manque quelque chose : l'appelant demarre
   alors le Sound Tool Set. Tout est verifie avant, car l'outil provoque une
   erreur systeme fatale si le Note Synthesizer (Tool025) est absent. */
Boolean OuvreMusique(Word id)
{
        static GSString32 musique = { 11, "9:ABOUT.MJK" };
        static GSString32 ondes = { 11, "1:ROCK.WBNK" };
        Handle cales[MAX_CALES];
        Word nCales = 0;

        if (!Present(&musique) || !Present(&ondes))
                return FALSE;
        LoadOneTool(25, 0x0100);
        if (_toolErr)
                return FALSE;
        if (!InstalleOutil())
                return FALSE;
        if (AlignePage(id, cales, &nCales)) {
                MJStartUp(id, 0);
                musiqueOuverte = !_toolErr;
        }
        while (nCales)
                DisposeHandle(cales[--nCales]);
        /* verifie la page que le Sound Tool Set a vraiment recue */
        if (musiqueOuverte && ((Word)(LongWord)GetWAP(0, SON) & 0xff))
                FermeMusique();
        if (!musiqueOuverte)
                LibereOutil();
        return musiqueOuverte;
}

/* Charge la musique et sa banque de sons */
void ChargeMusique(void)
{
        static char chemin[] = "\p9/ABOUT.MJK";

        if (!musiqueOuverte)
                return;
        CompactMem();
        if (MaxBlock() < MEM_MUSIQUE)   /* sinon, erreur systeme fatale */
                return;
        MJMount(chemin, 1);
        musiqueChargee = !_toolErr;
}

void JoueMusique(void)
{
        if (musiqueChargee && sonActif)
                MJPlay(1);
}

void StoppeMusique(void)
{
        if (musiqueChargee)
                MJStop();
}

/* Arrete aussi le Sound Tool Set. Retourne FALSE s'il reste a arreter */
Boolean FermeMusique(void)
{
        if (!musiqueOuverte)
                return FALSE;
        MJShutDown();
        LibereOutil();
        musiqueOuverte = musiqueChargee = FALSE;
        return TRUE;
}
