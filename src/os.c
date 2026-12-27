/*
 *  os.1 -- Acces fichiers
 */


/*  Header application  */

#include "trivial.h"


/*  Headers C standards  */

#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


/*  Headers Toolbox  */

#include "os.h"

#include <window.h>
#include <gsos.h>
#include <stdio.h>
#include <types.h>


#define LTEXTE  1024    /* question et reponse codees, comme dans append.c */

#define ERR_OUVRIR "33/Erreur disque $*0 : impossible d'ouvrir la partie./^#0"
#define ERR_SAUVER "33/Erreur disque $*0 : la partie n'est pas sauv\216e./^#0"


/*  Variables statiques  */

static FILE *fbase;
static char *p, *fin;
static Word erreurDisque;
static word t, n, nmax;
static Boolean baseOuverte = FALSE;
static struct _index {
   char typeQuest;
   word carte;
   long adrQuest;
} *index;
static OpenRec openDCB = { 15, 0, &jeu.chemin };
static IORec IODCB = { 5 };
static RefNumRec closeDCB = { 1 };

static int decode(tQuestion *, long, FILE *);
static void litchamps(register char *);
static char litc(void);
static char nextc(void);

/* Ouvre une base de questions. Retourne 0, ou un code d'erreur non nul */
int initBase(char *cheminBase, tInfoRec *infoRec)
{
   word l, debut;

   if (!(fbase = fopen(cheminBase, "rb"))) return errno ? errno : -1;
   index = NULL;
   if (fread((char *)&l, sizeof(l), 1, fbase) == 1
       && l >= sizeof(tInfoRec)
       && fread((char *)infoRec, sizeof(tInfoRec), 1, fbase) == 1
       && infoRec->nbQuest
       && !fseek(fbase, (long)l + 2, 0)
       && fread((char *)&debut, sizeof(debut), 1, fbase) == 1
       /* l'index doit tenir entre l'en-tete et la premiere question */
       && debut >= 4L + l + (long)infoRec->nbQuest * sizeof(struct _index)
       && (index = (struct _index *)malloc(debut))
       && fread((char *)index, sizeof(struct _index), infoRec->nbQuest, fbase)
              == infoRec->nbQuest)
   {
       nmax = n = infoRec->nbQuest;
       baseOuverte = TRUE;
       return 0;
   }
   if (index) free(index);
   fclose(fbase);
   return -1;
}

void reInitBase(void)
{
   word i;

   for (i=0; i<nmax; index[i++].typeQuest &= 0x7f);
   n = nmax;
}

int nouvQuest(tQuestion *question)
{
   word i, j, d, rc;

   d = question->qDiff <= 3 ? question->qDiff : 3;
   if (n) {
       i = rand() % nmax;
       for (j = 0; ((word)(index[i].typeQuest & 0x07) != question->qSujet
                   || (word)(index[i].typeQuest >> 3 & 0x07) > d
                   || index[i].typeQuest & 0x80
                   || question->qDiff == 4
                        && (word)(index[i].typeQuest >> 3 & 0x07) != 3)
                   && j < nmax; j++)
       {
           i++;
           if (i == nmax) i = 0;
       }
       if (j < nmax) {
           question->qCarte = index[i].carte;
           question->qDiff = (word)(index[i].typeQuest >> 3 & 0x07);
           rc = decode(question, index[i].adrQuest, fbase);
           index[i].typeQuest |= 0x80;
           n--;
       }
       else
           rc = -3;
   }
   else
       rc = -2;
   return rc;
}

static void ErreurDisque(char *message)
{
    char code[5];
    Pointer toCode = code;

    /* pas d'erreur signalee : lecture ou ecriture incomplete */
    sprintf(code, "%.4X", erreurDisque ? erreurDisque : eofEncountered);
    AlertWindow(0, (Pointer)&toCode, (Ref)message);
}

/* Lit ou ecrit un bloc entier. Retourne FALSE en cas d'erreur */
static Boolean Transfert(Boolean ecriture, void *donnees, Word taille)
{
    IODCB.dataBuffer = (Pointer)donnees;
    IODCB.requestCount = (LongWord)taille;
    IODCB.transferCount = 0;
    if (ecriture)
        Write(&IODCB);
    else
        Read(&IODCB);
    erreurDisque = _toolErr;
    return !erreurDisque && IODCB.transferCount == IODCB.requestCount;
}

