/*
 *  textes.h -- Textes de l'interface
 */

#ifndef TEXTES_H
#define TEXTES_H

#include <types.h>

/* Langues de l'interface */
enum { FRANCAIS, ANGLAIS, NB_LANGUES };      /* dans Trivial.Prefs et dans les bases : ne pas changer l'ordre */

/* Numeros des textes. Leur contenu est dans textes.c */
enum {
    /* Menus : definitions pour NewMenu. Les numeros d'articles sont repris dans
       ExecMenu, DoSetDiff, Coche et sounds.c. L'article 279 nomme l'autre langue */
    T_MENU_QUESTIONS,
    T_MENU_JEU,
    T_MENU_EDITION,
    T_MENU_FICHIER,
    T_MENU_POMME,

    /* Article 278 du menu Jeu (chaines Pascal) */
    T_SON_ACTIF,
    T_SON_INACTIF,

    /* Nom du premier joueur : chaine Pascal, 15 caracteres au plus */
    T_JOUEUR_1,

    /* Messages en mode texte : ISO 646 francais ({ pour e accent aigu, } pour e
       accent grave), chaines Pascal */
    T_SYSTEME_REQUIS_1,
    T_SYSTEME_REQUIS_2,
    T_QUITTER,
    T_CONTINUER,

    /* Egalement en mode texte, mais formats de sprintf : code d'erreur, puis
       endroit pour le premier */
    T_ERREUR_FATALE,
    T_ERREUR_SYSTEME,

    /* Messages pour AlertWindow, chaines C. *0 est remplace par le code d'erreur
       ou la version. Les boutons suivent le dernier / ; ^ marque celui par defaut.
       Ne pas employer les boutons standard (#1 a #6), dans la langue du systeme */
    T_ERR_OUVRIR,
    T_ERR_SAUVER,
    T_ERR_VERSION,
    T_BASE_ILLISIBLE,
    T_BASE_EPUISEE,
    T_FERMER,
    T_SIX_CAMEMBERTS,
    T_QUESTION_FINALE,
    T_BRAVO,
    T_PARTICIPER,

    /* Dialogues de fichiers, chaines Pascal. Un nom de fichier : 15 caracteres au
       plus, sans espace ni accent */
    T_OU_BASE,
    T_OUVRIR_JEU,
    T_SAUVER_JEU,
    T_SANS_TITRE,

    /* Boutons des dialogues de fichiers, chaines Pascal. T_B_FERMER remonte au
       dossier precedent */
    T_B_OUVRIR,
    T_B_FERMER,
    T_B_DISQUES,
    T_B_SAUVER,
    T_B_DOSSIER,

    /* Place sur le disque, chaine Pascal : ^0 et ^1 sont remplaces par la place
       libre et la taille du disque */
    T_PLACE_LIBRE,

    /* Boutons, chaines Pascal. Leur largeur est fixee dans dialogs.c */
    T_B_PRECEDENT,
    T_B_SUIVANT,
    T_B_FIN,
    T_B_INFOS,
    T_B_ANNULER,
    T_B_VALIDER,
    T_B_SAIS_PAS,
    T_B_VOIR,
    T_B_BON,
    T_B_FAUX,
    T_B_CONTINUER,

    /* Textes des dialogues, chaines Pascal */
    T_JOUEUR,
    T_THEMES,

    /* Textes des dialogues avec style (LETextBox2), termines par \33 */
    T_NOM_JOUEURS,
    T_SCORES,
    T_INFOS_TITRE,
    T_INFOS_NOM,
    T_INFOS_VERSION,
    T_INFOS_NOMBRE,
    T_INFOS_THEMES,
    T_CHOIX_THEME,

    /* Dialogue Question, chaines C */
    T_REPONSE_FAUSSE,
    T_REPONSE_EXACTE,

    /* Dialogue A propos, chaines C ; les remerciements ont un style et finissent
       par \33 */
    T_AUTEURS,
    T_VERSION,
    T_NOUVEAUTES_1,
    T_NOUVEAUTES_2,
    T_REMERCIEMENTS,

    /* Les 9 pages des instructions, qui se suivent. Style, fin par \33 */
    T_INSTR_1,
    T_INSTR_2,
    T_INSTR_3,
    T_INSTR_4,
    T_INSTR_5,
    T_INSTR_6,
    T_INSTR_7,
    T_INSTR_8,
    T_INSTR_9,

    NB_TEXTES
};

extern Word langue;             /* langue courante */
extern char **textes;           /* ses textes */

#define TXT(numero) (textes[numero])

void ChoisirLangue(Word nouvelle);

#endif /* TEXTES_H */
