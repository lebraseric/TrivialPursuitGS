/*
 *  dialogs.1 -- Gestion des dialogues de Trivial Pursuit
 */


/*  Header application  */

#include "trivial.h"
#include "sounds.h"
#include "desk.h"
#include "dialogs.h"
#include "os.h"
#include "jfen.h"
#include "initdesk.h"


/*  Headers C standards  */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/*  Headers Toolbox  */

#include <types.h>
#include <quickdraw.h>
#include <window.h>
#include <dialog.h>
#include <stdfile.h>
#include <font.h>
#include <qdaux.h>
#include <gsos.h>
#include <control.h>
#include <lineedit.h>
// #include <mjuke.h>


static pascal int filterBase(long);
static pascal int filterOuvrir(long);
static Word PageLen(char *pg);
static void InstrPage(int npage);
static Word Compare(char *qRep, char *jRep);
static void Majuscule(char *dest, char *chaine);
static char *strnstr(char *src, char *sub, Word n);
static int Ecrit(char *p, int v);


/* Champs d'une entree de catalogue ProDOS. Le type ne fait qu'un octet : le
   suivant appartient deja a key_pointer */
#define TYPE_FICHIER(entree) (*(Byte *)((entree) + 0x10))
#define AUX_FICHIER(entree)  (*(Word *)((entree) + 0x1f))

#define DOSSIER 0x0F

/* Appelees par Standard File, qui attend le resultat sur la pile */
#pragma databank 1
#pragma toolparms 1

static pascal int filterBase(long Dir)
{
        if (TYPE_FICHIER(Dir) == DOSSIER
            || (TYPE_FICHIER(Dir) == 0xF5 && AUX_FICHIER(Dir) == 0x6367))
                return (displaySelect);
        else
                return (noDisplay);
}

static pascal int filterOuvrir(long Dir)
{
        if (TYPE_FICHIER(Dir) == DOSSIER
            || (TYPE_FICHIER(Dir) == 0xF6 && AUX_FICHIER(Dir) == 0x6367))
                return (displaySelect);
        else
                return (noDisplay);
}

#pragma toolparms 0
#pragma databank 0

int OuBase(void)
{
    SFReplyRec      Base;
    char            chemin[sizeof(Base.fullPathname)];

    while (TRUE) {
        SFGetFile(30, 45, "\pO\235 se trouve la base de questions ?", (WordProcPtr)filterBase, NIL, &Base);
        if (!Base.good)
            return 1;
        strcpy(chemin, p2cstr(Base.fullPathname));
        if (!initBase(chemin, &InfoRec))
            return 0;
        AlertWindow(0, NULL,
            (Ref)"33/Cette base de questions est illisible./^#0");
    }
}

/* Chemin a retablir si une ouverture ou une sauvegarde echoue */
static GSString255 ancChemin;

static void ChangeChemin(char *chemin)
{
    ancChemin = jeu.chemin;
    strcpy(jeu.chemin.text, chemin);
    jeu.chemin.length = strlen(jeu.chemin.text);
}

void DoOuvrir(void)
{
    SFReplyRec choix;

    if (jeu.action)
        Fermer();
    if (!jeu.action) {
        SFGetFile(30, 45, "\pOuvrir le jeu :", (WordProcPtr)filterOuvrir, NIL, &choix);
        if (choix.good) {
             ChangeChemin(p2cstr(choix.fullPathname));
             if (Ouvrir()) {
                  strcpy(jeu.nom, p2cstr(choix.filename));
                  jeu.nouveau = FALSE;
                  jeu.action = FALSE;
                  Coche();
                  RedessineJFen();
                  RedessineFond();
             } else
                  jeu.chemin = ancChemin;
        }
    }
}

void DoSauver(void)
{
    if (jeu.nouveau)
        DoSauverSous();
    else
        Enregistrer();
}

void DoSauverSous(void)
{
    SFReplyRec choix;

    SFPutFile(25, 45, "\pSauver le jeu sous :", "\pSans.titre", 15, &choix);
    if (choix.good) {
        ChangeChemin(p2cstr(choix.fullPathname));
        if (Enregistrer()) {
             strcpy(jeu.nom, p2cstr(choix.filename));
             jeu.nouveau = FALSE;
        } else
             jeu.chemin = ancChemin;
    }
}

