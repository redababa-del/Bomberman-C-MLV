#ifndef NIVEAU_H
#define NIVEAU_H

#include "plateau.h"

/* niveau : 11 lignes | 13 colonnes */
#define NIVEAU_LIGNES 11
#define NIVEAU_COLONNES 13

# charger le niveau
int niveau_charger(Plateau *p, int numero, Position *depart);

# tester si le niveau est viable
int niveau_est_viable(Plateau *p, Position depart);

#endif
