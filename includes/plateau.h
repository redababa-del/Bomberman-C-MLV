#ifndef PLATEAU_H
#define PLATEAU_H

#include "types.h"

#define LIGNES_MAX   21
#define COLONNES_MAX 31

#define LIBRE            0
#define MUR_SOLIDE       1
#define MUR_DESTRUCTIBLE 2

typedef int TypeCase;

typedef int Grille[LIGNES_MAX][COLONNES_MAX];

typedef struct {
    int ligne;
    int colonne;
} Position;

typedef struct {
    int lignes;
    int colonnes;
    Grille cases;
} Plateau;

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
