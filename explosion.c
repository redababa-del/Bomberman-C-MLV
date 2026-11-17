#include "explosion.h"
#include "temps.h"
#include "bonus.h"

/* Ajoute flamme en pos. Renvoie 1 si ajoutee, 0 si plein */
static int explosion_ajouter(Explosion explosions[], int ligne, int colonne){
    int i;

    for (i = 0; i < MAX_EXPLOSIONS; i++) {
        if (!explosions[i].actif) {
            explosions[i].ligne = ligne;
            explosions[i].colonne = colonne;
            explosions[i].instant_debut_ms = temps_maintenant_ms();
            explosions[i].actif = 1;
            return 1;
        }
    }
    return 0;
}

/* Propage les flammes depuis pos dans la direction (dligne,dcolonne), sur 'portee' cases au max, en s'arretant aux murs */
static void explosion_propager(Entites *e, Plateau *p, int ligne, int colonne, int portee, int dligne, int dcolonne){
    int k, l, c;
    TypeCase t;

    for (k = 1; k <= portee; k++) {
        l = ligne + k * dligne;
        c = colonne + k * dcolonne;
        if (l < 0 || l >= p->lignes || c < 0 || c >= p->colonnes)
            return;
        t = plateau_get(p, l, c);
        if (t == MUR_SOLIDE)
            return;
        explosion_ajouter(e->explosions, l, c);
        if (t == MUR_DESTRUCTIBLE) {
            plateau_set(p, l, c, LIBRE);
            bonus_tirer(e->bonus, l, c);
            return;
        }
    }
}

/* Met tt les explosions du tableau à l'etat inactif */
void explosions_init(Explosion explosions[]){
    int i;

    for (i = 0; i < MAX_EXPLOSIONS; i++)
        explosions[i].actif = 0;
}

/* Cree l'explosion d'une bombe : case centreale + 4 directions */
void explosion_declencher(Entites *e, Plateau *p, int ligne, int colonne, int portee){
    explosion_ajouter(e->explosions, ligne, colonne);
    explosion_propager(e, p, ligne, colonne, portee, -1, 0);
    explosion_propager(e, p, ligne, colonne, portee, 1, 0);
    explosion_propager(e, p, ligne, colonne, portee, 0, -1);
    explosion_propager(e, p, ligne, colonne, portee, 0, 1);
}

/* Desactive les explosions dont la duree d'affichage est ecoulee. */
void explosions_maj(Explosion explosions[]){
    int i;

    for (i = 0; i < MAX_EXPLOSIONS; i++) {
        if (explosions[i].actif
            && temps_ecoule_ms(explosions[i].instant_debut_ms) >= DUREE_EXPLOSION_MS)
            explosions[i].actif = 0;
    }
}

/* Renvoie 1 si y a une explosion active a la pos, 0 sinon */
int explosion_presente(const Explosion explosions[], int ligne, int colonne){
    int i;

    for (i = 0; i < MAX_EXPLOSIONS; i++) {
        if (explosions[i].actif && explosions[i].ligne == ligne
            && explosions[i].colonne == colonne)
            return 1;
    }
    return 0;
}

/* Ajoute 'duree_ms' à l'instant de début de chaque explosion active. */
void explosions_decaler(Explosion explosions[], long duree_ms){
    int i;

    for (i = 0; i < MAX_EXPLOSIONS; i++) {
        if (explosions[i].actif)
            explosions[i].instant_debut_ms += duree_ms;
    }
}