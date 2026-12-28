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
#include "textes.h"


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
static void PoseTexte(ItemTemplate *item, Word texte);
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

/* Dialogues de fichiers. Standard File accepte un modele : celui-ci reprend le
   modele standard du systeme 6.0.1 en mode 320, avec nos textes et des boutons un
   peu plus larges pour sauver. L'ordre et les numeros des elements sont imposes ;
   ceux sans texte sont geres par le systeme */

static void DemandeOuvrir(Word invite, WordProcPtr filtre, SFReplyRec *choix)
{
    static ItemTemplate items[] = {
        { 1, { 61, 160, 73, 255 }, buttonItem, NIL, 0, 0, NIL },
        { 2, { 79, 160, 91, 255 }, buttonItem, NIL, 0, 0, NIL },
        { 3, { 25, 160, 37, 255 }, buttonItem, NIL, 0, 0, NIL },
        { 4, { 97, 160, 109, 255 }, buttonItem, NIL, 0, 0, NIL },
        { 5, { 0, 0, 0, 0 }, userItem+itemDisable, NIL, 0, 0, NIL },
        { 6, { 12, 6, 24, 256 }, userItem, NIL, 0, 0, NIL },
        { 7, { 25, 5, 107, 140 }, userItem+itemDisable, NIL, 0, 0, NIL },
        { 8, { 3, 5, 12, 255 }, statText+itemDisable, NIL, 0, 0, NIL }
    };
    static DialogTemplate modele = {
        { 0, 0, 114, 260 },
        TRUE,
        0L, {
            &items[0], &items[1], &items[2], &items[3],
            &items[4], &items[5], &items[6], &items[7],
            NIL
        }
    };

    PoseTexte(&items[0], T_B_OUVRIR);
    PoseTexte(&items[1], T_B_FERMER);
    PoseTexte(&items[2], T_B_DISQUES);
    PoseTexte(&items[3], T_B_ANNULER);
    SFPGetFile(30, 45, TXT(invite), filtre, NIL, (Pointer)&modele, NIL, choix);
}

static void DemandeSauver(Word invite, Word nom, SFReplyRec *choix)
{
    static ItemTemplate items[] = {
        { 1, { 93, 165, 105, 273 }, buttonItem, NIL, 0, 0, NIL },
        { 2, { 54, 165, 66, 273 }, buttonItem, NIL, 0, 0, NIL },
        { 3, { 72, 165, 84, 273 }, buttonItem, NIL, 0, 0, NIL },
        { 4, { 15, 165, 27, 273 }, buttonItem, NIL, 0, 0, NIL },
        { 5, { 111, 165, 123, 273 }, buttonItem, NIL, 0, 0, NIL },
        { 6, { 0, 0, 0, 0 }, userItem, NIL, 0, 0, NIL },
        { 7, { 0, 10, 12, 265 }, userItem, NIL, 0, 0, NIL },
        { 8, { 26, 10, 88, 145 }, userItem+itemDisable, NIL, 0, 0, NIL },
        { 9, { 88, 10, 100, 170 }, statText+itemDisable, NIL, 0, 0, NIL },
        { 10, { 100, 10, 118, 157 }, editLine+itemDisable, NIL, 32, 0, NIL },
        { 11, { 12, 10, 22, 160 }, statText+itemDisable, NIL, 0, 0, NIL },
        { 12, { 33, 165, 45, 273 }, buttonItem, NIL, 0, 0, NIL }
    };
    static DialogTemplate modele = {
        { 0, 0, 128, 278 },
        TRUE,
        0L, {
            &items[0], &items[1], &items[2], &items[3],
            &items[4], &items[5], &items[6], &items[7],
            &items[8], &items[9], &items[10], &items[11],
            NIL
        }
    };

    PoseTexte(&items[0], T_B_SAUVER);
    PoseTexte(&items[1], T_B_OUVRIR);
    PoseTexte(&items[2], T_B_FERMER);
    PoseTexte(&items[3], T_B_DISQUES);
    PoseTexte(&items[4], T_B_ANNULER);
    PoseTexte(&items[10], T_PLACE_LIBRE);
    PoseTexte(&items[11], T_B_DOSSIER);
    SFPPutFile(25, 45, TXT(invite), TXT(nom), 15, (Pointer)&modele, NIL, choix);
}

