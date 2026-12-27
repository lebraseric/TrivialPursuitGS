/*
CONTROL

Controle technique d'un lot de questions.


Syntaxe :

CONTROL lot

lot : nom du lot de questions a controler

Versions :
   0.1 : Premiere realisation (18/09/89)
   0.2 : Statistiques par type de question (23/09/89)
   0.3 : Correction boucle sans fin et debordements sur lot incorrect (27/12/26)

Auteur : Eric Le Bras

*/

#include <STDIO.H>
#include <STDLIB.H>
#include <TYPES.H>
#include <CTYPE.H>
#include <STRING.H>
#include <ERRNO.H>

#define LBUFF 256

FILE *flot;
char buffer[LBUFF + 1];
char *msg[] =
        {
                "Syntaxe : CONTROL lot",
                "Erreur",
                "Ligne",
                "Lot non trouv{",
                "Pas un lot de questions GENUS",
                "pas d'identification de question (#...)",
                "erreur num{ro de question",
                "erreur niveau de difficult{",
                "rupture de s{quence",
                "erreur num{ro de carte",
                "manque question et/ou r{ponse",
                "ligne trop longue"
        };
word ligne;
word carte, question, diff;
word total = 0;
word sdiff[6][3];
word ancCarte = 0;
boolean anom = FALSE;
boolean fin = FALSE;            /* plus de ligne a lire */

boolean control();
void controlCarte();
void controlQuestion();
void sauteTexte();
void testeQuestion();
void analyseIdent();
void warn();
void manqueQuestion();
void questionEnTrop();
void litLigne();
void prLigne();
void prStat();
word pourcent();
void strupr();
void erreur();
void errnum();

main(argc, argv)
int argc;
char **argv;
{
        if (argc != 2) erreur(0);
        exit(control(*(argv+1)));
}

boolean control(lot)
char *lot;
{
        if (!(flot = fopen(lot,"r")))
                if (errno == ENOENT)
                        erreur(3);
                else
                        errnum(errno);
        if (!fgets(buffer, LBUFF, flot)) errnum(errno);
        ligne = 1;
        strupr(buffer);
        if (strcmp(buffer, "GENUS\n")) erreur(4);
        printf("CONTROLE DE LOTS DE QUESTIONS TRIVIAL PURSUIT\n");
        printf("Version 0.3    27/12/26\n\n");
        printf("Controle du lot %s\n\n", lot);
        litLigne(buffer, LBUFF, flot);
        while (!fin) controlCarte();
        fclose(flot);
        prStat();
        return anom;
}

void controlCarte()
{
        word i;

        if (*buffer != '#')
                sauteTexte();
        else if (carte < 1) {
                warn(9);
                testeQuestion();
        }
        else {
                if (ancCarte && carte != ancCarte+1) warn(8);
                ancCarte = carte;
                for (i=1; i<=6; controlQuestion(i++));
        }
}

/* Controle la question i de la carte ancCarte */
void controlQuestion(i)
word i;
{
        if (*buffer != '#' && !fin) sauteTexte();
        /* chaque question en erreur est lue, pour toujours avancer dans le lot */
        while (!fin && carte == ancCarte && (question < i || question > 6)) {
                if (question < 1 || question > 6)
                        warn(6);
                else
                        questionEnTrop(question);
                testeQuestion();
                if (*buffer != '#' && !fin) sauteTexte();
        }
        if (fin || carte != ancCarte || question > i)
                manqueQuestion(i);
        else {
                if (diff < 1 || diff > 3) warn(7);
                testeQuestion();
        }
}

/* Passe les lignes jusqu'a la prochaine identification de question */
void sauteTexte()
{
        warn(5);
        do
                litLigne(buffer, LBUFF, flot);
        while (*buffer != '#' && !fin);
}

/* Lit la question et la reponse, puis la ligne suivante */
void testeQuestion()
{
        litLigne(buffer, LBUFF, flot);
        if (*buffer == '#' || fin)
                warn(10);
        else {
                litLigne(buffer, LBUFF, flot);
                if (*buffer == '#' || fin)
                        warn(10);
                else
                        litLigne(buffer, LBUFF, flot);
        }
}

void analyseIdent()
{
        carte = question = diff = 0;
        sscanf(buffer, "#%u,%u,%u", &carte, &question, &diff);
        total++;
        if (question >= 1 && question <= 6 && diff >= 1 && diff <= 3)
                sdiff[question-1][diff-1]++;
}

void warn(n)
word n;
{
        prLigne(buffer);
        printf("   -> %s\n", msg[n]);
}

void manqueQuestion(n)
word n;
{
        prLigne(buffer);
        printf("   -> manque question n[%u\n", n);
}

void questionEnTrop(n)
word n;
{
        prLigne(buffer);
        printf("   -> la question %u est en trop\n", n);
}

/* Lit une ligne. En fin de fichier, fin est vrai et la ligne est vide */
void litLigne(buffer, l, stream)
char *buffer;
int l;
FILE *stream;
{
        int c;

        if (!fgets(buffer, l, stream)) {
                if (ferror(stream)) errnum(errno);
                fin = TRUE;
                *buffer = '\0';
                return;
        }
        ligne++;
        if (!strchr(buffer, '\n') && strlen(buffer) == l-1) {
                warn(11);
                while ((c = getc(stream)) != '\n' && c != EOF);
        }
        if (*buffer == '#') analyseIdent();
}

void prLigne(buffer)
char *buffer;
{
        char *p;

        if (p = strchr(buffer, '\n')) *p = '\0';
        printf("%s %d : %.65s\n", msg[2], ligne, buffer);
        anom = TRUE;
}

void prStat()
{
        word i, j, tsujet, tdiff[3];

        tdiff[0] = tdiff[1] = tdiff[2] = 0;
        printf("\nLe lot contient %u questions r{parties ainsi :\n\n", total);
        printf("Sujet  Diff. 1     Diff. 2     Diff.3");
        for (i=0; i<6; i++) {
                printf("\n%u      ", i+1);
                tsujet = sdiff[i][0]+sdiff[i][1]+sdiff[i][2];
                for (j=0; j<3; j++) {
                        printf("%4u (%2u%%)  ", sdiff[i][j],
                                pourcent(sdiff[i][j], tsujet));
                        tdiff[j] += sdiff[i][j];
                }
        }
        printf("\nTotal  ");
        for (j=0; j<3; j++)
                printf("%4u (%2u%%)  ", tdiff[j],
                        pourcent(tdiff[j], tdiff[0]+tdiff[1]+tdiff[2]));
        printf("\n");
}

word pourcent(n, total)
word n, total;
{
        return total ? (word)(100L*n/total) : 0;
}

void strupr(s)
char *s;
{
        for (; *s; s++) *s = toupper(*s);
}

void erreur(n)
word n;
{
        printf("%s\n", *(msg+n));
        exit(n);
}

void errnum(n)
int n;
{
        printf("%s %d\n", *(msg+1), n);
        exit(1);
}
