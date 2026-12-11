```c
#include <stdlib.h>
#include "niveau.h"

#define NB_ESSAIS_MAX    100
#define PROBA_MIN         15
#define PROBA_MAX         30
#define PROBA_PAR_NIVEAU   5

/* Remplit le niveau 1 et trouve le depart du joueur. */
int remplir_niveau_fixe(Plateau *p, Position *depart) {
    char *niveau[NIVEAU_LIGNES] = {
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
    int depart_trouve;
    int l;
    int c;
    char car;

    depart_trouve = 0;
    for (l = 0; l < NIVEAU_LIGNES; l++) {
        for (c = 0; c < NIVEAU_COLONNES; c++) {
            car = niveau[l][c];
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

/* Verifie si une case peut etre visitee. */
int case_a_visiter(Plateau *p, int l, int c, int franchit, Grille visite) {
    int ok;
    TypeCase t;

    ok = 0;
    if (plateau_dans_limites(p, l, c)) {
        t = plateau_get(p, l, c);
        if (!visite[l][c]
            && (t == LIBRE || (t == MUR_DESTRUCTIBLE && franchit))) {
            ok = 1;
        }
    }
    return ok;
}

/* Explore les cases accessibles avec un parcours BFS. */
void bfs_atteignables(Plateau *p, Position depart, int franchit,
                      Grille visite) {
    Position file[LIGNES_MAX * COLONNES_MAX];
    int dl[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    int l;
    int c;
    int d;
    int tete;
    int queue;
    int nl;
    int nc;
    Position cur;

    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            visite[l][c] = 0;
        }
    }
    tete = 0;
    queue = 0;
    file[queue] = depart;
    queue++;
    visite[depart.ligne][depart.colonne] = 1;

    while (tete < queue) {
        cur = file[tete];
        tete++;
        for (d = 0; d < 4; d++) {
            nl = cur.ligne + dl[d];
            nc = cur.colonne + dc[d];
            if (case_a_visiter(p, nl, nc, franchit, visite)) {
                visite[nl][nc] = 1;
                file[queue].ligne = nl;
                file[queue].colonne = nc;
                queue++;
            }
        }
    }
}

/* Verifie si tous les murs destructibles sont accessibles. */
int murs_tous_atteints(Plateau *p, Grille visite) {
    int ok;
    int l;
    int c;

    ok = 1;
    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            if (plateau_get(p, l, c) == MUR_DESTRUCTIBLE && !visite[l][c]) {
                ok = 0;
            }
        }
    }
    return ok;
}

/* Verifie si le joueur dispose d'une case de fuite. */
int fuite_existe(Plateau *p, Position depart, Grille visite) {
    int fuite;
    int l;
    int c;

    fuite = 0;
    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            if (visite[l][c] && l != depart.ligne && c != depart.colonne) {
                fuite = 1;
            }
        }
    }
    return fuite;
}

/* Verifie si le niveau est jouable. */
int niveau_est_viable(Plateau *p, Position depart) {
    Grille visite;
    int viable;

    viable = 0;
    bfs_atteignables(p, depart, 1, visite);
    if (murs_tous_atteints(p, visite)) {
        bfs_atteignables(p, depart, 0, visite);
        if (fuite_existe(p, depart, visite)) {
            viable = 1;
        }
    }
    return viable;
}

/* Calcule la probabilite des murs selon le niveau. */
int probabilite_murs(int numero) {
    int proba;

    proba = PROBA_MIN + PROBA_PAR_NIVEAU * (numero - 2);
    if (proba < PROBA_MIN) {
        proba = PROBA_MIN;
    }
    if (proba > PROBA_MAX) {
        proba = PROBA_MAX;
    }
    return proba;
}

/* Verifie si une case appartient a la zone de depart. */
int dans_zone_depart(Position depart, int l, int c) {
    int ecart_l;
    int ecart_c;

    ecart_l = l - depart.ligne;
    if (ecart_l < 0) {
        ecart_l = -ecart_l;
    }
    ecart_c = c - depart.colonne;
    if (ecart_c < 0) {
        ecart_c = -ecart_c;
    }
    return ecart_l + ecart_c <= 1;
}

/* Place aleatoirement les murs destructibles. */
void placer_murs_aleatoires(Plateau *p, int proba, Position depart) {
    int l;
    int c;

    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            if (plateau_get(p, l, c) == LIBRE && !dans_zone_depart(depart, l, c)
                && rand() % 100 < proba) {
                plateau_set(p, l, c, MUR_DESTRUCTIBLE);
            }
        }
    }
}

/* Genere un niveau aleatoire jouable. */
int remplir_niveau_aleatoire(Plateau *p, int numero, Position depart) {
    int proba;
    int essai;
    int ok;

    proba = probabilite_murs(numero);
    ok = 0;
    essai = 0;
    while (!ok && essai < NB_ESSAIS_MAX) {
        plateau_poser_bordure_et_piliers(p);
        placer_murs_aleatoires(p, proba, depart);
        ok = niveau_est_viable(p, depart);
        essai++;
    }
    return ok;
}

/* Charge le niveau demande et definit le depart du joueur. */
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
            if (!ok) {
                ok = remplir_niveau_fixe(p, depart);
            }
        }
    }
    return ok;
}
```