void DoInstr(void)
{
   GrafPortPtr  CurPort,dlgInstr;
   word         itemHit = 0;
   int          page=0;

   static ItemTemplate annuler = {
        2,
        {158,117,172,202},
        buttonItem,
        "\pFin",
        0,
        3,
        NIL
   };
   static ItemTemplate suivant = {
        3,
        {158,213,172,292},
        buttonItem,
        "\pSuivant",
        0,
        3,
        NIL
   };
   static ItemTemplate prec = {
        4,
        {158,4,172,105},
        buttonItem,
        "\pPr\216c\216dent",
        0,
        3,
        NIL
   };

   static DialogTemplate tmpInstr = {
         { 18,8,195,312 },
         FALSE,
         0L,{
             &prec,
             &suivant,
             &annuler,
             0L
         }
   };

   CurPort = GetPort();
   SetPort(dlgInstr = GetNewModalDialog(&tmpInstr));

   while (itemHit!=2) {

    if (page>0) ShowDItem(dlgInstr,4);
        else HideDItem(dlgInstr,4);
    if (page==8) HideDItem(dlgInstr,3);
    else ShowDItem(dlgInstr,3);

    SetSolidBackPat(7);
    ShowWindow(dlgInstr);

        InstrPage(page);

        InstallFont((FontID){ shaston, 0, 8 }, 0);
        itemHit = ModalDialog(NIL);
        if (itemHit==3) page++;
        if (itemHit==4) page--;

   }
   SetPort(CurPort);
   CloseDialog(dlgInstr);
}

static Word PageLen(char *pg)
{
        Word i;

        for (i = 0; *pg++ != 27; i++);
        return i;
}

