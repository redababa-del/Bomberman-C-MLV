#ifndef PLATEAU_H
#define PLATEAU_H

/**
 * @file plateau.h
 * @brief Structure du plateau de jeu (grille 2D) et accès sécurisé aux cases.
 */

/** Les trois types de cases possibles. */
typedef enum {
    LIBRE,             /**< Le joueur et les explosions passent. */
    MUR_SOLIDE,        /**< Bloque tout (bordure + piliers). */
    MUR_DESTRUCTIBLE   /**< Bloque, mais disparaît sous une explosion. */
} TypeCase;

/** Une position sur la grille. */
typedef struct {
    int ligne;
    int colonne;
} Position;

/** Le plateau : une grille stockée dans un seul tableau 1D. */
typedef struct {
    int lignes;
    int colonnes;
    TypeCase *cases;   /**< taille = lignes * colonnes, indice = l * colonnes + c */
} Plateau;

int      plateau_creer(Plateau *p, int lignes, int colonnes);
void     plateau_liberer(Plateau *p);
int      plateau_dans_limites(const Plateau *p, int l, int c);
TypeCase plateau_get(const Plateau *p, int l, int c);
void     plateau_set(Plateau *p, int l, int c, TypeCase t);
void     plateau_poser_bordure_et_piliers(Plateau *p);
int      plateau_compter_destructibles(const Plateau *p);
void     plateau_afficher_ascii(const Plateau *p);

#endif
