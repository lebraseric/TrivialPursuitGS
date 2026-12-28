/*
 *  Trivial Pursuit GS
 *
 *  Music Juke-box (Tool069), de Stephan Hadinger
 *
 *  Les appels utilises par le jeu, avec les memes numeros que dans l'en-tete
 *  MJUKE.H d'origine (1988), mais avec des prototypes ANSI. Ces appels ne sont
 *  surs que si l'outil est charge, voir OuvreMusique() dans sounds.c.
 */

#ifndef OUTIL69_H
#define OUTIL69_H

#include <types.h>

/* mode 0 : les erreurs de fichier sont retournees sans dialogue */
extern pascal void MJStartUp(Word id, Word mode) inline(0x0245, dispatcher);
extern pascal void MJShutDown(void) inline(0x0345, dispatcher);

/* chemin : chaine Pascal modifiable, l'outil y force l'extension .MJK.
   La banque de sons nommee dans le fichier est lue dans ce prefixe */
extern pascal void MJMount(Pointer chemin, Word prefixe) inline(0x0945, dispatcher);
extern pascal void MJPlay(Word musique) inline(0x0A45, dispatcher);
extern pascal void MJStop(void) inline(0x0D45, dispatcher);

#endif /* OUTIL69_H */