static void InstrPage(int npage)
{
        static char  numPageStr[2];
        Rect  r;

        static char *PageStr[]={
"\1S\5\0But du Jeu :\r\r\
\1S\0\0Le gagnant est celui qui arrive dans la case centrale apr\217s avoir \
r\216colt\216 les parts de camembert de chaque cat\216gorie et qui r\216pond \
alors correctement \210 la question pos\216e par l'ordinateur. Celui-ci \
choisira le th\217me en fonction des choix pr\216c\216dents du joueur : le \
th\217me le moins sollicit\216 !\r\
Pour r\216colter les parts de camembert, les joueurs doivent aller dans \
chacun des Quartiers G\216n\216raux des six cat\216gories et r\216pondre \
correctement aux questions pos\216es.\r\33",

"\1S\5\0D\216but de la partie : \r\r\
\1S\0\0Chaque joueur s'inscrit dans la liste des joueurs gr\211ce \210 \
l'option \1S\1\0Nom...\1S\0\0 du menu \1S\1\0Jeu\1S\0\0. \
Leurs noms apparaissent alors dans la fen\220tre \210 droite de l'\216cran, \
dans l'ordre \210 suivre pour le d\216roulement du jeu. \
Pour modifier le nom d'un joueur en cours de jeu, s\216lectionner \210 nouveau \
l'option \1S\1\0Nom...\1S\0\0 du menu \1S\1\0Jeu\1S\0\0. \
L'option \1S\1\0Nouveau Jeu...\1S\0\0 du menu \1S\1\0Fichier\1S\0\0 aura \
pour effet de remettre cette liste \210 z\216ro.\r\33",

"\rLe premier joueur clique sur le d\216, et en partant de la case \
centrale, avance son pion dans l'une des cases propos\216es par \
l'ordinateur.\r\
Quand un joueur arrive sur une case ou sur le QG d'une cat\216gorie, \
il se voit poser une question sous forme d'un dialogue. \
Le joueur peut \210 cet instant taper une r\216ponse et la valider, ou donner \
sa langue au chat et cliquer sur le bouton \42Je Ne Sais Pas\42.\33",

"Dans le cas d'une proposition du joueur, trois cas se pr\216sentent : \r \
- la r\216ponse est exacte, \r \
- la r\216ponse est \210 priori exacte, \r \
- la r\216ponse est \210 priori fausse \r\r \
Dans le dernier cas, le joueur peut proposer une r\216ponse \
jusqu'\210 ce que l'ordinateur analyse celle-ci comme exacte ou \
\210 priori exacte, ou bien appuyer sur le bouton \
\42Voir la R\216ponse\42.\33",

"Dans le cas d'une r\216ponse exacte ou si le joueur a cliqu\216 sur \
\42Voir la R\216ponse\42, la r\216ponse est donn\216e avec la \
possibilit\216 pour le joueur de confirmer si sa r\216ponse \
est bonne ou non. \
Il utilise pour cela les boutons \42J'ai Bon\42 ou \42J'ai Faux\42.\r\r \
Si la r\216ponse est correcte, le joueur rejoue en cliquant \210 \
nouveau sur le d\216. Sinon, c'est au tour du joueur suivant \
dans la liste de poursuivre le jeu.\r\33",

"\1S\5\0D\216roulement de la partie :\r\r\1S\0\0\
Quand un joueur r\216pond correctement \210 une question de Quartier G\216n\216ral \
de cat\216gorie, il voit appara\224tre sous son nom la part de camembert \
de la couleur correspondante. Si sa r\216ponse est inexacte, il doit quitter \
le QG au tour suivant.\r\
Un joueur qui atteint l'une des 12 cases marqu\216es d'un d\216 recommence \
en cliquant \210 nouveau sur le d\216.\r\33",

"Quand un joueur arrive dans la case centrale avant d'avoir r\216colt\216 \
toutes les parts de camembert de chaque cat\216gorie, cette case devient pour lui \
une case de libre choix, et un dialogue appara\224t o\235 le joueur choisit \
lui-m\220me le th\217me de la question.\r\
A chaque instant du jeu, il est possible de consulter un tableau des \
scores, qui donne par cat\216gorie le nombre de questions choisies \
par chacun des joueurs ainsi qu'un pourcentage global de r\216ussite ; \
c'est l'option \1S\1\0Scores...\1S\0\0 du menu \1S\1\0Jeu\1S\0\0.\33",

"Nous avons attribu\216 \210 chaque question un niveau de difficult\216 \
(tout \210 fait relatif !), qui permet gr\211ce aux diff\216rentes \
options du menu \1S\1\0Questions\1S\0\0 de rendre le jeu plus ou moins \
accessible et attractif \210 ceux que ce jeu rebute par sa difficult\216.\r\
\rUn joueur peut se retirer temporairement du jeu en cliquant sur la case \
figurant \210 c\231t\216 de son nom dans la fen\220tre de droite.\33",

"\1S\5\0Le gagnant :\r\r\1S\0\0\
Apr\217s avoir r\216pondu correctement \210 chaque question des six \
Quartiers G\216n\216raux, le joueur doit donc retourner \210 la case \
centrale pour essayer de r\216pondre \210 la question finale pos\216e par \
l'ordinateur. S'il conna\224t la r\216ponse \210 cette derni\217re question, \
il est d\216clar\216 vainqueur.\33"
};
        SetForeColor(13);
        SetBackColor(7);

        SetRect(&r,5,10,295,155);

        InstallFont((FontID){ geneva, 0, 10 }, 0);
        sprintf(numPageStr, "%d", npage+1);

        LETextBox2(PageStr[npage], PageLen(PageStr[npage]), &r, 0);
        MoveTo(290,10);
        DrawCString(numPageStr);
}

