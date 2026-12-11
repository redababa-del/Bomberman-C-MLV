#ifndef PLATEAU_H
#define PLATEAU_H

#include "types.h"

/* Initialise le plateau. */
int plateau_init(Plateau *p, int lignes, int colonnes);

/* Verifie les limites du plateau. */
int plateau_dans_limites(const Plateau *p, int l, int c);

/* Recupere une case. */
TypeCase plateau_get(const Plateau *p, int l, int c);

/* Modifie une case. */
void plateau_set(Plateau *p, int l, int c, TypeCase t);

/* Place les bordures et les piliers. */
void plateau_poser_bordure_et_piliers(Plateau *p);

/* Compte les murs destructibles. */
int plateau_compter_destructibles(Plateau *p);

/* Affiche le plateau en ASCII. */
void plateau_afficher_ascii(Plateau *p);

#endif