/* Lit la partie jeu.chemin. En cas d'echec, la partie en cours est intacte */
Boolean Ouvrir(void)
{
    static PJeu lu;
    Word version;
    char verStr[8];
    Pointer toVerStr = verStr;
    Boolean correct;

    Open(&openDCB);
    if (erreurDisque = _toolErr) {
        ErreurDisque(ERR_OUVRIR);
        return FALSE;
    }
    IODCB.refNum = closeDCB.refNum = openDCB.refNum;
    correct = Transfert(FALSE, &version, sizeof(version));
    if (correct && version > VERSION) {
        Close(&closeDCB);
        sprintf(verStr, "%.1d.%.1d", version / 256, version & 0x00ff);
        AlertWindow(0, (Pointer)&toVerStr,
                (Ref)"33/Jeu sauvegard\216 avec Trivial Pursuit version *0./^#6");
        return FALSE;
    }
    correct = correct && Transfert(FALSE, &lu, sizeof(lu));
    Close(&closeDCB);
    if (!correct) {
        ErreurDisque(ERR_OUVRIR);
        return FALSE;
    }
    pJeu = lu;
    return TRUE;
}

/* Ecrit la partie dans jeu.chemin. En cas d'echec, jeu.action ne change pas */
Boolean Enregistrer(void)
{
    static CreateRec createDCB = { 7, &jeu.chemin, 0xc3, 0xF6, 0x6367};
    static Word version = VERSION;
    Boolean correct;

    Create(&createDCB);
    erreurDisque = _toolErr;
    if (!erreurDisque || erreurDisque == dupPathname) {
        Open(&openDCB);
        erreurDisque = _toolErr;
    }
    if (erreurDisque) {
        ErreurDisque(ERR_SAUVER);
        return FALSE;
    }
    IODCB.refNum = closeDCB.refNum = openDCB.refNum;
    correct = Transfert(TRUE, &version, sizeof(version))
           && Transfert(TRUE, &pJeu, sizeof(pJeu));
    Close(&closeDCB);
    if (correct && _toolErr) {      /* ecriture differee jusqu'a la fermeture */
        erreurDisque = _toolErr;
        correct = FALSE;
    }
    if (!correct) {
        ErreurDisque(ERR_SAUVER);
        return FALSE;
    }
    jeu.action = FALSE;
    return TRUE;
}

int fermeBase(void)
{
    if (baseOuverte) {
        fclose(fbase);
        free(index);
        baseOuverte = FALSE;
        return 0;
    }
}

static int decode(tQuestion *question, long loc, FILE *fic)
{
   word l;
   static char buffer[LTEXTE];

   if (fseek(fic, loc, 0)
       || fread((char *)&l, sizeof(l), 1, fic) != 1
       || l > sizeof(buffer)
       || fread(buffer, 1, l, fic) != l) return errno ? errno : -1;
   p = buffer; fin = buffer + l; t=0;
   litchamps(question->qQuestion);
   litchamps(question->qReponse);
   return 0;
}

/* Decode un texte, limite a 255 caracteres */
static void litchamps(register char *dest)
{
   char c;
   word i = 0;

   while (c = litc())
       if (i < 255) {
           *dest++ = c;
           i++;
       }
   *dest = '\0';
}

static char litc(void)
{
    static char table[3][32] = {
        {0,0,' ',0x88,0x8e,0x8f,'a','b','c','d','e','f','g','h','i','j','k','l',
        'm','n','o','p','q','r','s','t','u','v','w','x','y','z'},
        {'\0','!','"',0x89,0x9d,'%','&','\'','(',')',0x99,'+',',','-','.',0x8d,
        '0','1','2','3','4','5','6','7','8','9',':',';','<','=',0xa1,'?'},
        {0x90,0x91,0x94,0x95,0x9e,0x9f,'A','B','C','D','E','F','G','H','I','J','K',
        'L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z'}
    };
    char c;

    switch (c = nextc()) {
        case 0 : c = table[1][nextc()];
                 break;
        case 1 : c = table[2][nextc()];
                 break;
        default : c = table[0][c];
    }
    return c;
}

static char nextc(void)
{
   static union {
       word utw;
       char utc[2];
   } ut;

   if (t)
       t--;
   else {
       if (p < fin) {
           ut.utc[1] = *p++;
           ut.utc[0] = *p++;
       } else
           ut.utw = 0;          /* texte tronque : force la fin de chaine */
       t = 2;
   }
   return (char)(ut.utw >> (5 * t + 1) & 0x001f);
}