void DoAbout(void)
{

    GrafPortPtr oldPort, dlgAbout, dlgInfo;
    int ItemHit;
    Rect rInfo;

    static char *InfoStr[]={
"\1J\1\0Nous remercions ici pour leur courage et pour leur \
aide inestimable : \
\r CLARIS, LAMBDA GS, JIHAILDE, PEPE GS \r\r \
Vous pouvez nous joindre sur \r 3614 code RTEL1, Bal Zubrowka \r \
pour toutes remarques ou suggestions, ainsi que pour nous signaler \
toute erreur de frappe ou d'orthographe \
dans les questions/r\216ponses ; il vous suffit de noter le num\216ro \
de la carte, le th\217me, la ou les fautes \216ventuelles, et de nous transmettre \
tout cela via le serveur. \r Nos amiti\216s \210 tous, et \r\r \
\1S\10\0Longue Vie au GS !!!\33"};

    static ItemTemplate bInfo = {
         2,
         { 134, 120, 149, 180 },
         buttonItem, "\pInfos...", 0, 0, 0L };

    static ItemTemplate bOk = {
         1,
         { 134,40,149,90 },
         buttonItem, "\pOk", 0, 2, 0L };

    static ItemTemplate bOkInfo = {
         1,
         { 155,120,170,170 },
         buttonItem, "\pOk", 0, 2, 0L };

    static DialogTemplate tmpAbout = {
         { 28, 48, 182, 272 },
         TRUE, 0L,
         { &bOk, &bInfo, 0L } };

    static DialogTemplate tmpInfo = {
         { 18, 8, 195, 312 },
         TRUE, 0L,
         { &bOkInfo, 0L } };

    JoueMusique();

    SetRect(&rInfo,5, 5,295,160);

    oldPort = GetPort();
    SetPort(dlgAbout = GetNewModalDialog(&tmpAbout));

    SetForeColor(0);
    InstallFont((FontID){ venice, 0, 14 }, 0);
    MoveTo(60, 25);
    DrawCString("Trivial Pursuit GS");
    InstallFont((FontID){ shaston, 0, 8 }, 0);
    MoveTo(25, 75);
    DrawCString("par Zubrowka et 42-Crew");
    MoveTo(20, 90);
    DrawCString("Version 1.02 - 28/12/2026");
    MoveTo(20, 106);
    DrawCString("Corrections : sauvegardes,");
    MoveTo(20, 117);
    DrawCString("r\216ponses, questions et son");
    DrawIcon((Pointer)&camembertIcon, 0, 10, 10);
    ItemHit = ModalDialog(0L);
    CloseDialog(dlgAbout);

    if (ItemHit==2) {
        SetPort(dlgInfo = GetNewModalDialog(&tmpInfo));
        LETextBox2(*InfoStr, PageLen(*InfoStr), &rInfo, 0);
        ItemHit = ModalDialog(0L);
        CloseDialog(dlgInfo);
    }
    StoppeMusique();
    SetPort(oldPort);
}

void DoNoms(void)
{
    static char nomStr[6][16];
    static ItemTemplate OK = {
        ok,
        {125, 136, 139, 221},
        buttonItem,
        "\pOK",
        0,
        0,
        NIL
    };
    static ItemTemplate annuler = {
        cancel,
        {125, 25, 139, 110},
        buttonItem,
        "\pAnnuler",
        0,
        0,
        NULL
    };
    static ItemTemplate nom1 = {
        51,
        {21, 25, 34, 172},
        editLine+itemDisable,
        nomStr[0],
        15,
        0,
        NULL
    };
    static ItemTemplate nom2 = {
        52,
        {37, 25, 50, 172},
        editLine+itemDisable,
        nomStr[1],
        15,
        0,
        NULL
    };
    static ItemTemplate nom3 = {
        53,
        {53, 25, 66, 172},
        editLine+itemDisable,
        nomStr[2],
        15,
        0,
        NULL
    };
    static ItemTemplate nom4 = {
        54,
        {69, 25, 82, 172},
        editLine+itemDisable,
        nomStr[3],
        15,
        0,
        NULL
    };
    static ItemTemplate nom5 = {
        55,
        {85, 25, 98, 172},
        editLine+itemDisable,
        nomStr[4],
        15,
        0,
        NULL
    };
    static ItemTemplate nom6 = {
        56,
        {101, 25, 114, 172},
        editLine+itemDisable,
        nomStr[5],
        15,
        0,
        NULL
    };
    static ItemTemplate nomDesJoueurs = {
        67,
        {6, 24, 20, 223},
        longStatText2+itemDisable,
        "\1J\1\0\1S\1\0Nom des joueurs",
        23,
        0,
        NULL
    };
    static DialogTemplate nomsTemp = {
        {33, 36, 181, 283},
        TRUE,
        0L, {
            &OK,
            &annuler,
            &nom6,
            &nom5,
            &nom4,
            &nom3,
            &nom2,
            &nom1,
            &nomDesJoueurs,
            NULL
        }
    };
    GrafPortPtr dlgJoueurs;
    Word i, j, itemHit;

    for (i = 0; i < 6; i++)
        memcpy(nomStr[i], pJeu.joueur[i].nom, LNOM);
    dlgJoueurs = GetNewModalDialog(&nomsTemp);
    SelectIText(dlgJoueurs, 51, 0, 0xffff);
    do
        itemHit = ModalDialog(0L);
    while (itemHit != 1 && itemHit != 2);
    if (itemHit == 1) {
        for (i = 0; i < 6; i++) {
            GetIText(dlgJoueurs, 51+i, pJeu.joueur[i].nom);
            pJeu.joueur[i].enJeu = pJeu.joueur[i].nom[0] ? TRUE : FALSE;
        }
        if (!pJeu.joueur[pJeu.tour].enJeu)
            JoueurSuivant();
        jeu.action = TRUE;
    }
    RedessineJFen();
    CloseDialog(dlgJoueurs);
}

