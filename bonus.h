#ifndef BONUS_H
#define BONUS_H

#include "types.h"


/* met active a 0 partout (debut partie) */
void bonus_init(Bonus bonus[]);

/* tirage au sort de bonus et creation */
void bonus_tirer(Bonus bonus[], int ligne, int colonne);

/* type de bonus actif ou BONUS_AUCUN */
TypesBonus bonus_a(const Bonus bonus[], int ligne, int colonne);

/* applique bonus si joueur le ramasse : 1 ramasse; 0 sinon */
int bonus_ramasser(Entites *e);


#endif