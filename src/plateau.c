#include <stdio.h>
#include "plateau.h"

/**
 * @brief Prepare un plateau de lignes x colonnes, toutes cases LIBRE.
 * @return 1 si OK, 0 si les dimensions sont invalides : il faut des
 *         nombres impairs, >= 3 et inferieurs aux tailles maximales.
 */
int plateau_init(Plateau *p, int lignes, int colonnes) {
    int ok;
    int l;
    int c;

    ok = 0;
    p->lignes = 0;
    p->colonnes = 0;

    if (lignes >= 3 && colonnes >= 3
        && lignes <= LIGNES_MAX && colonnes <= COLONNES_MAX
        && lignes % 2 == 1 && colonnes % 2 == 1) {
        p->lignes = lignes;
        p->colonnes = colonnes;
        for (l = 0; l < lignes; l++) {
            for (c = 0; c < colonnes; c++) {
                p->cases[l][c] = LIBRE;
            }
        }
        ok = 1;
    }
    return ok;
}

/* Renvoie 1 si (l, c) est une case du plateau, 0 sinon */
int plateau_dans_limites(const Plateau *p, int l, int c) {
    return l >= 0 && l < p->lignes && c >= 0 && c < p->colonnes;
}

/**
 * @brief Lit une case. Hors du plateau, on renvoie MUR_SOLIDE :
 *        les autres modules n'ont jamais a tester les bords eux-memes.
 */
TypeCase plateau_get(const Plateau *p, int l, int c) {
    TypeCase res;

    res = MUR_SOLIDE;
    if (plateau_dans_limites(p, l, c)) {
        res = p->cases[l][c];
    }
    return res;
}

/* Ecrit une case. Hors du plateau, on ne fait rien (pas de plantage) */
void plateau_set(Plateau *p, int l, int c, TypeCase t) {
    if (plateau_dans_limites(p, l, c)) {
        p->cases[l][c] = t;
    }
}

/**
 * @brief Pose le squelette : bordure et piliers en MUR_SOLIDE, le reste LIBRE.
 *        Un pilier est une case dont la ligne ET la colonne sont paires.
 */
void plateau_poser_bordure_et_piliers(Plateau *p) {
    int l;
    int c;
    int bord;
    int pilier;

    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            bord = (l == 0 || l == p->lignes - 1
                    || c == 0 || c == p->colonnes - 1);
            pilier = (l % 2 == 0 && c % 2 == 0);
            if (bord || pilier) {
                p->cases[l][c] = MUR_SOLIDE;
            } else {
                p->cases[l][c] = LIBRE;
            }
        }
    }
}

/* Compte les murs destructibles (condition de victoire : resultat = 0) */
int plateau_compter_destructibles(Plateau *p) {
    int total;
    int l;
    int c;

    total = 0;
    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            if (p->cases[l][c] == MUR_DESTRUCTIBLE) {
                total++;
            }
        }
    }
    return total;
}

/* Affiche le plateau dans le terminal (outil de debogage) */
void plateau_afficher_ascii(Plateau *p) {
    int l;
    int c;
    char car;

    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            if (p->cases[l][c] == MUR_SOLIDE) {
                car = '#';
            } else if (p->cases[l][c] == MUR_DESTRUCTIBLE) {
                car = '+';
            } else {
                car = '.';
            }
            printf("%c", car);
        }
        printf("\n");
    }
}