void DoScores(void)
{
    GrafPortPtr scoresDlg, oldPort;
    char buf[6];
    Word i, j, tEssai, tSucces;
    static ItemTemplate iOK = {
        ok,
        { 122, 107, 137, 157 },
        buttonItem,
        "\pOK",
        0,
        simpSquare,
        NIL
    };
    static char lScores[] = {
        0x01, 'J', 0x01, 0x00,
        0x01, 'S', 0x01, 0x00,
        'S', 'c', 'o', 'r', 'e', 's'
    };
    static ItemTemplate iScores = {
        3,
        { 4, 85, 16, 180 },
        longStatText2+itemDisable,
        lScores,
        sizeof(lScores),
        0,
        NULL
    };
    static ItemTemplate iJoueurs = {
        4,
        { 20, 5, 32, 55 },
        statText+itemDisable,
        "\pJoueur",
        0,
        0,
        NULL
    };
    static ItemTemplate iThemes = {
        5,
        { 20, 109, 32, 159 },
        statText+itemDisable,
        "\pTh\217mes",
        0,
        0,
        NULL
    };
    static char lNumThemes[] = {
        0x01, 'C', 0x01, 0x00,
        '1', ' ', ' ', ' ', ' ',
        0x01, 'C', 0x02, 0x00,
        '2', ' ', ' ', ' ', ' ',
        0x01, 'C', 0x03, 0x00,
        '3', ' ', ' ', ' ', ' ',
        0x01, 'C', 0x04, 0x00,
        '4', ' ', ' ', ' ', ' ',
        0x01, 'C', 0x05, 0x00,
        '5', ' ', ' ', ' ', ' ',
        0x01, 'C', 0x06, 0x00,
        '6', ' ', ' ', ' ', ' ',
        0x01, 'C', 0x00, 0x00,
        '%'
    };
    static ItemTemplate iNumThemes = {
        6,
        { 31, 110, 42, 265 },
        longStatText2+itemDisable,
        lNumThemes,
        sizeof(lNumThemes),
        0,
        NULL
    };
    static DialogTemplate tScores = {
        { 36, 27, 179, 292 },
        TRUE,
        0L, {
            &iOK,
            &iNumThemes,
            &iThemes,
            &iJoueurs,
            &iScores,
            NULL
        }
    };

    scoresDlg = GetNewModalDialog(&tScores);
    oldPort = GetPort();
    SetPort(scoresDlg);
    for (i = 0; i < 6 ; i++) {
        MoveTo(5, 50+12*i);
        DrawString(pJeu.joueur[i].nom);
        for (j = tEssai = tSucces = 0; j < 6 && pJeu.joueur[i].nom[0]; j++) {
            sprintf(buf, "%u", pJeu.joueur[i].total[j].essai);
            MoveTo(118+24*j-CStringWidth(buf), 50+12*i);
            DrawCString(buf);
            tEssai += pJeu.joueur[i].total[j].essai;
            tSucces += pJeu.joueur[i].total[j].succes;
        }
        if (pJeu.joueur[i].nom[0]) {
                sprintf(buf, "%u", tEssai ? (tSucces*100)/tEssai : 0);
                MoveTo(262-CStringWidth(buf), 50+12*i);
                DrawCString(buf);
        }
    }
    ModalDialog(0L);
    CloseDialog(scoresDlg);
    SetPort(oldPort);
}

