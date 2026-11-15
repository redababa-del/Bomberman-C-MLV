<<<<<<< HEAD
#include <stdlib.h>
#include "bonus.h"

#define BOMBES_LIMITE   8
#define PORTEE_LIMITE   10
#define DELAI_PAS_MIN   80    /* ms : on ne descend pas en dessous */
#define DELAI_PAS_GAIN  30    /* ms retirees par bonus de vitesse */

/* Liste vide */
void bonus_init(ListeBonus *b) {
    b->nb = 0;
}

/**
 * @brief Appelee quand un mur destructible vient d'etre detruit en (l, c).
 *        Une chance sur 3 de creer un bonus de type aleatoire.
 * @return 1 si un bonus est apparu, 0 sinon.
 */
int bonus_tenter_apparition(ListeBonus *b, int l, int c) {
    int ok;

    ok = 0;
    if (b->nb < BONUS_MAX && rand() % 3 == 0) {
        b->liste[b->nb].ligne = l;
        b->liste[b->nb].colonne = c;
        b->liste[b->nb].type = rand() % 3;
        b->nb++;
        ok = 1;
    }
    return ok;
}

/**
 * @brief Si un bonus est en (l, c), le retire de la liste et renvoie son type.
 *        Suppression en O(1) : on recopie le dernier element dans le trou.
 * @return 1 si un bonus a ete ramasse, 0 sinon.
 */
int bonus_ramasser(ListeBonus *b, int l, int c, TypeBonus *type) {
    int i;
    int trouve;

    trouve = 0;
    i = 0;
    while (!trouve && i < b->nb) {
        if (b->liste[i].ligne == l && b->liste[i].colonne == c) {
            *type = b->liste[i].type;
            b->liste[i] = b->liste[b->nb - 1];
            b->nb--;
            trouve = 1;
        } else {
            i++;
        }
    }
    return trouve;
}

/**
 * @brief Applique l'effet via des pointeurs vers les statistiques du joueur :
 *        bonus.c ne depend pas de la structure Joueur (module de B).
 */
void bonus_appliquer(TypeBonus type, int *bombes_max, int *portee_max,
                     int *delai_pas_ms) {
    if (type == BONUS_BOMBE_PLUS) {
        if (*bombes_max < BOMBES_LIMITE) {
            (*bombes_max)++;
        }
    } else if (type == BONUS_PORTEE_PLUS) {
        if (*portee_max < PORTEE_LIMITE) {
            (*portee_max)++;
        }
    } else {
        *delai_pas_ms -= DELAI_PAS_GAIN;
        if (*delai_pas_ms < DELAI_PAS_MIN) {
            *delai_pas_ms = DELAI_PAS_MIN;
        }
    }
=======
#include <stdlib.h>  /* pour rand */

#include "bonus.h"


void bonus_init(Bonus bonus[]){
}

void bonus_tirer(Bonus bonus[], int ligne, int colonne){
}

TypeBonus bonus_a(const Bonus bonus[], int ligne, int colonne){
    return BONUS_AUCUN;
}

int bonus_ramasser(Entites *e){
>>>>>>> e25c69e70db39de1a4684db8c8036af306534f3d
}