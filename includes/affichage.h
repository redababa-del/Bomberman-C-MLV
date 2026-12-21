#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "types.h"
#include "plateau.h"

/* Dessine le plateau, les entites, le joueur et le bandeau d'infos */
void affichage_jeu(const Plateau *p, const Entites *e, int niveau, long temps_ms);

/* Affiche le classement des meilleurs scores et des meilleurs temps */
void affichage_meilleurs_scores(int largeur, int hauteur);

/* Affiche une boite de saisie pour recuperer le nom du joueur */
void affichage_saisir_nom(int largeur, int hauteur, char *nom, int taille_max);

void affichage_fermer(void);

#endif