void DoInfos(void)
{
    GrafPortPtr infosDlg, oldPort;
    Word i;
    char mask[8];

    infosDlg = GetNewModalDialog(&infosTemp);
    oldPort = GetPort();
    SetPort(infosDlg);
    MoveTo(57, 30);
    DrawCString(InfoRec.nom);
    sprintf(mask, "%.1d.%.1d", InfoRec.version/256, InfoRec.version & 0x00ff);
    MoveTo(86, 43);
    DrawCString(mask);
    sprintf(mask, "%d", InfoRec.nbQuest);
    MoveTo(175, 56);
    DrawCString(mask);
    for (i = 0; i < 6; i++) {
        SetForeColor(i+1);
        MoveTo(55, 85+11*i);
        DrawCString(InfoRec.theme[i]);
    }
    ModalDialog(0L);
    CloseDialog(infosDlg);
    SetPort(oldPort);
}

void Dialogue6Camemberts(void)
{
    AlertWindow(0, NULL, (Ref)"90/\1J\1\0\r\r\1S\11\0Pas mal, pas mal...\r\r\
\1S\0\0Rendez-vous \210 la case centrale !/^#6");
}

void DialogueFinal(void)
{
    AlertWindow(0, NULL, (Ref)"90/\1J\1\0\r\r\1S\11\0F\216licitations !\r\r\r\
\1S\0\0Saurez-vous maintenant r\216pondre correctement \210 cette \
(ultime ?) question ?/^#6");
}

void DialogueBravo(void)
{
    AlertWindow(0, NULL, (Ref)"90/\1J\1\0\1S\11\0\1C\6\0Bravo !\r\r\
\1S\0\0\1C\0\0Vous avez gagn\216 !!! Vous connaissez certainement les \
questions par c\317ur; aussi, n'attendez plus pour nous contacter afin de \
nous aider \210 taper les prochaines bases de questions Trivial Pursuit, \
et ainsi prendre part \210 cette \216pop\216e des temps modernes !\
\r\r3614 RTEL1 ou RTEL2 Bal Zubrowka/^#0");
}

Word ChoixTheme(void)
{
    static StringHandle themeLibel[6] = {
        &themeBut1,
        &themeBut2,
        &themeBut3,
        &themeBut4,
        &themeBut5,
        &themeBut6
    };
    GrafPortPtr themeDlg;
    Word i, t;

    for (i = 0; i < 6; i++) {
        if (!(*themeLibel[i] = (StringPtr)malloc(sizeof(Str255))))
            SysErr();
        strcpy((*themeLibel[i])->text, InfoRec.theme[i]);
        (*themeLibel[i])->textLength = strlen((*themeLibel[i])->text);
    }
    themeDlg = GetNewModalDialog(&themeTemp);
    t = ModalDialog(0l);
    CloseDialog(themeDlg);
    for (i = 0; i < 6; i++)
        free(*themeLibel[i]);
    return t - 2;
}

