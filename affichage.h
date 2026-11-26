#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "types.h"
#include "plateau.h"

#define TAILLE_CASE 80

void affichage_jeu(const Plateau *p, const Entites *e, int niveau, long temps_ms);
void affichage_meilleurs_scores(int largeur, int hauteur);
void affichage_saisir_nom(int largeur, int hauteur, char *nom, int taille_max);

#endif