#include "explosion.h"
#include "temps.h"
#include "bonus.h"
#include "score.h"

static int explosion_ajouter(Explosion explosions[], int ligne, int colonne) {
    int i, ajoutee;

    ajoutee = 0;
    i = 0;
    while (i < MAX_EXPLOSIONS && !ajoutee) {
        if (!explosions[i].actif) {
            explosions[i].ligne = ligne;
            explosions[i].colonne = colonne;
            explosions[i].instant_debut_ms = temps_maintenant_ms();
            explosions[i].actif = 1;
            ajoutee = 1;
        }
        i++;
    }
    return ajoutee;
}

static void explosion_propager(Entites *e, Plateau *p, int ligne, int colonne,
                               int portee, int dligne, int dcolonne) {
    int k, l, c, stop;
    TypeCase t;

    stop = 0;
    k = 1;
    while (k <= portee && !stop) {
        l = ligne + k * dligne;
        c = colonne + k * dcolonne;
        if (!plateau_dans_limites(p, l, c)) {
            stop = 1;
        } else {
            t = plateau_get(p, l, c);
            if (t == MUR_SOLIDE) {
                stop = 1;
            } else {
                explosion_ajouter(e->explosions, l, c);
                if (t == MUR_DESTRUCTIBLE) {
                    plateau_set(p, l, c, LIBRE);
                    score_mur_detruit(&e->joueur.score);
                    bonus_tirer(e->bonus, l, c);
                    stop = 1;
                }
            }
        }
        k++;
    }
}

void explosions_init(Explosion explosions[]) {
    int i;

    for (i = 0; i < MAX_EXPLOSIONS; i++) {
        explosions[i].actif = 0;
    }
}

void explosion_declencher(Entites *e, Plateau *p, int ligne, int colonne, int portee) {
    explosion_ajouter(e->explosions, ligne, colonne);
    explosion_propager(e, p, ligne, colonne, portee, -1, 0);
    explosion_propager(e, p, ligne, colonne, portee, 1, 0);
    explosion_propager(e, p, ligne, colonne, portee, 0, -1);
    explosion_propager(e, p, ligne, colonne, portee, 0, 1);
}

void explosions_maj(Explosion explosions[]) {
    int i;

    for (i = 0; i < MAX_EXPLOSIONS; i++) {
        if (explosions[i].actif
            && temps_ecoule_ms(explosions[i].instant_debut_ms) >= DUREE_EXPLOSION_MS) {
            explosions[i].actif = 0;
        }
    }
}

int explosion_presente(const Explosion explosions[], int ligne, int colonne) {
    int i, present;

    present = 0;
    i = 0;
    while (i < MAX_EXPLOSIONS && !present) {
        if (explosions[i].actif && explosions[i].ligne == ligne
            && explosions[i].colonne == colonne) {
            present = 1;
        }
        i++;
    }
    return present;
}

void explosions_decaler(Explosion explosions[], long duree_ms) {
    int i;

    for (i = 0; i < MAX_EXPLOSIONS; i++) {
        if (explosions[i].actif) {
            explosions[i].instant_debut_ms += duree_ms;
        }
    }
}