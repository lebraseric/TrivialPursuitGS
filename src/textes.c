/*
 *  textes.c -- Textes de l'interface
 *
 *  Tous les textes a traduire sont ici, avec une table par langue. Ne le sont
 *  pas : le nom du jeu, les boutons OK, les chemins de fichiers et les themes,
 *  qui viennent de la base de questions.
 *
 *  Accents en Mac OS Roman (\216 pour e accent aigu), sauf en mode texte.
 *  Chaque texte garde le format indique : chaine C, chaine Pascal ("\p...") ou
 *  texte avec style, termine par \33.
 */

#include "textes.h"


static char *francais[NB_TEXTES] = {
    /* Menus : definitions pour NewMenu. Les numeros d'articles sont repris dans
       ExecMenu, DoSetDiff, Coche et sounds.c. L'article 279 nomme l'autre langue */
    [T_MENU_QUESTIONS] =
">> Questions \\N5\r\
--Facile \\N270*11\r\
--Moyen \\N271*22\r\
--Expert \\N272*33\r\
--Incollable \\VN277*44\r\
--Participer... \\N273\r\
--Informations \\N276*Ii\r",
    [T_MENU_JEU] =
">> Jeu \\N4\r\
--Noms... \\N274\r\
--Scores \\VN275*==\r\
--Son actif \\N278\r\
--English \\N279\r",
    [T_MENU_EDITION] =
">> Edition \\DN3\r\
--Annuler \\VN250*Zz\r\
--Couper \\N251*Xx\r\
--Copier \\N252*Cc\r\
--Coller \\VN253*Vv\r\
--Effacer \\N254\r",
    [T_MENU_FICHIER] =
">> Fichier \\N2\r\
--Nouveau jeu... \\*NnN258\r\
--Ouvrir... \\VN259*Oo\r\
--Sauver \\N260*Ss\r\
--Sauver sous... \\VN261\r\
--Quitter \\N257*Qq\r",
    [T_MENU_POMME] =
">>@\\N1X\r\
--A propos de... \\N256\r\
--Instructions... \\VN262*??\r",

    /* Article 278 du menu Jeu (chaines Pascal) */
    [T_SON_ACTIF] = "\pSon actif",
    [T_SON_INACTIF] = "\pSon inactif",

    /* Nom du premier joueur : chaine Pascal, 15 caracteres au plus */
    [T_JOUEUR_1] = "\pJoueur 1",

    /* Messages en mode texte : ISO 646 francais ({ pour e accent aigu, } pour e
       accent grave), chaines Pascal */
    [T_SYSTEME_REQUIS_1] = "\pCe programme n{cessite le",
    [T_SYSTEME_REQUIS_2] = "\psyst}me 5.0 ou mieux.",
    [T_QUITTER] = "\pQuitter",
    [T_CONTINUER] = "\pContinuer",

    /* Egalement en mode texte, mais formats de sprintf : code d'erreur, puis
       endroit pour le premier */
    [T_ERREUR_FATALE] = "Erreur fatale $%.4X en %.4X",
    [T_ERREUR_SYSTEME] = "Erreur systeme $%.4X",

    /* Messages pour AlertWindow, chaines C. *0 est remplace par le code d'erreur
       ou la version. Les boutons suivent le dernier / ; ^ marque celui par defaut.
       Ne pas employer les boutons standard (#1 a #6), dans la langue du systeme */
    [T_ERR_OUVRIR] = "33/Erreur disque $*0 : impossible d'ouvrir la partie./^OK",
    [T_ERR_SAUVER] = "33/Erreur disque $*0 : la partie n'est pas sauv\216e./^OK",
    [T_ERR_VERSION] = "33/Jeu sauvegard\216 avec Trivial Pursuit version *0./^Continuer",
    [T_BASE_ILLISIBLE] = "33/Cette base de questions est illisible./^OK",
    [T_BASE_EPUISEE] =
"33/\
Questions \216puis\216es; la base va \220tre r\216initialis\216e./\
^Continuer\0",
    [T_FERMER] = "32/Voulez-vous sauver la partie avant de fermer ?/^Oui/Non/Annuler",
    [T_SIX_CAMEMBERTS] =
"90/\1J\1\0\r\r\1S\11\0Pas mal, pas mal...\r\r\
\1S\0\0Rendez-vous \210 la case centrale !/^Continuer",
    [T_QUESTION_FINALE] =
"90/\1J\1\0\r\r\1S\11\0F\216licitations !\r\r\r\
\1S\0\0Saurez-vous maintenant r\216pondre correctement \210 cette \
(ultime ?) question ?/^Continuer",
    [T_BRAVO] =
"90/\1J\1\0\1S\11\0\1C\6\0Bravo !\r\r\
\1S\0\0\1C\0\0Vous avez gagn\216 !!! Vous connaissez certainement les \
questions par c\317ur; aussi, n'attendez plus pour nous contacter afin de \
nous aider \210 taper les prochaines bases de questions Trivial Pursuit, \
et ainsi prendre part \210 cette \216pop\216e des temps modernes !\
\r\r3614 RTEL1 ou RTEL2 Bal Zubrowka/^OK",
    [T_PARTICIPER] =
"90/\
\1J\1\0Si vous d\216sirez participer \210 \15\
l'\216laboration de la prochaine Base \15\
de Questions de \15\
\1F\5\0\000\014Trivial Pursuit GS\15\1F\0\0\0\0 \r \
Faites-vous conna\224tre !!! \15\
Minitel : 3614 RTEL1 ou RTEL2 \15\
Bal Zubrowka/^Continuer\0",

    /* Dialogues de fichiers, chaines Pascal. Un nom de fichier : 15 caracteres au
       plus, sans espace ni accent */
    [T_OU_BASE] = "\pO\235 se trouve la base de questions ?",
    [T_OUVRIR_JEU] = "\pOuvrir le jeu :",
    [T_SAUVER_JEU] = "\pSauver le jeu sous :",
    [T_SANS_TITRE] = "\pSans.titre",

    /* Boutons des dialogues de fichiers, chaines Pascal. T_B_FERMER remonte au
       dossier precedent */
    [T_B_OUVRIR] = "\pOuvrir",
    [T_B_FERMER] = "\pFermer",
    [T_B_DISQUES] = "\pDisques",
    [T_B_SAUVER] = "\pSauver",
    [T_B_DOSSIER] = "\pNouv. dossier",

    /* Place sur le disque, chaine Pascal : ^0 et ^1 sont remplaces par la place
       libre et la taille du disque */
    [T_PLACE_LIBRE] = "\p^0K libres sur ^1K",

    /* Boutons, chaines Pascal. Leur largeur est fixee dans dialogs.c */
    [T_B_PRECEDENT] = "\pPr\216c\216dent",
    [T_B_SUIVANT] = "\pSuivant",
    [T_B_FIN] = "\pFin",
    [T_B_INFOS] = "\pInfos...",
    [T_B_ANNULER] = "\pAnnuler",
    [T_B_VALIDER] = "\pValider",
    [T_B_SAIS_PAS] = "\pJe ne sais pas...",
    [T_B_VOIR] = "\pVoir la r\216ponse...",
    [T_B_BON] = "\pJ'ai bon",
    [T_B_FAUX] = "\pJ'ai faux",
    [T_B_CONTINUER] = "\pContinuer",

    /* Textes des dialogues, chaines Pascal */
    [T_JOUEUR] = "\pJoueur",
    [T_THEMES] = "\pTh\217mes",

    /* Textes des dialogues avec style (LETextBox2), termines par \33 */
    [T_NOM_JOUEURS] = "\1J\1\0\1S\1\0Nom des joueurs\33",
    [T_SCORES] = "\1J\1\0\1S\1\0Scores\33",
    [T_INFOS_TITRE] = "\1C\0\0\1B\17\0\1J\1\0\1S\1\0Infos Base\1S\0\0\33",
    [T_INFOS_NOM] = "\1C\0\0\1B\17\0\1J\0\0Nom :\33",
    [T_INFOS_VERSION] = "\1C\0\0\1B\17\0\1J\0\0Version :\33",
    [T_INFOS_NOMBRE] = "\1C\0\0\1B\17\0\1J\0\0Nombre de questions :\33",
    [T_INFOS_THEMES] = "\1C\0\0\1B\17\0\1J\0\0\1S\2\0Th\217mes :\1S\0\0\33",
    [T_CHOIX_THEME] = "\1C\0\0\1B\17\0\1J\0\0Choisissez un th\217me :\33",

    /* Dialogue Question, chaines C */
    [T_REPONSE_FAUSSE] = "R\216ponse \210 priori fausse...",
    [T_REPONSE_EXACTE] = "Bravo !!! R\216ponse exacte !!!",

    /* Dialogue A propos, chaines C ; les remerciements ont un style et finissent
       par \33 */
    [T_AUTEURS] = "par Zubrowka et 42-Crew",
    [T_VERSION] = "Version 1.03 - 29/12/2026",
    [T_NOUVEAUTES_1] = "Nouveau : jeu et questions",
    [T_NOUVEAUTES_2] = "en fran\215ais et en anglais",
    [T_REMERCIEMENTS] =
"\1J\1\0Nous remercions ici pour leur courage et pour leur \
aide inestimable : \
\r CLARIS, LAMBDA GS, JIHAILDE, PEPE GS \r\r \
Vous pouvez nous joindre sur \r 3614 code RTEL1, Bal Zubrowka \r \
pour toutes remarques ou suggestions, ainsi que pour nous signaler \
toute erreur de frappe ou d'orthographe \
dans les questions/r\216ponses ; il vous suffit de noter le num\216ro \
de la carte, le th\217me, la ou les fautes \216ventuelles, et de nous transmettre \
tout cela via le serveur. \r Nos amiti\216s \210 tous, et \r\r \
\1S\10\0Longue Vie au GS !!!\33",

    /* Les 9 pages des instructions, qui se suivent. Style, fin par \33 */
    [T_INSTR_1] =
"\1S\5\0But du Jeu :\r\r\
\1S\0\0Le gagnant est celui qui arrive dans la case centrale apr\217s avoir \
r\216colt\216 les parts de camembert de chaque cat\216gorie et qui r\216pond \
alors correctement \210 la question pos\216e par l'ordinateur. Celui-ci \
choisira le th\217me en fonction des choix pr\216c\216dents du joueur : le \
th\217me le moins sollicit\216 !\r\
Pour r\216colter les parts de camembert, les joueurs doivent aller dans \
chacun des Quartiers G\216n\216raux des six cat\216gories et r\216pondre \
correctement aux questions pos\216es.\r\33",
    [T_INSTR_2] =
"\1S\5\0D\216but de la partie : \r\r\
\1S\0\0Chaque joueur s'inscrit dans la liste des joueurs gr\211ce \210 \
l'option \1S\1\0Noms...\1S\0\0 du menu \1S\1\0Jeu\1S\0\0. \
Leurs noms apparaissent alors dans la fen\220tre \210 droite de l'\216cran, \
dans l'ordre \210 suivre pour le d\216roulement du jeu. \
Pour modifier le nom d'un joueur en cours de jeu, s\216lectionner \210 nouveau \
l'option \1S\1\0Noms...\1S\0\0 du menu \1S\1\0Jeu\1S\0\0. \
L'option \1S\1\0Nouveau jeu...\1S\0\0 du menu \1S\1\0Fichier\1S\0\0 aura \
pour effet de remettre cette liste \210 z\216ro.\r\33",
    [T_INSTR_3] =
"\rLe premier joueur clique sur le d\216, et en partant de la case \
centrale, avance son pion dans l'une des cases propos\216es par \
l'ordinateur.\r\
Quand un joueur arrive sur une case ou sur le QG d'une cat\216gorie, \
il se voit poser une question sous forme d'un dialogue. \
Le joueur peut \210 cet instant taper une r\216ponse et la valider, ou donner \
sa langue au chat et cliquer sur le bouton \42Je ne sais pas\42.\33",
    [T_INSTR_4] =
"Dans le cas d'une proposition du joueur, trois cas se pr\216sentent : \r \
- la r\216ponse est exacte, \r \
- la r\216ponse est \210 priori exacte, \r \
- la r\216ponse est \210 priori fausse \r\r \
Dans le dernier cas, le joueur peut proposer une r\216ponse \
jusqu'\210 ce que l'ordinateur analyse celle-ci comme exacte ou \
\210 priori exacte, ou bien appuyer sur le bouton \
\42Voir la r\216ponse\42.\33",
    [T_INSTR_5] =
"Dans le cas d'une r\216ponse \210 priori exacte ou si le joueur a cliqu\216 sur \
\42Voir la r\216ponse\42, la r\216ponse est donn\216e avec la \
possibilit\216 pour le joueur de confirmer si sa r\216ponse \
est bonne ou non. \
Il utilise pour cela les boutons \42J'ai bon\42 ou \42J'ai faux\42.\r\r \
Si la r\216ponse est correcte, le joueur rejoue en cliquant \210 \
nouveau sur le d\216. Sinon, c'est au tour du joueur suivant \
dans la liste de poursuivre le jeu.\r\33",
    [T_INSTR_6] =
"\1S\5\0D\216roulement de la partie :\r\r\1S\0\0\
Quand un joueur r\216pond correctement \210 une question de Quartier G\216n\216ral \
de cat\216gorie, il voit appara\224tre sous son nom la part de camembert \
de la couleur correspondante. Si sa r\216ponse est inexacte, il doit quitter \
le QG au tour suivant.\r\
Un joueur qui atteint l'une des 12 cases marqu\216es d'un d\216 recommence \
en cliquant \210 nouveau sur le d\216.\r\33",
    [T_INSTR_7] =
"Quand un joueur arrive dans la case centrale avant d'avoir r\216colt\216 \
toutes les parts de camembert de chaque cat\216gorie, cette case devient pour lui \
une case de libre choix, et un dialogue appara\224t o\235 le joueur choisit \
lui-m\220me le th\217me de la question.\r\
A chaque instant du jeu, il est possible de consulter un tableau des \
scores, qui donne par cat\216gorie le nombre de questions choisies \
par chacun des joueurs ainsi qu'un pourcentage global de r\216ussite ; \
c'est l'option \1S\1\0Scores\1S\0\0 du menu \1S\1\0Jeu\1S\0\0.\33",
    [T_INSTR_8] =
"Nous avons attribu\216 \210 chaque question un niveau de difficult\216 \
(tout \210 fait relatif !), qui permet gr\211ce aux diff\216rentes \
options du menu \1S\1\0Questions\1S\0\0 de rendre le jeu plus ou moins \
accessible et attractif \210 ceux que ce jeu rebute par sa difficult\216.\r\
\rUn joueur peut se retirer temporairement du jeu en cliquant sur la case \
figurant \210 c\231t\216 de son nom dans la fen\220tre de droite.\r\
Le menu \1S\1\0Jeu\1S\0\0 permet aussi de changer de langue.\33",
    [T_INSTR_9] =
"\1S\5\0Le gagnant :\r\r\1S\0\0\
Apr\217s avoir r\216pondu correctement \210 chaque question des six \
Quartiers G\216n\216raux, le joueur doit donc retourner \210 la case \
centrale pour essayer de r\216pondre \210 la question finale pos\216e par \
l'ordinateur. S'il conna\224t la r\216ponse \210 cette derni\217re question, \
il est d\216clar\216 vainqueur.\33",
};


