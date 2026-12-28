/*
 *  Trivial Pursuit GS
 *
 *  Music Juke-box (Tool069), de Stephan Hadinger
 *
 *  L'en-tete MJUKE.H d'origine est perdu : les numeros d'appel viennent des
 *  objets de 1990. Ces appels ne sont surs que si l'outil est charge, voir
 *  OuvreMusique() dans sounds.c.
 */

#ifndef MJUKE_H
#define MJUKE_H

#include <types.h>

/* mode 0 : les erreurs de fichier sont retournees sans dialogue */
extern pascal void MJStartUp(Word id, Word mode) inline(0x0245, dispatcher);
extern pascal void MJShutDown(void) inline(0x0345, dispatcher);

/* chemin : chaine Pascal modifiable, l'outil y force l'extension .MJK.
   La banque de sons nommee dans le fichier est lue dans ce prefixe */
extern pascal void MJMount(Pointer chemin, Word prefixe) inline(0x0945, dispatcher);
extern pascal void MJPlay(Word musique) inline(0x0A45, dispatcher);
extern pascal void MJStop(void) inline(0x0D45, dispatcher);

#endif /* MJUKE_H */
