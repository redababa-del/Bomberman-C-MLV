#ifndef NIVEAU_H
#define NIVEAU_H

#include "plateau.h"

/* niveau : 11 lignes | 13 colonnes */
int niveau_charger(Plateau *p, int numero, Position *depart);
int niveau_est_viable(Plateau *p, Position depart);

#endif
