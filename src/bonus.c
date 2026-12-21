#include <stdlib.h>
#include "bonus.h"

void bonus_init(Bonus bonus[]) {
    int i;

    for (i = 0; i < MAX_BONUS; i++) {
        bonus[i].actif = 0;
    }
}

static void appliquer_bonus(Joueur *j, TypeBonus type) {
    if (type == BONUS_BOMBE && j->bombes_max < BOMBES_MAX) {
        j->bombes_max++;
    } else if (type == BONUS_FLAMME && j->portee < PORTEE_MAX) {
        j->portee++;
    } else if (type == BONUS_PATINS) {
        j->vitesse += GAIN_VITESSE_PATINS;
        if (j->vitesse > VITESSE_MAX) {
            j->vitesse = VITESSE_MAX;
        }
    }
}

void bonus_tirer(Bonus bonus[], int ligne, int colonne) {
    int i, place;

    if (rand() % PROBA_BONUS == 0) {
        place = 0;
        i = 0;
        while (i < MAX_BONUS && !place) {
            if (!bonus[i].actif) {
                bonus[i].ligne = ligne;
                bonus[i].colonne = colonne;
                bonus[i].type = (TypeBonus)(BONUS_BOMBE + rand() % 3);
                bonus[i].actif = 1;
                place = 1;
            }
            i++;
        }
    }
}

TypeBonus bonus_a(const Bonus bonus[], int ligne, int colonne) {
    int i, trouve;
    TypeBonus res;

    res = BONUS_AUCUN;
    trouve = 0;
    i = 0;
    while (i < MAX_BONUS && !trouve) {
        if (bonus[i].actif && bonus[i].ligne == ligne
            && bonus[i].colonne == colonne) {
            res = bonus[i].type;
            trouve = 1;
        }
        i++;
    }
    return res;
}

int bonus_ramasser(Entites *e) {
    int i, ramasse;

    ramasse = 0;
    i = 0;
    while (i < MAX_BONUS && !ramasse) {
        if (e->bonus[i].actif && e->bonus[i].ligne == e->joueur.ligne
            && e->bonus[i].colonne == e->joueur.colonne) {
            appliquer_bonus(&e->joueur, e->bonus[i].type);
            e->bonus[i].actif = 0;
            ramasse = 1;
        }
        i++;
    }
    return ramasse;
}