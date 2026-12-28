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
#include <memory.h>
#include "trivial.h"
#include "sounds.h"
#include "textes.h"
#include "outil69.h"

/* Memoire son des effets : une zone que la musique n'utilise pas, car elle
   garde sa banque de sons en memoire son pendant toute la partie */
#define TAMPON_DOC 0x8000

#define MEM_MUSIQUE 80000L      /* pour charger la banque de sons (64 Ko) */

static Boolean musiqueOuverte = FALSE, musiqueChargee = FALSE;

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

/* Demarre le Music Juke-box, qui demarre lui-meme le Sound Tool Set. Retourne
   FALSE sans rien signaler s'il manque quelque chose : l'appelant demarre
   alors le Sound Tool Set. Tout est verifie avant, car l'outil provoque une
   erreur systeme fatale si le Note Synthesizer (Tool025) est absent. */
Boolean OuvreMusique(Word id)
{
        static GSString32 musique = { 11, "9:ABOUT.MJK" };
        static GSString32 ondes = { 11, "1:ROCK.WBNK" };

        if (!Present(&musique) || !Present(&ondes))
                return FALSE;
        LoadOneTool(25, 0x0100);
        if (_toolErr)
                return FALSE;
        LoadOneTool(69, 0x0100);
        if (_toolErr)
                return FALSE;
        MJStartUp(id, 0);
        musiqueOuverte = !_toolErr;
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
        musiqueOuverte = musiqueChargee = FALSE;
        return TRUE;
}
