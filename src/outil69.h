/*
 *  Trivial Pursuit GS
 *
 *  Music Juke-box (Tool069), de Stephan Hadinger
 *
 *  Les appels utilises par le jeu, avec les memes numeros que dans l'en-tete
 *  MJUKE.H d'origine (1988), mais avec des prototypes ANSI. Ils passent par les
 *  outils prives de l'application, et non par ceux du systeme : le numero 69 du
 *  systeme peut appartenir a un autre outil. Ces appels ne sont surs que si l'outil
 *  est installe, voir OuvreMusique() dans sounds.c.
 */

#ifndef OUTIL69_H
#define OUTIL69_H

#include <types.h>

#define OUTILS_PRIVES 0xE10008  /* appel d'un outil prive (user tool set) */

/* mode 0 : les erreurs de fichier sont retournees sans dialogue */
extern pascal void MJStartUp(Word id, Word mode) inline(0x0245, OUTILS_PRIVES);
extern pascal void MJShutDown(void) inline(0x0345, OUTILS_PRIVES);

/* chemin : chaine Pascal modifiable, l'outil y force l'extension .MJK.
   La banque de sons nommee dans le fichier est lue dans ce prefixe */
extern pascal void MJMount(Pointer chemin, Word prefixe) inline(0x0945, OUTILS_PRIVES);
extern pascal void MJPlay(Word musique) inline(0x0A45, OUTILS_PRIVES);
extern pascal void MJStop(void) inline(0x0D45, OUTILS_PRIVES);

#endif /* OUTIL69_H */
