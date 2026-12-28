/*
 *  main.1 -- Module principal de Trivial Pursuit
 */


/*  Headers application  */

#include "trivial.h"
#include "initdesk.h"
#include "typedefs.h"
#include "desk.h"
#include "jfen.h"
#include "sounds.h"
#include "os.h"
#include "dialogs.h"
#include "textes.h"

/*  Headers C standards  */

#include <string.h>
#include <stdlib.h>


/*  Headers Toolbox  */

#include <types.h>
#include <memory.h>
#include <misctool.h>
#include <quickdraw.h>
#include <font.h>
#include <event.h>
#include <window.h>
#include <menu.h>
#include <dialog.h>
#include <desk.h>
#include <gsos.h>
// #include <mjuke.h>


Boolean sonActif= TRUE;
WmTaskRec tache;
tInfoRec InfoRec;
Jeu jeu;
PJeu pJeu = { 3, 6, 0, 0 };
Ecran **imageHdl;


/* Base de questions de chaque langue. Sans base anglaise, le jeu en anglais prend
   la base francaise */
static char *cheminBase[NB_LANGUES] = { "9:bases:genus", "9:bases:genus.en" };
static int Init_Defaut;         /* non nul : base designee par l'utilisateur */

/* Dans l'ordre d'insertion : chaque menu se place devant les precedents */
#define NB_MENUS 5

static Word Menus[NB_MENUS] = {
    T_MENU_QUESTIONS, T_MENU_JEU, T_MENU_EDITION, T_MENU_FICHIER, T_MENU_POMME
};


static Boolean nonFini = TRUE;
static Pointer border = (Pointer)0x00e1c034;
static int old_border;


static void ByeBye(void);
static void FinBase(void);
static void InitFont(void);
static void ActivationFen(void);
static void ExecMenu(int art);
static void DoQuitter(void);
static void DoNouveau(void);
static void DoSetDiff(int article);
static void LangueInitiale(void);
static void DoLangue(void);
static void OteMenus(int NbreMenus);
static void PlaceMenus(int NbreMenus);
static void DecompacteFond(void);
static void ColorCycle(void);

main()
{
    int code, rc, Init_Get;

    old_border = *border;
    *border = 0x04;
    atexit(ByeBye);
    LangueInitiale();       /* avant InitTools, qui peut afficher une erreur */
    if (rc = InitTools(mode320))
        exit(rc);
    /* apres InitTools : la base est fermee avant l'arret des outils */
    atexit(FinBase);
    srand((word)TickCount());   /* init du generateur pseudo-aleatoire */
    PlaceMenus(NB_MENUS);
    DecompacteFond();
    SetColorTable(0, (**imageHdl).tableCoul[0]);
    Desktop(SetDeskPat, (Long)DessineFond);
    ChargeMusique();
    InitFont();
    Init_Defaut = initBase(cheminBase[langue], &InfoRec);
    if (Init_Defaut && langue != FRANCAIS)
        Init_Defaut = initBase(cheminBase[FRANCAIS], &InfoRec);
    if (Init_Defaut)
        Init_Get = OuBase();
    if ((!Init_Defaut) || (!Init_Get)) {
        InitJoueursDialog();
        jeu.action = FALSE;
        DoNouveau();
        ColorCycle();
        InitCursor();
        tache.wmTaskMask = 0x1FFF;
        FlushEvents(everyEvent & ~mDownMask & ~mUpMask, 0);
        do {
            if (!(code = TaskMaster(everyEvent, &tache)))
                continue;
            switch (code) {
                case activateEvt :
                    ActivationFen();
                    break;
                case wInDesk :
                    ClickBureau();
                    break;
                case wInMenuBar :
                    ExecMenu((int)tache.wmTaskData);
                    break;
                case keyDownEvt :
                    if ((tache.message & 0xff) == '\r') {
                        LanceDe();
                        jeu.action = TRUE;
                    }
                    break;
            }
            if (IsDialogEvent(&tache))
                DoModelessEvent();
        } while (nonFini);
    }
}

void FinBase(void)
{
    fermeBase();
}

void ByeBye(void)
{
    *border = old_border;
}

void InitFont(void)
{
    InstallFont((FontID){ geneva, 0, 10 }, 0);
    InstallFont((FontID){ geneva, 0, 12 }, 0);
    InstallFont((FontID){ venice, 0, 14 }, 0);
    InstallFont((FontID){ times, 0, 9 }, 0);
    InstallFont((FontID){ shaston, 0, 8 }, 0);
}

void ActivationFen(void)
{
    if (tache.modifiers & activeFlag)
        SetMenuFlag(disableMenu, 3);
    else
        SetMenuFlag(enableMenu, 3);
    DrawMenuBar();
}

void ExecMenu(int art)
{
    switch (art) {
        case 256 : DoAbout(); break;
        case 257 : DoQuitter(); break;
        case 258 : DoNouveau(); break;
        case 259 : DoOuvrir(); break;
        case 260 : DoSauver(); break;
        case 261 : DoSauverSous(); break;
        case 262 : DoInstr(); break;
        case 270 :
        case 271 :
        case 272 :
        case 277 : DoSetDiff(art); break;
        case 273 : DoEdition(); break;
        case 274 : DoNoms(); break;
        case 275 : DoScores(); break;
        case 276 : DoInfos(); break;
        case 278 : DoActiveSon(); break;
        case 279 : DoLangue(); break;
    }
    HiliteMenu(FALSE, (int)(tache.wmTaskData >> 16));
}

