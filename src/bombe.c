#include "bombe.h"
#include "temps.h"
#include "explosion.h"

static int bombe_emplacement_libre(const Bombe bombes[]) {
    int i, idx, trouve;

    idx = -1;
    trouve = 0;
    i = 0;
    while (i < MAX_BOMBES && !trouve) {
        if (!bombes[i].actif) {
            idx = i;
            trouve = 1;
        }
        i++;
    }
    return idx;
}

void bombes_init(Bombe bombes[]) {
    int i;

    for (i = 0; i < MAX_BOMBES; i++) {
        bombes[i].actif = 0;
    }
}

int bombe_presente(const Bombe bombes[], int ligne, int colonne) {
    int i, present;

    present = 0;
    i = 0;
    while (i < MAX_BOMBES && !present) {
        if (bombes[i].actif && bombes[i].ligne == ligne
            && bombes[i].colonne == colonne) {
            present = 1;
        }
        i++;
    }
    return present;
}

int bombes_compter(const Bombe bombes[]) {
    int i, n;

    n = 0;
    for (i = 0; i < MAX_BOMBES; i++) {
        if (bombes[i].actif) {
            n++;
        }
    }
    return n;
}

int bombe_poser(Entites *e, const Plateau *p) {
    Joueur *j;
    TypeCase t;
    int i, ok;

    j = &e->joueur;
    t = plateau_get(p, j->ligne, j->colonne);
    ok = 0;
    if (bombes_compter(e->bombes) < j->bombes_max
        && t != MUR_SOLIDE && t != MUR_DESTRUCTIBLE
        && !bombe_presente(e->bombes, j->ligne, j->colonne)) {
        i = bombe_emplacement_libre(e->bombes);
        if (i >= 0) {
            e->bombes[i].ligne = j->ligne;
            e->bombes[i].colonne = j->colonne;
            e->bombes[i].instant_pose_ms = temps_maintenant_ms();
            e->bombes[i].portee = j->portee;
            e->bombes[i].actif = 1;
            j->ligne_bombe = j->ligne;
            j->colonne_bombe = j->colonne;
            ok = 1;
        }
    }
    return ok;
}

void bombes_maj(Entites *e, Plateau *p) {
    int i;

    for (i = 0; i < MAX_BOMBES; i++) {
        if (e->bombes[i].actif
            && temps_ecoule_ms(e->bombes[i].instant_pose_ms) >= DELAI_BOMBE_MS) {
            e->bombes[i].actif = 0;
            explosion_declencher(e, p, e->bombes[i].ligne,
                                 e->bombes[i].colonne, e->bombes[i].portee);
        }
    }
}

void bombes_decaler(Bombe bombes[], long duree_ms) {
    int i;

    for (i = 0; i < MAX_BOMBES; i++) {
        if (bombes[i].actif) {
            bombes[i].instant_pose_ms += duree_ms;
        }
    }
}