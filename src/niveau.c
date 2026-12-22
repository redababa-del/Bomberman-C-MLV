#include <stdlib.h>
#include "niveau.h"

#define NB_ESSAIS_MAX      50
#define PROBA_MIN          15
#define PROBA_MAX          35
#define PROBA_PAR_NIVEAU    5
#define MURS_DESTR_MIN      3


/* Remplit le niveau 1 fixe et definit la position de depart du joueur. */
static int remplir_niveau_fixe(Plateau *p, Position *depart) {
    char *grille_fixe[NIVEAU_LIGNES] = {
        "#############",
        "#S..+.+.....#",
        "#.#.#.#+#.#.#",
        "#+.+.+.+.+.+#",
        "#.#.#+#.#.#.#",
        "#+.+.+.+...+#",
        "#.#+#.#+#.#.#",
        "#+.+.+.+.+.+#",
        "#.#.#.#+#.#.#",
        "#.....+.+...#",
        "#############"
    };
    int l, c, car, depart_trouve;

    depart_trouve = 0;
    for (l = 0; l < NIVEAU_LIGNES; l++) {
        for (c = 0; c < NIVEAU_COLONNES; c++) {
            car = grille_fixe[l][c];
            if (car == '#') {
                plateau_set(p, l, c, MUR_SOLIDE);
            } else if (car == '+') {
                plateau_set(p, l, c, MUR_DESTRUCTIBLE);
            } else {
                plateau_set(p, l, c, LIBRE);
                if (car == 'S') {
                    depart->ligne = l;
                    depart->colonne = c;
                    depart_trouve = 1;
                }
            }
        }
    }
    return depart_trouve;
}

/* Verifie si le niveau est viable : depart libre, case de fuite adjacente
 * et au moins MURS_DESTR_MIN murs destructibles presents. */
int niveau_est_viable(Plateau *p, Position depart) {
    int viable, nb_murs, voisins_libres;

    viable = 0;
    if (plateau_get(p, depart.ligne, depart.colonne) == LIBRE) {
        voisins_libres = 0;
        if (plateau_get(p, depart.ligne - 1, depart.colonne) == LIBRE) {
            voisins_libres++;
        }
        if (plateau_get(p, depart.ligne + 1, depart.colonne) == LIBRE) {
            voisins_libres++;
        }
        if (plateau_get(p, depart.ligne, depart.colonne - 1) == LIBRE) {
            voisins_libres++;
        }
        if (plateau_get(p, depart.ligne, depart.colonne + 1) == LIBRE) {
            voisins_libres++;
        }
        nb_murs = plateau_compter_destructibles(p);
        if (voisins_libres >= 1 && nb_murs >= MURS_DESTR_MIN) {
            viable = 1;
        }
    }
    return viable;
}

/* Genere un niveau aleatoire respectant la zone de depart et la densite
 * de murs adaptee au numero du niveau. */
static int remplir_niveau_aleatoire(Plateau *p, int numero, Position depart) {
    int proba, essai, ok, l, c;
    int ecart_l, ecart_c;

    proba = PROBA_MIN + PROBA_PAR_NIVEAU * (numero - 2);
    if (proba < PROBA_MIN) {
        proba = PROBA_MIN;
    }
    if (proba > PROBA_MAX) {
        proba = PROBA_MAX;
    }

    ok = 0;
    essai = 0;
    while (!ok && essai < NB_ESSAIS_MAX) {
        plateau_poser_bordure_et_piliers(p);
        for (l = 0; l < p->lignes; l++) {
            for (c = 0; c < p->colonnes; c++) {
                ecart_l = l - depart.ligne;
                if (ecart_l < 0) {
                    ecart_l = -ecart_l;
                }
                ecart_c = c - depart.colonne;
                if (ecart_c < 0) {
                    ecart_c = -ecart_c;
                }
                /* On laisse libre la case de depart et ses 4 voisins directs */
                if (plateau_get(p, l, c) == LIBRE
                    && (ecart_l + ecart_c > 1)
                    && (rand() % 100 < proba)) {
                    plateau_set(p, l, c, MUR_DESTRUCTIBLE);
                }
            }
        }
        ok = niveau_est_viable(p, depart);
        essai++;
    }
    return ok;
}

/* Charge le niveau demande (1 = fixe, >= 2 = aleatoire) et place le depart. */
int niveau_charger(Plateau *p, int numero, Position *depart) {
    int ok;

    ok = plateau_init(p, NIVEAU_LIGNES, NIVEAU_COLONNES);
    if (ok) {
        depart->ligne = 1;
        depart->colonne = 1;
        if (numero <= 1) {
            ok = remplir_niveau_fixe(p, depart);
        } else {
            ok = remplir_niveau_aleatoire(p, numero, *depart);
        }
    }
    return ok;
}