void DoQuitter(void)
{
    if (jeu.action)
        Fermer();
    if (!jeu.action)
        nonFini = FALSE;
}

void DoNouveau(void)
{
    Word i;

    if (jeu.action)
        Fermer();
    if (!jeu.action) {
        for (i = 0; i < 6; i++) {
            *pJeu.joueur[i].nom
                = pJeu.joueur[i].camemberts
                = pJeu.joueur[i].position
                = pJeu.joueur[i].enJeu
                = 0;
            memset(pJeu.joueur[i].total, 0, sizeof(pJeu.joueur[i].total));
        }
        strcpy(pJeu.joueur[0].nom, TXT(T_JOUEUR_1));
        pJeu.joueur[0].enJeu = TRUE;
        jeu.nouveau = TRUE;
        pJeu.gagnee = FALSE;
        pJeu.tour = 0;
        pJeu.etape = LANCER_DE;
        pJeu.de = 6;
        pJeu.ndest = 0;
        RedessineJFen();
        RedessineFond();
    }
}

void DoSetDiff(int article)
{
    switch (article) {
        case 270 : pJeu.diff = 1; break;
        case 271 : pJeu.diff = 2; break;
        case 272 : pJeu.diff = 3; break;
        case 277 : pJeu.diff = 4;
    }
    Coche();
}

void PlaceMenus(int NbreMenus)
{
    int i;
    for (i = 0; i < NbreMenus; i++)
        InsertMenu(NewMenu(TXT(Menus[i])), 0);
    if (!sonActif)
        SetMItemName(TXT(T_SON_INACTIF), 278);
    Coche();
    FixAppleMenu(1);
    FixMenuBar();
    DrawMenuBar();
}

/* Les menus portent les numeros 1 a NbreMenus */
void OteMenus(int NbreMenus)
{
    int i;
    MenuRecHndl menu;

    for (i = 1; i <= NbreMenus; i++) {
        menu = GetMHandle(i);
        DeleteMenu(i);
        DisposeMenu(menu);
    }
}

#define CODE_FRANCAIS 2     /* valeur de txtDspLang et de kyBdLang */

/* Langue choisie par l'utilisateur, sinon francais si l'affichage ou le clavier
   du tableau de bord est francais, sinon anglais */
void LangueInitiale(void)
{
    Word choix;

    if (!LirePrefs(&choix)) {
        MTStartUp();
        choix = (ReadBParam(txtDspLang) & 0xff) == CODE_FRANCAIS
                || (ReadBParam(kyBdLang) & 0xff) == CODE_FRANCAIS
                ? FRANCAIS : ANGLAIS;
        MTShutDown();
    }
    ChoisirLangue(choix);
}

/* Passe a l'autre langue et a sa base, et la retient pour la prochaine fois */
void DoLangue(void)
{
    char *nom = pJeu.joueur[0].nom;
    Boolean parDefaut = !memcmp(nom, TXT(T_JOUEUR_1), *TXT(T_JOUEUR_1) + 1);
    Boolean edition = !(GetMenuFlag(3) & mDisabled);

    ChoisirLangue(langue == FRANCAIS ? ANGLAIS : FRANCAIS);
    if (parDefaut) {            /* le joueur 1 n'a pas donne son nom */
        strcpy(nom, TXT(T_JOUEUR_1));
        RedessineJFen();
    }
    OteMenus(NB_MENUS);
    PlaceMenus(NB_MENUS);
    if (edition) {              /* un accessoire de bureau est actif */
        SetMenuFlag(enableMenu, 3);
        DrawMenuBar();
    }
    EcrirePrefs(langue);
    /* sans base dans cette langue, ou si l'utilisateur a designe la sienne, la base
       ouverte reste */
    if (!Init_Defaut && InfoRec.langue != langue)
        initBase(cheminBase[langue], &InfoRec);
}

void DecompacteFond(void)
{
    Word size = 0x8000;
    Ecran *AdrImage;
    /* fondEcran est dans un autre segment, donc peut-etre dans un autre banc :
       le lire par un pointeur. fondEcran.length serait lu dans le notre */
    DataBlock *fond = &fondEcran;

    imageHdl = (Ecran **)NewHandle(0x8000L, MyID, 0x0010, 0L);
    if (_toolErr)
        SysErr();
    HLock((Handle)imageHdl);
    AdrImage = *imageHdl;
    UnPackBytes(fond->data, fond->length, (Handle)&AdrImage, &size);
    HUnlock((Handle)imageHdl);
}

void ColorCycle(void)
{
    Word i, j, a;
    LongWord dt;

    for (i = 0; i < 12; i++) {
        a = (**imageHdl).tableCoul[0][1];
        for (j = 1; j <= 6; j++)
            (**imageHdl).tableCoul[0][j] =
                                        (**imageHdl).tableCoul[0][j+1];
        (**imageHdl).tableCoul[0][6] = a;
        SetColorTable(0, (**imageHdl).tableCoul[0]);
        dt = TickCount() + 6L;
        while (TickCount() < dt);  /* delai 1/10 s */
    }
}
