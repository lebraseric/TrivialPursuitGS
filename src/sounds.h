/*
 *  Trivial Pursuit GS
 *
 *  Sound management
 */

#ifndef SOUNDS_H
#define SOUNDS_H

#include <types.h>
#include "typedefs.h"

void DoActiveSon(void);
void JoueSon(DataBlock *, Word, Word);

/* Musique facultative du dialogue "A propos" */
Boolean OuvreMusique(Word id);
void ChargeMusique(void);
void JoueMusique(void);
void StoppeMusique(void);
Boolean FermeMusique(void);

#endif /* SOUNDS_H */
