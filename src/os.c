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
#include "textes.h"

#include <window.h>
#include <gsos.h>
#include <stdio.h>
#include <types.h>


#define LTEXTE  1024    /* question et reponse codees, comme dans append.c */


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

/* Ouvre une base de questions, puis ferme celle qui etait ouverte. Retourne 0, ou
   un code d'erreur non nul : la base ouverte et infoRec sont alors inchanges */
int initBase(char *cheminBase, tInfoRec *infoRec)
{
   FILE *f;
   struct _index *ind = NULL;
   tInfoRec info;
   word l, debut;

   if (!(f = fopen(cheminBase, "rb"))) return errno ? errno : -1;
   memset(&info, 0, sizeof(info));      /* une ancienne base a un en-tete plus court */
   if (fread((char *)&l, sizeof(l), 1, f) == 1
       && l >= TAILLE_INFO_1
       && fread((char *)&info, l < sizeof(info) ? l : sizeof(info), 1, f) == 1
       && info.codage == CODAGE
       && info.nbQuest
       && !fseek(f, (long)l + 2, 0)
       && fread((char *)&debut, sizeof(debut), 1, f) == 1
       /* l'index doit tenir entre l'en-tete et la premiere question */
       && debut >= 4L + l + (long)info.nbQuest * sizeof(struct _index)
       && (ind = (struct _index *)malloc(debut))
       && fread((char *)ind, sizeof(struct _index), info.nbQuest, f)
              == info.nbQuest)
   {
       fermeBase();
       fbase = f;
       index = ind;
       *infoRec = info;
       nmax = n = info.nbQuest;
       baseOuverte = TRUE;
       return 0;
   }
   if (ind) free(ind);
   fclose(f);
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
        ErreurDisque(TXT(T_ERR_OUVRIR));
        return FALSE;
    }
    IODCB.refNum = closeDCB.refNum = openDCB.refNum;
    correct = Transfert(FALSE, &version, sizeof(version));
    if (correct && version > VERSION) {
        Close(&closeDCB);
        sprintf(verStr, "%.1d.%.1d", version / 256, version & 0x00ff);
        AlertWindow(0, (Pointer)&toVerStr, (Ref)TXT(T_ERR_VERSION));
        return FALSE;
    }
    correct = correct && Transfert(FALSE, &lu, sizeof(lu));
    Close(&closeDCB);
    if (!correct) {
        ErreurDisque(TXT(T_ERR_OUVRIR));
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
        ErreurDisque(TXT(T_ERR_SAUVER));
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
        ErreurDisque(TXT(T_ERR_SAUVER));
        return FALSE;
    }
    jeu.action = FALSE;
    return TRUE;
}

/* Preferences. GS/OS donne a @ le dossier de l'application ou, si elle est sur
   un serveur, celui de l'utilisateur. Sans ce fichier, ou s'il est impossible de
   l'ecrire, le jeu fonctionne normalement : rien n'est signale */

#define VERSION_PREFS 0x0100

static GSString32 cheminPrefs = { 15, "@:Trivial.Prefs" };
static struct {
    Word version;
    Word langue;
} prefs;

/* Ouvre les preferences, puis lit ou ecrit prefs. FALSE en cas d'echec */
static Boolean AccesPrefs(Boolean ecriture)
{
    static OpenRec ouvre = { 3 };
    static RefNumRec ferme = { 1 };
    Boolean correct;

    ouvre.pathname = (GSString255Ptr)&cheminPrefs;
    ouvre.requestAccess = ecriture ? writeEnable : readEnable;
    Open(&ouvre);
    if (_toolErr)
        return FALSE;
    IODCB.refNum = ferme.refNum = ouvre.refNum;
    correct = Transfert(ecriture, &prefs, sizeof(prefs));
    Close(&ferme);
    return correct;
}

/* Lit la langue choisie par l'utilisateur. FALSE s'il n'a rien choisi */
Boolean LirePrefs(Word *langue)
{
    if (!AccesPrefs(FALSE) || prefs.version != VERSION_PREFS
        || prefs.langue >= NB_LANGUES)
        return FALSE;
    *langue = prefs.langue;
    return TRUE;
}

void EcrirePrefs(Word langue)
{
    static CreateRec cree = { 5, (GSString255Ptr)&cheminPrefs, 0xc3, 0x5A, 0x6367 };

    prefs.version = VERSION_PREFS;
    prefs.langue = langue;
    Create(&cree);              /* erreur normale si le fichier existe */
    AccesPrefs(TRUE);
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