Boolean DoQuestRep(Word theme)
{
    GrafPortPtr dlgQR, oldPort;
    int ItemHit1, ItemHit2, pas, rc, rech;
    static char jReponse[256];
    static tQuestion Question;
    static char CarteID[6];
    static Rect r = { 131, 50, 145, 230 };

    static ItemTemplate bValid = {            
        1,             
        150, 14, 165, 110,      
        0x000A,         
        "\pValider",      
        0,       
        0x0003,     
        (void  *)NULL  
    };
    static ItemTemplate bSaisPas = {
        2,                   
        150, 134, 165, 282,      
        0x000A,          
        "\pJe ne sais pas...",      
        0,       
        0x0002,     
        (void  *)NULL  
    };
    static ItemTemplate bFaux = {            
        3,             
        150,134,165,281,       
        0x000A,          
        "\pJ'ai faux",      
        0,       
        0x0002,     
        (void  *)NULL 
    };
    static ItemTemplate bBon = {
        4,             
        150, 14,165,111,       
        0x000A,          
        "\pJ'ai bon",      
        0,       
        0x0002,     
        (void  *)NULL  
    };
    static ItemTemplate leReponse = {
        5,             
        115, 4, 130, 287,       
        editLine+itemDisable,          
        NULL,      
        40,      
        0x0000,     
        (void  *)NULL  
    };
    static ItemTemplate bCont = {
        6,             
        150, 100, 165, 190,      
        0x000A,         
        "\pContinuer",      
        0,       
        0x0003,     
        (void  *)NULL  
    };
    static ItemTemplate bVoir = {
        8,                   
        150, 134, 165, 282,      
        0x000A,          
        "\pVoir la r\216ponse...",      
        0,       
        0x0002,     
        (void  *)NULL  
    };
    static DialogTemplate tmpDlgQR = {
        { 21, 16, 192, 308 },       
        TRUE,     
        NULL,                    
        &leReponse,   
        &bValid,   
        &bSaisPas,   
        &bVoir,
        &bBon,
        &bFaux,
        &bCont,  
        NULL
    };            

    Question.qSujet = theme;
    Question.qDiff = pJeu.diff; /*   Suivant la valeur du menu difficulte */
    rc = nouvQuest(&Question);
    if (rc == -2 || rc == -3) {
         AlertWindow(0, NULL,
(Ref)"33/\
Questions \216puis\216es; la base va \220tre r\216initialis\216e./\
^#6\0");
         reInitBase();
         rc = nouvQuest(&Question);
    }
    if (rc == 0) {
         dlgQR = GetNewModalDialog(&tmpDlgQR);
         HideDItem(dlgQR, 3);
         HideDItem(dlgQR, 4);
         HideDItem(dlgQR, 6);
         HideDItem(dlgQR, 8);
         oldPort = GetPort();
         SetPort(dlgQR);
         MoveTo(10, 10);
         InstallFont((FontID){ shaston, 0, 8 }, 0);
         SetForeColor(Question.qSujet);
         DrawCString(InfoRec.theme[Question.qSujet - 1]);
         SetForeColor(0);

/* Pour la version de test, a supprimer par la suite*/
         InstallFont((FontID){ times, 0, 9 }, 0);
         sprintf(CarteID, "%u", Question.qCarte);
         MoveTo(270, 10);
         DrawCString(CarteID);
/*   Fin du bloc a supprimer */

         InstallFont((FontID){ geneva, 0, 12 }, 0);
         pas = Ecrit(Question.qQuestion, 30);
         InstallFont((FontID){ shaston, 0, 8 }, 0);
/* Attente Reponse */
         do
             if ((ItemHit1 = ModalDialog(0L)) == 1) {
                GetIText(dlgQR, 5, jReponse);
                if (jReponse[0])
                    switch (rech = Compare(Question.qReponse, jReponse)) {
                        case 0 :
                            MoveTo(50, 143);
                            DrawCString("R\216ponse \210 priori fausse...");
                            SelectIText(dlgQR, 5, 0, jReponse[0]);
                            HideDItem(dlgQR, 2);
                            ShowDItem(dlgQR, 8);
                            break;
                        case 1 :
                            HideDItem(dlgQR, 8);
                            ShowDItem(dlgQR, 3);
                            ShowDItem(dlgQR, 4);
                            break;
                        case 2 :
                            MoveTo(50, 143);
                            if (sonActif)
                                JoueSon(&yeah, 200, 0);
                            DrawCString("Bravo !!! R\216ponse exacte !!!");
                    }
             }
         while (ItemHit1 == 1 && (!jReponse[0] || !rech));
         RemoveDItem(dlgQR, 1);
         HideDItem(dlgQR, 2);
         if (ItemHit1 == 2 || rech == 2) {
              RemoveDItem(dlgQR, 5);
              HideDItem(dlgQR, 8);
              ShowDItem(dlgQR, 6);
              SetDefButton(6, dlgQR);
         } else {
              EraseRect(&r);
              HideDItem(dlgQR, 8);
              ShowDItem(dlgQR, 3);
              ShowDItem(dlgQR, 4);
              SelectIText(dlgQR, 5, 0, jReponse[0]);
         }
         InstallFont((FontID){ geneva, 0, 12 }, 0);
         Ecrit(Question.qReponse, pas + 10);
         InstallFont((FontID){ shaston, 0, 8 }, 0);
         ItemHit2 = ModalDialog(0L);
         CloseDialog(dlgQR);
         SetPort(oldPort);
         return (ItemHit2 == 4 || (ItemHit2 == 6 && ItemHit1 == 1)) ?
              TRUE : FALSE;
    }
    /* Aucune question pour ce theme et ce niveau, ou erreur de lecture */
    if (rc != -2 && rc != -3)
        SysErr();
    return FALSE;
}

