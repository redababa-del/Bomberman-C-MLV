#ifndef BONUS_H
#define BONUS_H

#include "types.h"

/* Met tous les bonus du tableau à l'état inactif. */
void bonus_init(Bonus bonus[]);

/* Tire au sort (1 chance sur PROBA_BONUS) si un bonus apparaît à la position
   donnée, et dans ce cas crée un bonus de type aléatoire. */
void bonus_tirer(Bonus bonus[], int ligne, int colonne);

/* Renvoie le type du bonus actif à la position donnée, ou BONUS_AUCUN. */
TypeBonus bonus_a(const Bonus bonus[], int ligne, int colonne);

/* Si le joueur est sur un bonus actif, applique son effet et le désactive.
   Renvoie 1 si un bonus a été ramassé, 0 sinon. */
int bonus_ramasser(Entites *e);

#endif