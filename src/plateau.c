#include <stdio.h>
#include "plateau.h"

/* Initialise le plateau et renvoie 1 si reussi, 0 si dimensions invalides */
int plateau_init(Plateau *p, int lignes, int colonnes) {
    int ok, l, c;

    p->lignes = 0;
    p->colonnes = 0;
    ok = 1;
    if (lignes < 3 || colonnes < 3
        || lignes > LIGNES_MAX || colonnes > COLONNES_MAX
        || lignes % 2 == 0 || colonnes % 2 == 0) {
        ok = 0;
    } else {
        p->lignes = lignes;
        p->colonnes = colonnes;
        for (l = 0; l < lignes; l++) {
            for (c = 0; c < colonnes; c++) {
                p->cases[l][c] = LIBRE;
            }
        }
    }
    return ok;
}

/* Verifie si une position est dans le plateau et renvoie 1 ou 0 */
int plateau_dans_limites(const Plateau *p, int l, int c) {
    return l >= 0 && l < p->lignes
        && c >= 0 && c < p->colonnes;
}

/* Renvoie le contenu d'une case ou MUR_SOLIDE si elle est hors limites. */
TypeCase plateau_get(const Plateau *p, int l, int c) {
    TypeCase res;

    if (!plateau_dans_limites(p, l, c)) {
        res = MUR_SOLIDE;
    } else {
        res = p->cases[l][c];
    }
    return res;
}

/* Modifie une case si elle est dans les limites du plateau. */
void plateau_set(Plateau *p, int l, int c, TypeCase t) {
    if (plateau_dans_limites(p, l, c)) {
        p->cases[l][c] = t;
    }
}

/* Place les murs solides sur les bords et aux positions des piliers. */
void plateau_poser_bordure_et_piliers(Plateau *p) {
    int l, c;

    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            if (l == 0 || l == p->lignes - 1
                || c == 0 || c == p->colonnes - 1
                || (l % 2 == 0 && c % 2 == 0)) {
                p->cases[l][c] = MUR_SOLIDE;
            } else {
                p->cases[l][c] = LIBRE;
            }
        }
    }
}

/* Compte les murs destructibles et renvoie leur nombre. */
int plateau_compter_destructibles(Plateau *p) {
    int total, l, c;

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

/* Affiche le plateau dans le terminal pour le debogage. */
void plateau_afficher_ascii(Plateau *p) {
    int l, c;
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