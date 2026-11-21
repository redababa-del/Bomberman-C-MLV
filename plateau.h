#ifndef PLATEAU_H
#define PLATEAU_H

/**
 * @file plateau.h
 * @brief Plateau de jeu : grille de taille maximale fixee par #define,
 *        avec les dimensions effectives dans la structure.
 */

/* Tailles maximales (dimensions effectives <= a ces valeurs) */
#define LIGNES_MAX   21
#define COLONNES_MAX 31

/* Les trois types de cases */
#define LIBRE            0   /* le joueur et les explosions passent */
#define MUR_SOLIDE       1   /* bloque tout (bordure + piliers) */
#define MUR_DESTRUCTIBLE 2   /* bloque, mais disparait sous une explosion */

typedef int TypeCase;

/* Un tableau a 2 dimensions de taille maximale */
typedef int Grille[LIGNES_MAX][COLONNES_MAX];

/* Une position sur la grille */
typedef struct {
    int ligne;
    int colonne;
} Position;

/* Le plateau : la grille + le nombre de lignes et de colonnes utilisees */
typedef struct {
    int lignes;
    int colonnes;
    Grille cases;
} Plateau;

int      plateau_init(Plateau *p, int lignes, int colonnes);
int      plateau_dans_limites(const Plateau *p, int l, int c);
TypeCase plateau_get(const Plateau *p, int l, int c);
void     plateau_set(Plateau *p, int l, int c, TypeCase t);
void     plateau_poser_bordure_et_piliers(Plateau *p);
int      plateau_compter_destructibles(Plateau *p);
void     plateau_afficher_ascii(Plateau *p);

#endif
