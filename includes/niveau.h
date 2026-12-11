#ifndef NIVEAU_H
#define NIVEAU_H

#include "plateau.h"

#define NIVEAU_LIGNES 11 /* dimensions de niveaux : impaires */
#define NIVEAU_COLONNES 13 /* et inferieures aux tailles maximales */

int niveau_charger(Plateau *p, int numero, Position *depart);
int niveau_est_viable(Plateau *p, Position depart);

#endif