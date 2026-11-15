#ifndef EXPLOSION_H
#define EXPLOSION_H
/* le fichier contient les fonctions des explosions */

#include "types.h"
#include "plateau.h"

/* met 'actif' a 0 partout (debut partie) */
void explosions_init(Explosion explosion[]);

/* cree les flammes d'une bombe qui explose */
void explosion_declencher(Entites *e, Plateau *p, int ligne, int colonne, int portee);

/* desactive les flammes apres 500ms de l'explosion */
void explosions_maj(Explosion explosions[]);

/* etat feu sur case, 1 oui, 0 sinon */
int explosion_presente(const Expoltions explosions[], int ligne, int colonne);

/* ajoute la duree de pause a l'instant de debut de chauqe explosion active */
void explosions_decaler(Explosion explosions[], long duree_ms);

#endif