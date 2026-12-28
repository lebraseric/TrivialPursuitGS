/*
MERGE

Fusion des fichiers .INFO,  .IND et .DATA afin de produire une base de
questions Trivial Pursuit.


Syntaxe :

MERGE base

base : nom generique de la base de questions Trivial Pursuit

Dans base.info, la ligne L:EN annonce une base en anglais. Sans elle, ou avec
L:FR, la base est en francais.


Auteur : Eric Le Bras


Versions :
0.1    10/10/89     Premiere realisation
0.2    28/12/26     Langue de la base

*/

#include <STDIO.H>
#include <STDLIB.H>
#include <ERRNO.H>
#include <STRING.H>
#include <TYPES.H>
#include <GSOS.H>
#include "typedefs.h"
#include "textes.h"

#define LBUFF 1024

/* Type des bases de questions, attendu par le dialogue d'ouverture du jeu */
#define TYPE_BASE 0xF5
#define AUX_BASE  0x6367

extern int _toolErr;

FILE *fbase, *finfo, *findex, *fdata;
tInfoRec infoRec;
char buffer[LBUFF];
char *msg[] = {
   "\nSyntaxe : MERGE base",
   "Erreur n[",
   "Fichier non trouv{",
   "Nom de base > 10 caract}res",
   "Nombre de questions erron{",
   "Impossible de fixer le type de la base, erreur",
   "Trop de questions pour une seule base",
   "Fichier .DATA incorrect",
   "Langue inconnue dans le fichier .INFO (L:FR ou L:EN)"
};

void merge();
void openfiles();
void errfic();
Word codeLangue();
void writeinfo();
char *convstr();
void writeindex();
void writedata();
void settype();
void erreur();
void errnum();

main(argc, argv)
int argc;
char **argv;
{
   if (argc != 2) erreur(0);
   printf("GENERATION DE BASES DE QUESTIONS TRIVIAL PURSUIT\n");
   printf("Version 0.2    28/12/26\n\n");
   merge(*(argv+1));
}

void merge(base)
char *base;
{
   openfiles(base);
   printf("G{n{ration de la base %s\n", base);
   writeinfo();
   writeindex();
   writedata();
   fclose(finfo);
   fclose(findex);
   fclose(fdata);
   fclose(fbase);
   settype(base);
}

void openfiles(base)
char *base;
{
   char nomfic[16];
   word l;

   if ((l = strlen(base)) > 10) erreur(3);
   strcpy(nomfic, base);
   strcpy(nomfic + l, ".info");
   if (!(finfo = fopen(nomfic, "r")))
       if (errno == ENOENT)
           errfic(nomfic);
       else
           errnum();
   strcpy(nomfic + l, ".ind");
   if (!(findex = fopen(nomfic, "rb")))
       if (errno == ENOENT)
           errfic(nomfic);
       else
           errnum();
   strcpy(nomfic + l, ".data");
   if (!(fdata = fopen(nomfic, "rb")))
       if (errno == ENOENT)
           errfic(nomfic);
       else
           errnum();
   if (!(fbase = fopen(base, "wb"))) errnum();
}

void errfic(nomfic)
char *nomfic;
{
   printf("%s : %s\n", *(msg+2), nomfic);
   exit(2);
}

void writeinfo()
{
   word linfo;

   linfo = sizeof(infoRec);
   infoRec.langue = FRANCAIS;
   infoRec.codage = CODAGE;
   if (!fwrite((char *)&linfo, sizeof(linfo), 1, fbase)) errnum();
   while (fgets(buffer, LBUFF, finfo)) {
       switch (toupper(*buffer)) {
           case 'N' : sscanf(buffer, "%*c:%29[^\n]", infoRec.nom);
                      break;
           case 'V' : sscanf(buffer, "%*c:%u", &infoRec.version);
                      break;
           case '#' : sscanf(buffer, "%*c:%u", &infoRec.nbQuest);
                      break;
           case 'L' : infoRec.langue = codeLangue(buffer);
                      break;
           case '1' :
           case '2' :
           case '3' :
           case '4' :
           case '5' :
           case '6' : if (buffer[1] == ':')
                           convstr(infoRec.theme[*buffer - 49], buffer + 2,
                                   (word) sizeof(infoRec.theme[0]));
                      break;
       }
   }
   if (ferror(finfo)) errnum();
   if (!fwrite((char *)&infoRec, sizeof(infoRec), 1, fbase)) errnum();
}

