#include "bombe.h"
#include "temps.h"
#include "explosion.h"

/* Renvoie l'indice d'un emplacement libre du tableau, ou -1 s'il est plein */
static int bombe_emplacement_libre(const Bombe bombes[])
{
    int i;

    for (i = 0; i < MAX_BOMBES; i++) {
        if (!bombes[i].actif)
            return i;
    }
    return -1;
}

/* Met toutes les bombes du tableau à l'état inactif. */
void bombes_init(Bombe bombes[]){
    int i;

    for (i = 0; i < MAX_BOMBES; i++)
        bombes[i].actif = 0;
}

/* Renvoie 1 s'il y a une bombe active à la position donnée, 0 sinon */
int bombe_presente(const Bombe bombes[], int ligne, int colonne){
    int i;

    for (i = 0; i < MAX_BOMBES; i++) {
        if (bombes[i].actif && bombes[i].ligne == ligne
            && bombes[i].colonne == colonne)
            return 1;
    }
    return 0;
}

/* Renvoie le nombre de bombes actuellement actives */
int bombes_compter(const Bombe bombes[]){
    int i, n = 0;

    for (i = 0; i < MAX_BOMBES; i++) {
        if (bombes[i].actif)
            n++;
    }
    return n;
}

/* Pose une bombe sous le joueur. Renvoie 1 si elle est posee, 0 si refuse */
int bombe_poser(Entites *e, const Plateau *p){
    Joueur *j = &e->joueur;
    TypeCase t = plateau_get(p, j->ligne, j->colonne);
    int i;

    if (bombes_compter(e->bombes) >= j->bombes_max)
        return 0;
    if (t == MUR_SOLIDE || t == MUR_DESTRUCTIBLE)
        return 0;
    if (bombe_presente(e->bombes, j->ligne, j->colonne))
        return 0;
    i = bombe_emplacement_libre(e->bombes);
    if (i < 0)
        return 0;
    e->bombes[i].ligne = j->ligne;
    e->bombes[i].colonne = j->colonne;
    e->bombes[i].instant_pose_ms = temps_maintenant_ms();
    e->bombes[i].portee = j->portee;
    e->bombes[i].actif = 1;
    j->ligne_bombe = j->ligne;
    j->colonne_bombe = j->colonne;
    return 1;
}

/* Fait exploser les bombes dont le délai est ecoule. */
void bombes_maj(Entites *e, Plateau *p){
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

/* Ajoute 'duree_ms' à l'instant de pose de chaque bombe active. */
void bombes_decaler(Bombe bombes[], long duree_ms){
    int i;

    for (i = 0; i < MAX_BOMBES; i++) {
        if (bombes[i].actif)
            bombes[i].instant_pose_ms += duree_ms;
    }
}