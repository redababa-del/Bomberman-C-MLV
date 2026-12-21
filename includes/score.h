#ifndef SCORE_H
#define SCORE_H

#include "types.h"


/* Gestion du score */

/* Calcule les points bonus selon le temps passe sur un niveau. */
int score_points_rapidite(long duree_ms);

/* Ajoute les points d'un niveau termine et les points de rapidite. */
void score_niveau_termine(int *score, long duree_ms);

/* Ajoute les points gagnes en detruisant un mur. */
void score_mur_detruit(int *score);

/* Ajoute les points gagnes en ramassant un bonus. */
void score_bonus_ramasse(int *score);


/* Gestion du classement */

/* Initialise un classement vide. */
void classement_init(Classement *c);

/* Ajoute un joueur a sa place et conserve son meilleur resultat. */
int classement_inserer(Classement *c, char *nom, int valeur, int plus_grand_meilleur);

/* Charge les resultats depuis un fichier. */
int classement_charger(Classement *c, char *nom_fichier, int plus_grand_meilleur);

/* Enregistre le classement dans un fichier. */
int classement_sauver(Classement *c, char *nom_fichier);

/* Affiche le classement dans le terminal. */
void classement_afficher(Classement *c);

#endif