static char *anglais[NB_TEXTES] = {
    /* Menus : definitions pour NewMenu. Les numeros d'articles sont repris dans
       ExecMenu, DoSetDiff, Coche et sounds.c. L'article 279 nomme l'autre langue */
    [T_MENU_QUESTIONS] =
">> Questions \\N5\r\
--Easy \\N270*11\r\
--Medium \\N271*22\r\
--Expert \\N272*33\r\
--Unbeatable \\VN277*44\r\
--Contribute... \\N273\r\
--Information \\N276*Ii\r",
    [T_MENU_JEU] =
">> Game \\N4\r\
--Names... \\N274\r\
--Scores \\VN275*==\r\
--Sound on \\N278\r\
--Fran\215ais \\N279\r",
    [T_MENU_EDITION] =
">> Edit \\DN3\r\
--Undo \\VN250*Zz\r\
--Cut \\N251*Xx\r\
--Copy \\N252*Cc\r\
--Paste \\VN253*Vv\r\
--Clear \\N254\r",
    [T_MENU_FICHIER] =
">> File \\N2\r\
--New Game... \\*NnN258\r\
--Open... \\VN259*Oo\r\
--Save \\N260*Ss\r\
--Save As... \\VN261\r\
--Quit \\N257*Qq\r",
    [T_MENU_POMME] =
">>@\\N1X\r\
--About Trivial Pursuit... \\N256\r\
--Instructions... \\VN262*??\r",

    /* Article 278 du menu Jeu (chaines Pascal) */
    [T_SON_ACTIF] = "\pSound on",
    [T_SON_INACTIF] = "\pSound off",

    /* Nom du premier joueur : chaine Pascal, 15 caracteres au plus */
    [T_JOUEUR_1] = "\pPlayer 1",

    /* Messages en mode texte, chaines Pascal */
    [T_SYSTEME_REQUIS_1] = "\pThis program needs",
    [T_SYSTEME_REQUIS_2] = "\pSystem 5.0 or later.",
    [T_QUITTER] = "\pQuit",
    [T_CONTINUER] = "\pContinue",

    /* Egalement en mode texte, mais formats de sprintf : code d'erreur, puis
       endroit pour le premier */
    [T_ERREUR_FATALE] = "Fatal error $%.4X at %.4X",
    [T_ERREUR_SYSTEME] = "System error $%.4X",

    /* Messages pour AlertWindow, chaines C. *0 est remplace par le code d'erreur
       ou la version. Les boutons suivent le dernier separateur ; ^ marque celui par defaut.
       Ne pas employer les boutons standard (#1 a #6), dans la langue du systeme.
       Le separateur est / ou, si le texte contient une adresse, | */
    [T_ERR_OUVRIR] = "33/Disk error $*0: the game could not be opened./^OK",
    [T_ERR_SAUVER] = "33/Disk error $*0: the game was not saved./^OK",
    [T_ERR_VERSION] = "33/This game was saved by Trivial Pursuit version *0./^Continue",
    [T_BASE_ILLISIBLE] = "33/This question base cannot be read./^OK",
    [T_BASE_EPUISEE] = "33/No questions left: the base will be reset./^Continue",
    [T_FERMER] = "32/Do you want to save the game before closing it?/^Yes/No/Cancel",
    [T_SIX_CAMEMBERTS] =
"90/\1J\1\0\r\r\1S\11\0Not bad, not bad...\r\r\
\1S\0\0Now head for the center square!/^Continue",
    [T_QUESTION_FINALE] =
"90/\1J\1\0\r\r\1S\11\0Congratulations!\r\r\r\
\1S\0\0Now, can you give the right answer to this \
(final?) question?/^Continue",
    [T_BRAVO] =
"90|\1J\1\0\1S\11\0\1C\6\0Well done!\r\r\
\1S\0\0\1C\0\0You have won!!! You must know the questions by heart \
by now, so why not help us write the next Trivial Pursuit question \
bases, and take part in this epic of modern times?\
\r\rgithub.com/lebraseric/\rTrivialPursuitGS|^OK",
    [T_PARTICIPER] =
"90|\
\1J\1\0If you would like to help \15\
create the next Question Base \15\
for \15\
\1F\5\0\000\014Trivial Pursuit GS\15\1F\0\0\0\0 \r \
get in touch!!! \15\
github.com/lebraseric/ \15\
TrivialPursuitGS|^Continue",

    /* Dialogues de fichiers, chaines Pascal. Un nom de fichier : 15 caracteres au
       plus, sans espace ni accent */
    [T_OU_BASE] = "\pWhere is the question base?",
    [T_OUVRIR_JEU] = "\pOpen which game:",
    [T_SAUVER_JEU] = "\pSave the game as:",
    [T_SANS_TITRE] = "\pUntitled",

    /* Boutons des dialogues de fichiers, chaines Pascal. T_B_FERMER remonte au
       dossier precedent */
    [T_B_OUVRIR] = "\pOpen",
    [T_B_FERMER] = "\pClose",
    [T_B_DISQUES] = "\pDisks",
    [T_B_SAUVER] = "\pSave",
    [T_B_DOSSIER] = "\pNew Folder",

    /* Place sur le disque, chaine Pascal : ^0 et ^1 sont remplaces par la place
       libre et la taille du disque */
    [T_PLACE_LIBRE] = "\p^0K free of ^1K",

    /* Boutons, chaines Pascal. Leur largeur est fixee dans dialogs.c */
    [T_B_PRECEDENT] = "\pPrevious",
    [T_B_SUIVANT] = "\pNext",
    [T_B_FIN] = "\pDone",
    [T_B_INFOS] = "\pInfo...",
    [T_B_ANNULER] = "\pCancel",
    [T_B_VALIDER] = "\pSubmit",
    [T_B_SAIS_PAS] = "\pI don't know...",
    [T_B_VOIR] = "\pShow the answer...",
    [T_B_BON] = "\pI was right",
    [T_B_FAUX] = "\pI was wrong",
    [T_B_CONTINUER] = "\pContinue",

    /* Textes des dialogues, chaines Pascal */
    [T_JOUEUR] = "\pPlayer",
    [T_THEMES] = "\pCategories",

    /* Textes des dialogues avec style (LETextBox2), termines par \33 */
    [T_NOM_JOUEURS] = "\1J\1\0\1S\1\0Player Names\33",
    [T_SCORES] = "\1J\1\0\1S\1\0Scores\33",
    [T_INFOS_TITRE] = "\1C\0\0\1B\17\0\1J\1\0\1S\1\0Base Info\1S\0\0\33",
    [T_INFOS_NOM] = "\1C\0\0\1B\17\0\1J\0\0Name:\33",
    [T_INFOS_VERSION] = "\1C\0\0\1B\17\0\1J\0\0Version:\33",
    [T_INFOS_NOMBRE] = "\1C\0\0\1B\17\0\1J\0\0Number of questions:\33",
    [T_INFOS_THEMES] = "\1C\0\0\1B\17\0\1J\0\0\1S\2\0Categories:\1S\0\0\33",
    [T_CHOIX_THEME] = "\1C\0\0\1B\17\0\1J\0\0Choose a category:\33",

    /* Dialogue Question, chaines C */
    [T_REPONSE_FAUSSE] = "Probably the wrong answer...",
    [T_REPONSE_EXACTE] = "Well done!!! Right answer!!!",

    /* Dialogue A propos, chaines C ; les remerciements ont un style et finissent
       par \33 */
    [T_AUTEURS] = "by Zubrowka and 42-Crew",
    [T_VERSION] = "Version 1.03 - 29 Dec 2026",
    [T_NOUVEAUTES_1] = "New: game and questions",
    [T_NOUVEAUTES_2] = "in English and French",
    [T_REMERCIEMENTS] =
"\1J\1\0Our thanks for their courage and their \
invaluable help go to: \
\r CLARIS, LAMBDA GS, JIHAILDE, PEPE GS \r\r \
You can reach us at \r github.com/lebraseric/ \r TrivialPursuitGS \r \
with any comments or suggestions, and to report any mistakes \
in the questions or answers: just note the card number, \
the category and what is wrong, and open an issue there. \
\r Best wishes to all, and \r\r \
\1S\10\0Long Live the GS!!!\33",

    /* Les 9 pages des instructions, qui se suivent. Style, fin par \33 */
    [T_INSTR_1] =
"\1S\5\0Aim of the Game:\r\r\
\1S\0\0The winner is the player who reaches the center square after \
collecting the wedges of all six categories, and then gives the right \
answer to the question asked by the computer. The computer picks the \
category from the player's earlier choices: the one played least!\r\
To collect the wedges, players must go to the headquarters of each of the \
six categories and give the right answers to the questions asked \
there.\r\33",
    [T_INSTR_2] =
"\1S\5\0Starting the Game:\r\r\
\1S\0\0The players enter their names in the list with the \
\1S\1\0Names...\1S\0\0 command in the \1S\1\0Game\1S\0\0 menu. \
The names then appear in the window on the right of the screen, in \
the order of play. \
To change a player's name during the game, choose \
\1S\1\0Names...\1S\0\0 in the \1S\1\0Game\1S\0\0 menu again. \
The \1S\1\0New Game...\1S\0\0 command in the \1S\1\0File\1S\0\0 menu \
clears the list.\r\33",
    [T_INSTR_3] =
"\rThe first player clicks the die and, starting from the center \
square, moves to one of the squares offered by the computer.\r\
When a player lands on a square or on the headquarters of a category, \
a question appears in a dialog box. \
The player can then type an answer and submit it, or give up and click \
the \42I don't know\42 button.\33",
    [T_INSTR_4] =
"When the player submits an answer, there are three possibilities: \r \
- the answer is right, \r \
- the answer is probably right, \r \
- the answer is probably wrong. \r\r \
In the last case, the player can keep trying until the computer finds \
the answer right or probably right, or click the \
\42Show the answer\42 button.\33",
    [T_INSTR_5] =
"When the answer is probably right, or when the player has clicked \
\42Show the answer\42, the correct answer is displayed and the player \
says whether the answer given was right, \
with the \42I was right\42 and \42I was wrong\42 buttons.\r\r \
If the answer is right, the player clicks the die again and plays \
another turn. If not, it is the turn of the next player in \
the list.\r\33",
    [T_INSTR_6] =
"\1S\5\0Playing the Game:\r\r\1S\0\0\
When a player gives the right answer at a category headquarters, the \
wedge of that color appears under the player's name. If the \
answer is wrong, the player must leave the headquarters on the next \
turn.\r\
A player who lands on one of the 12 squares marked with a die \
clicks the die again for another turn.\r\33",
    [T_INSTR_7] =
"When a player lands on the center square before collecting the wedges \
of all the categories, the square becomes a free choice: a dialog box \
appears, and the player picks the category of the question.\r\
At any time during the game, you can display a table of the scores. For \
each player, it gives the number of questions played in each category \
and the overall percentage of right answers: \
choose \1S\1\0Scores\1S\0\0 in the \1S\1\0Game\1S\0\0 menu.\33",
    [T_INSTR_8] =
"We have given each question a level of difficulty (a matter of \
opinion!). The commands in the \1S\1\0Questions\1S\0\0 menu use it to make \
the game more accessible, and more fun, for anyone put off by its \
difficulty.\r\
\rPlayers can leave the game for a while by clicking the box \
next to their name in the window on the right.\r\
\rThe last item of the \1S\1\0Game\1S\0\0 menu changes the language of the \
game and of the questions.\33",
    [T_INSTR_9] =
"\1S\5\0The Winner:\r\r\1S\0\0\
After giving the right answer at all six category headquarters, the \
player must return to the center square and try to answer the final \
question asked by the computer. A player who knows the answer to \
this last question is declared the winner.\33",
};


/* Dans l'ordre des langues de textes.h */
static char **langues[NB_LANGUES] = { francais, anglais };

char **textes = francais;
Word langue = FRANCAIS;


/* Change la langue des textes. Ce qui est deja affiche, dont les menus, reste a
   redessiner par l'appelant */
void ChoisirLangue(Word nouvelle)
{
    if (nouvelle < NB_LANGUES)
        textes = langues[langue = nouvelle];
}