static Word Compare(char *qRep, char *jRep)
{
     int i=0;
     char cqRep[256], cjRep[256];
     char comparaison[5];

     Majuscule(cqRep, qRep);
     Majuscule(cjRep, p2cstr(jRep));     /* jRep reste une chaine Pascal */

     if (strcmp(cqRep, cjRep) == 0)
          return 2;
     else
          for (i=0; cjRep[i]; i++)
               if (strnstr(cqRep, cjRep+i, 4))
                    return 1;
     return 0;
}

static void Majuscule(char *dest, char *chaine)
{
        do {
                switch (*chaine) {
                        case '"':
                        case '<':
                        case ' ':
                        case '.':
                        case '-':
                        case ',':
                                break;
                        case 142:
                        case 143:
                        case 144:
                        case 145:
                                *dest++='E';
                                break;
                        case 136:
                        case 137:
                                *dest++='A';
                                break;
                        case 148:
                        case 149:
                                *dest++='I';
                                break;
                        case 153:
                                *dest++='O';
                                break;
                        case 141:
                                *dest++='C';
                                break;
                        case 157:
                        case 158:
                                *dest++='U';
                                break;
                        default:
                                *dest++=toupper(*chaine);
                                break;
                }
        } while (*chaine++);
}

static char *strnstr(char *src, char *sub, Word n)
{
     char *p1, *p2;
     Word i;

     while (*src) {
          if (*src == *sub) {
               p1 = src;
               p2 = sub;
               for (i = 0; i < n && *p1 && *p2 && *p1 == *p2; i++) {
                    p1++;
                    p2++;
               }
               if (i == n)
                    return src;
          }
          src++;
     }
     return NULL;
}

void DoEdition(void)
{
        /*
        int Init_Get;

        if (Init_Get=OuBase())
        AlertWindow(0, NULL, "90/\1J\1\0\r\r\1S\11\0Probl\220me...\r\r\
\1S\0\0La nouvelle base n'est pas charg/216e./^#6");
        */
        AlertWindow(0, NULL, (Ref)"90/\
\1J\1\0Si vous d\216sirez participer \210 \15\
l'\216laboration de la prochaine Base \15\
de Questions de \15\
\1F\5\0\000\014Trivial Pursuit GS\15\1F\0\0\0\0 \r \
Faites vous conna\224tre !!! \15\
Minitel : 3614 RTEL1 ou RTEL2 \15\
Bal Zubrowka/^#6\0");
}

#define LIGNE 272       /* largeur d'une ligne de texte, en pixels */

static int Ecrit(char *p, int v)
{
    int i, large, npix;
    Boolean lf = FALSE, italique = FALSE, guillemet = FALSE;

    MoveTo(10, v);
    npix = LIGNE;
    do {
        for (i = 0; TextWidth(p, i+1) < npix && p[i] != '<' && p[i]; i++)
            if (p[i] == '"')
                p[i] = (guillemet = !guillemet) ? 0xc7 : 0xc8;
        if (TextWidth(p, i+1) >= npix)
            lf = TRUE;
        large = i;
        while (p[i] && (p[i] != ' ' || ispunct(p[i+1]) && p[i+1] != '"')
            && p[i-1] != '-' && p[i] != '<' && i) i--;
        if (!i && lf && npix == LIGNE && *p != '<') {
            /* mot plus large que la ligne : on le coupe */
            DrawText(p, large);
            p += large;
        } else if (i || p[i] == '\0' || p[i] == '<') {
            DrawText(p, i);
            if (p[i] == '\0')
                break;
            if (p[i] == '<')
                SetTextFace((italique = !italique) ? italicMask : 0);
            npix -= TextWidth(p, i + (p[i] == '<' ? 0 : 1));
            p += i + (p[i] == '<' || i && p[i-1] != '-' ? 1 : 0);
        }
        if (lf) {
            MoveTo(10, v += 15);
            lf = FALSE;
            npix = LIGNE;
        }
    } while (TRUE);
    return v+15;
}

void Fermer(void)
{
    switch (AlertWindow(0, NULL,
        (Ref)"32/Voulez-vous sauver la partie avant de fermer ?/^#2/#3/#1")) {
        case 0 : DoSauver();    /* jeu.action reste vrai si annulation */
                 break;
        case 1 : jeu.action = FALSE;
    }
}
