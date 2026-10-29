#include <stdio.h>
#include <stdlib.h>
#include "plateau.h"

int plateau_creer(Plateau *p, int lignes, int colonnes) {
    if (lignes <= 0 || colonnes <= 0) return 0;
    p->lignes = lignes;
    p->colonnes = colonnes;
    p->cases = malloc(lignes * colonnes * sizeof(TypeCase));
    if (!p->cases) return 0;

    /* Initialisation par défaut à LIBRE */
    for (int i = 0; i < lignes * colonnes; i++) {
        p->cases[i] = LIBRE;
    }
    return 1;
}

void plateau_liberer(Plateau *p) {
    if (p && p->cases) {
        free(p->cases);
        p->cases = NULL;
    }
}

int plateau_dans_limites(const Plateau *p, int l, int c) {
    return (l >= 0 && l < p->lignes && c >= 0 && c < p->colonnes);
}

TypeCase plateau_get(const Plateau *p, int l, int c) {
    if (!plateau_dans_limites(p, l, c)) return MUR_SOLIDE;
    return p->cases[l * p->colonnes + c];
}

void plateau_set(Plateau *p, int l, int c, TypeCase t) {
    if (plateau_dans_limites(p, l, c)) {
        p->cases[l * p->colonnes + c] = t;
    }
}

void plateau_poser_bordure_et_piliers(Plateau *p) {
    for (int l = 0; l < p->lignes; l++) {
        for (int c = 0; c < p->colonnes; c++) {
            /* Bordures du plateau */
            if (l == 0 || l == p->lignes - 1 || c == 0 || c == p->colonnes - 1) {
                plateau_set(p, l, c, MUR_SOLIDE);
            }
            /* Piliers intérieurs (coordonnées paires) */
            else if (l % 2 == 0 && c % 2 == 0) {
                plateau_set(p, l, c, MUR_SOLIDE);
            }
        }
    }
}

int plateau_compter_destructibles(const Plateau *p) {
    int total = 0;
    for (int i = 0; i < p->lignes * p->colonnes; i++) {
        if (p->cases[i] == MUR_DESTRUCTIBLE) total++;
    }
    return total;
}

void plateau_afficher_ascii(const Plateau *p) {
    for (int l = 0; l < p->lignes; l++) {
        for (int c = 0; c < p->colonnes; c++) {
            TypeCase t = plateau_get(p, l, c);
            if (t == MUR_SOLIDE) printf("# ");
            else if (t == MUR_DESTRUCTIBLE) printf("+ ");
            else printf(". ");
        }
        printf("\n");
    }
}