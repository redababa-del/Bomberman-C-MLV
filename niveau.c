#include <stdlib.h>
#include "niveau.h"

#define NB_ESSAIS_MAX    100  /* regenerations maximales avant abandon */
#define PROBA_MIN         15  /* % de murs destructibles au niveau 2 */
#define PROBA_MAX         30  /* plafond */
#define PROBA_PAR_NIVEAU   5  /* +5 % par niveau supplementaire */

/* ---------- Niveau 1 ---------- */

/**
 * @brief Remplit le plateau avec le niveau 1, ecrit a la main :
 *        '#' solide, '+' destructible, '.' libre, 'S' depart du joueur.
 * @return 1 si un 'S' (depart) a ete trouve, 0 sinon.
 */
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

/* ---------- Viabilite (parcours en largeur) ---------- */

/**
 * @brief Dit si le parcours doit entrer dans la case (l, c) : elle est dans
 *        le plateau, pas encore visitee, libre (ou destructible si autorise).
 */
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

/**
 * @brief Parcours en largeur (BFS) depuis `depart`.
 * @param franchit 1 : les murs destructibles sont traversables (on pourra
 *                 les detruire) ; 0 : ils bloquent.
 * @param visite   grille remplie par la fonction : 1 = case atteinte.
 */
void bfs_atteignables(Plateau *p, Position depart, int franchit,
                      Grille visite) {
    Position file[LIGNES_MAX * COLONNES_MAX];   /* file d'attente */
    int dl[4] = {-1, 1, 0, 0};                  /* haut, bas, gauche, droite */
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

/* Renvoie 1 si tous les murs destructibles ont ete atteints par le parcours */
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

/**
 * @brief Renvoie 1 s'il existe une case atteinte hors de la ligne et de la
 *        colonne du depart : le joueur peut y fuir apres avoir pose sa bombe.
 */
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

/**
 * @brief Un niveau est viable si :
 *  1. chaque mur destructible est atteignable (BFS qui traverse les
 *     destructibles) ;
 *  2. le joueur peut poser une bombe au depart ET s'echapper : une case est
 *     atteignable SANS casser de mur, hors de la ligne/colonne de la bombe.
 */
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

/* ---------- Generation aleatoire ---------- */

/* Pourcentage de murs destructibles : 40 % au niveau 2, +5 % par niveau,
   plafonne a 60 % */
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

/* 1 si (l, c) est la case de depart ou l'une de ses 4 voisines */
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

/* Place des murs destructibles au hasard sur les cases libres,
   sauf dans la zone de depart */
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

/**
 * @brief Genere un niveau aleatoire viable : on recommence tant que le test
 *        de viabilite echoue, avec NB_ESSAIS_MAX essais au plus.
 * @return 1 si un niveau viable a ete trouve, 0 sinon.
 */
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

/* ---------- Point d'entree du module ---------- */

/**
 * @brief Prepare le plateau et le remplit pour le niveau demande.
 * @param numero 1 = niveau fixe, >= 2 = aleatoire (repli sur le niveau fixe
 *               si la generation echoue).
 * @param depart recoit la position de depart du joueur.
 * @return 1 si OK, 0 sinon.
 */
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