int OuBase(void)
{
    SFReplyRec      Base;
    char            chemin[sizeof(Base.fullPathname)];

    while (TRUE) {
        DemandeOuvrir(T_OU_BASE, (WordProcPtr)filterBase, &Base);
        if (!Base.good)
            return 1;
        strcpy(chemin, p2cstr(Base.fullPathname));
        if (!initBase(chemin, &InfoRec))
            return 0;
        AlertWindow(0, NULL,
            (Ref)TXT(T_BASE_ILLISIBLE));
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
        DemandeOuvrir(T_OUVRIR_JEU, (WordProcPtr)filterOuvrir, &choix);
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

    DemandeSauver(T_SAUVER_JEU, T_SANS_TITRE, &choix);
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
        NIL,
        0,
        3,
        NIL
   };
   static ItemTemplate suivant = {
        3,
        {158,213,172,292},
        buttonItem,
        NIL,
        0,
        3,
        NIL
   };
   static ItemTemplate prec = {
        4,
        {158,4,172,105},
        buttonItem,
        NIL,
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
   PoseTexte(&prec, T_B_PRECEDENT);
   PoseTexte(&suivant, T_B_SUIVANT);
   PoseTexte(&annuler, T_B_FIN);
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

/* Donne son texte a un element de dialogue, dans la langue courante. A appeler
   avant GetNewModalDialog. Un texte avec style a aussi besoin de sa longueur */
static void PoseTexte(ItemTemplate *item, Word texte)
{
        item->itemDescr = TXT(texte);
        if ((item->itemType & ~itemDisable) == longStatText2)
                item->itemValue = PageLen(TXT(texte));
}

static void InstrPage(int npage)
{
        static char  numPageStr[2];
        Rect  r;

        SetForeColor(13);
        SetBackColor(7);

        SetRect(&r,5,10,295,155);

        InstallFont((FontID){ geneva, 0, 10 }, 0);
        sprintf(numPageStr, "%d", npage+1);

        LETextBox2(TXT(T_INSTR_1 + npage), PageLen(TXT(T_INSTR_1 + npage)), &r, 0);
        MoveTo(290,10);
        DrawCString(numPageStr);
}

void DoAbout(void)
{

    GrafPortPtr oldPort, dlgAbout, dlgInfo;
    int ItemHit;
    Rect rInfo;

    static ItemTemplate bInfo = {
         2,
         { 134, 120, 149, 180 },
         buttonItem, NIL, 0, 0, 0L };

    static ItemTemplate bOk = {
         1,
         { 134,40,149,90 },
         buttonItem, "\pOK", 0, 2, 0L };

    static ItemTemplate bOkInfo = {
         1,
         { 155,120,170,170 },
         buttonItem, "\pOK", 0, 2, 0L };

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
    PoseTexte(&bInfo, T_B_INFOS);
    SetPort(dlgAbout = GetNewModalDialog(&tmpAbout));

    SetForeColor(0);
    InstallFont((FontID){ venice, 0, 14 }, 0);
    MoveTo(60, 25);
    DrawCString("Trivial Pursuit GS");
    InstallFont((FontID){ shaston, 0, 8 }, 0);
    MoveTo(25, 75);
    DrawCString(TXT(T_AUTEURS));
    MoveTo(20, 90);
    DrawCString(TXT(T_VERSION));
    MoveTo(20, 106);
    DrawCString(TXT(T_NOUVEAUTES_1));
    MoveTo(20, 117);
    DrawCString(TXT(T_NOUVEAUTES_2));
    DrawIcon((Pointer)&camembertIcon, 0, 10, 10);
    ItemHit = ModalDialog(0L);
    CloseDialog(dlgAbout);

    if (ItemHit==2) {
        SetPort(dlgInfo = GetNewModalDialog(&tmpInfo));
        LETextBox2(TXT(T_REMERCIEMENTS), PageLen(TXT(T_REMERCIEMENTS)), &rInfo, 0);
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
        NIL,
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
        NIL,
        0,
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
    PoseTexte(&annuler, T_B_ANNULER);
    PoseTexte(&nomDesJoueurs, T_NOM_JOUEURS);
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
    static ItemTemplate iScores = {
        3,
        { 4, 85, 16, 180 },
        longStatText2+itemDisable,
        NIL,
        0,
        0,
        NULL
    };
    static ItemTemplate iJoueurs = {
        4,
        { 20, 5, 32, 55 },
        statText+itemDisable,
        NIL,
        0,
        0,
        NULL
    };
    static ItemTemplate iThemes = {
        5,
        { 20, 109, 32, 199 },
        statText+itemDisable,
        NIL,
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

    PoseTexte(&iScores, T_SCORES);
    PoseTexte(&iJoueurs, T_JOUEUR);
    PoseTexte(&iThemes, T_THEMES);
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

    PoseTexte(&infosTitre, T_INFOS_TITRE);
    PoseTexte(&infosNom, T_INFOS_NOM);
    PoseTexte(&infosVersion, T_INFOS_VERSION);
    PoseTexte(&infosNombre, T_INFOS_NOMBRE);
    PoseTexte(&infosThemes, T_INFOS_THEMES);
    infosDlg = GetNewModalDialog(&infosTemp);
    oldPort = GetPort();
    SetPort(infosDlg);
    MoveTo(62, 30);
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
    AlertWindow(0, NULL, (Ref)TXT(T_SIX_CAMEMBERTS));
}

void DialogueFinal(void)
{
    AlertWindow(0, NULL, (Ref)TXT(T_QUESTION_FINALE));
}

void DialogueBravo(void)
{
    AlertWindow(0, NULL, (Ref)TXT(T_BRAVO));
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
    PoseTexte(&themeTitre, T_CHOIX_THEME);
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
    static Rect r = { 131, 50, 145, 287 };    /* T_REPONSE_FAUSSE */

    static ItemTemplate bValid = {            
        1,             
        150, 14, 165, 110,      
        0x000A,         
        NIL,      
        0,       
        0x0003,     
        (void  *)NULL  
    };
    static ItemTemplate bSaisPas = {
        2,                   
        150, 134, 165, 282,      
        0x000A,          
        NIL,      
        0,       
        0x0002,     
        (void  *)NULL  
    };
    static ItemTemplate bFaux = {            
        3,             
        150,134,165,281,       
        0x000A,          
        NIL,      
        0,       
        0x0002,     
        (void  *)NULL 
    };
    static ItemTemplate bBon = {
        4,             
        150, 14,165,111,       
        0x000A,          
        NIL,      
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
        NIL,      
        0,       
        0x0003,     
        (void  *)NULL  
    };
    static ItemTemplate bVoir = {
        8,                   
        150, 134, 165, 282,      
        0x000A,          
        NIL,      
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
(Ref)TXT(T_BASE_EPUISEE));
         reInitBase();
         rc = nouvQuest(&Question);
    }
    if (rc == 0) {
         PoseTexte(&bValid, T_B_VALIDER);
         PoseTexte(&bSaisPas, T_B_SAIS_PAS);
         PoseTexte(&bVoir, T_B_VOIR);
         PoseTexte(&bBon, T_B_BON);
         PoseTexte(&bFaux, T_B_FAUX);
         PoseTexte(&bCont, T_B_CONTINUER);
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
                            DrawCString(TXT(T_REPONSE_FAUSSE));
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
                            DrawCString(TXT(T_REPONSE_EXACTE));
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
                        case 159:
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
        AlertWindow(0, NULL, (Ref)TXT(T_PARTICIPER));
}

#define LIGNE 272       /* largeur d'une ligne de texte, en pixels */

static int Ecrit(char *p, int v)
{
    int i, large, npix;
    Boolean lf = FALSE, italique = FALSE, guillemet = FALSE;
    /* guillemets de la langue de la base, et non de l'interface */
    char ouvrant = InfoRec.langue == FRANCAIS ? 0xc7 : 0xd2;
    char fermant = InfoRec.langue == FRANCAIS ? 0xc8 : 0xd3;

    MoveTo(10, v);
    npix = LIGNE;
    do {
        for (i = 0; TextWidth(p, i+1) < npix && p[i] != '<' && p[i]; i++)
            if (p[i] == '"')
                p[i] = (guillemet = !guillemet) ? ouvrant : fermant;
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
        (Ref)TXT(T_FERMER))) {
        case 0 : DoSauver();    /* jeu.action reste vrai si annulation */
                 break;
        case 1 : jeu.action = FALSE;
    }
}
