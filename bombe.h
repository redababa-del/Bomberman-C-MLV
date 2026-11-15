#ifndef BOMBE_H
#define BOMBE_H
/* le fichier contient les fonctions des bombes */

#include "types.h"
#include "plateau.h"

/* Met tt les bombes inactif. */
void bombes_init(Bombe bombes[]);

/* Return 1 si y a bombe active en pos donnee, 0 sinon */
int bombe_presente(const Bombe bombes[], int ligne, int colonne);

/* Return nb bombes actuellement actives */
int bombes_compter(const Bombe bombes[]);

/* Pose bombe sous le joueur: Return 1 si bombe posee, 0 action refusee (max atteint, case occupee par bombe, tableau plein) */
int bombe_poser(Entites *e, const Plateau *p);

/* explosee bombes dont le delai est ecoule (les desactive et declenche l'explosion correspondante) */
void bombes_maj(Entites *e, Plateau *p);

/* Ajoute 'duree_ms' a l'instant de pose de chaque bombe active (pour que la pause ne fasse pas avancer les compteurs) */
void bombes_decaler(Bombe bombes[], long duree_ms);

#endif