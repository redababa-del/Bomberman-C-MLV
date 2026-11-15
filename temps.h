#ifndef TEMPS_H
#define TEMPS_H

#include "types.h"
#include "plateau.h"

/* temps courant en ms */
void temps_maintenant_ms();

/* duree(ms) ecoulees depuis instant debut */
long temps_ecoule_ms(long debut);

/* attend 'ms' ms et fait rien si ms est negatif */
void temps_attendre_ms(long ms);

#endif