/* Langue annoncee par une ligne L:FR ou L:EN */
Word codeLangue(ligne)
char *ligne;
{
   char nom[4];

   if (sscanf(ligne, "%*c:%3s", nom) == 1) {
       if (!strcmp(nom, "FR")) return FRANCAIS;
       if (!strcmp(nom, "EN")) return ANGLAIS;
   }
   erreur(8);
}

/* Convertit src en Mac OS Roman dans dest, qui fait taille octets.
   Un texte trop long est tronque */
char *convstr(dest, src, taille)
char *dest, *src;
word taille;
{
   char *p = dest, c;

   while (*src && *src != '\n') {
       c = *src++;
       switch (c) {
           case '@' : c = '\210';
                      break;
           case '\\' : c = '\215';
                       break;
           case '{' : c = '\216';
                      break;
           case '}' : c = '\217';
                      break;
           case '|' : c = '\235';
                      break;
           case '~' :           /* trema : code du circonflexe + 1 */
           case '^' : if (!*src || *src == '\n') continue;
                      switch (*src) {
                           case 'a' : c = (c == '~') + '\211';
                                      break;
                           case 'e' : c = (c == '~') + '\220';
                                      break;
                           case 'i' : c = (c == '~') + '\224';
                                      break;
                           case 'o' : c = (c == '~') + '\231';
                                      break;
                           case 'u' : c = (c == '~') + '\236';
                                      break;
                           default : c = *src;
                      }
                      src++;
                      break;
       }
       if (dest - p >= taille - 1) {
           printf("Attention, texte tronqu{ @ %u caract}res : %s",
                  taille - 1, buffer);
           break;
       }
       *dest++ = c;
   }
   *dest = '\0';
   return p;
}

void writeindex()
{
   word offset, i;
   struct {
       char filler[3];
       long adrQuest;
   } indrec;

   if (!fread((char *)&offset, sizeof(offset), 1, findex)) errnum();
   if (offset/sizeof(indrec) != infoRec.nbQuest) erreur(4);
   /* la position du premier texte doit tenir sur 16 bits */
   if ((long)offset + sizeof(infoRec) + 4 > 65535L) erreur(6);
   offset += sizeof(infoRec) + 4;
   if (!fwrite((char *)&offset, sizeof(offset), 1, fbase)) errnum();
   for (i=1; i<=infoRec.nbQuest; i++) {
       if (!fread(&indrec, sizeof(indrec), 1, findex)) errnum();
       indrec.adrQuest += offset;
       if (!fwrite(&indrec, sizeof(indrec), 1, fbase)) errnum();
   }
}

void writedata()
{
   word ldata;

   while (fread((char *)&ldata, sizeof(ldata), 1, fdata) == 1) {
       if (ldata > LBUFF || fread(buffer, 1, ldata, fdata) != ldata) erreur(7);
       if (!fwrite((char *)&ldata, sizeof(ldata), 1, fbase)) errnum();
       if (fwrite(buffer, 1, ldata, fbase) != ldata) errnum();
   }
   if (ferror(fdata)) errnum();
}

/* Donne au fichier base le type des bases de questions */
void settype(base)
char *base;
{
   static GSString255 nom;
   static FileInfoRecGS info = { 4, &nom };

   strcpy(nom.text, base);
   nom.length = strlen(base);
   GetFileInfoGS(&info);
   if (!_toolErr) {
       info.fileType = TYPE_BASE;
       info.auxType = AUX_BASE;
       SetFileInfoGS(&info);
   }
   if (_toolErr) {
       printf("%s $%x\n", *(msg+5), _toolErr);
       exit(5);
   }
}

void erreur(n)
word n;
{
   printf("%s\n", *(msg+n));
   exit(n);
}

void errnum()
{
   printf("%s %d\n", *(msg+1), errno);
   exit(1);
}
