#include "joueur.h"
#include "temps.h"
#include "bombe.h"

/* Traduit une direction en décalage de ligne et de colonne */
static void delta_direction(Direction d, int *dligne, int *dcolonne){
    *dligne = 0;
    *dcolonne = 0;
    if (d == DIR_HAUT)
        *dligne = -1;
    else if (d == DIR_BAS)
        *dligne = 1;
    else if (d == DIR_GAUCHE)
        *dcolonne = -1;
    else if (d == DIR_DROITE)
        *dcolonne = 1;
}

/* Initialise le joueur a la position donnee avec les valeurs par defaut */
void joueur_init(Joueur *j, int ligne, int colonne){
    j->ligne = ligne;
    j->colonne = colonne;
    j->direction = DIR_BAS;
    j->vivant = 1;
    j->portee = PORTEE_DEPART;
    j->bombes_max = BOMBES_DEPART;
    j->delai_pas_ms = DELAI_PAS_DEPART_MS;
    j->dernier_pas_ms = 0;
    j->ligne_bombe = -1;
    j->colonne_bombe = -1;
    j->score = 0;
}

/* Met toutes les touches à l'état relache */
void touches_init(Touches *t){
    t->haut = 0;
    t->bas = 0;
    t->gauche = 0;
    t->droite = 0;
}

/* Màj l'état des touches (flèches et ZQSD) d'apres un evennement */
void touches_maj(Touches *t, MLV_Keyboard_button touche, MLV_Button_state etat){
    int appuyee = (etat == MLV_PRESSED);

    if (touche == MLV_KEYBOARD_UP || touche == MLV_KEYBOARD_z)
        t->haut = appuyee;
    else if (touche == MLV_KEYBOARD_DOWN || touche == MLV_KEYBOARD_s)
        t->bas = appuyee;
    else if (touche == MLV_KEYBOARD_LEFT || touche == MLV_KEYBOARD_q)
        t->gauche = appuyee;
    else if (touche == MLV_KEYBOARD_RIGHT || touche == MLV_KEYBOARD_d)
        t->droite = appuyee;
}

/* Renvoie la direction voulue (priorité : haut, bas, gauche, droite). */
Direction joueur_direction_voulue(const Touches *t){
    if (t->haut)
        return DIR_HAUT;
    if (t->bas)
        return DIR_BAS;
    if (t->gauche)
        return DIR_GAUCHE;
    if (t->droite)
        return DIR_DROITE;
    return DIR_AUCUNE;
}

/* Renvoie 1 si le joueur peut entrer dans la case (ligne, colonne). */
int joueur_peut_aller(const Entites *e, const Plateau *p, int ligne, int colonne){
    TypeCase t;

    if (ligne < 0 || ligne >= p->lignes || colonne < 0 || colonne >= p->colonnes)
        return 0;
    t = plateau_get(p, ligne, colonne);
    if (t == MUR_SOLIDE || t == MUR_DESTRUCTIBLE)
        return 0;
    return !bombe_presente(e->bombes, ligne, colonne);
}

/* Déplace le joueur d'une case si le délai est écoulé et la case libre. */
void joueur_maj(Entites *e, const Plateau *p){
    Joueur *j = &e->joueur;
    Direction dir = joueur_direction_voulue(&e->touches);
    int dligne, dcolonne;

    if (!j->vivant || dir == DIR_AUCUNE)
        return;
    j->direction = dir;
    if (temps_ecoule_ms(j->dernier_pas_ms) < j->delai_pas_ms)
        return;
    delta_direction(dir, &dligne, &dcolonne);
    if (joueur_peut_aller(e, p, j->ligne + dligne, j->colonne + dcolonne)) {
        j->ligne += dligne;
        j->colonne += dcolonne;
        j->dernier_pas_ms = temps_maintenant_ms();
    }
}

/* Marque le joueur comme mort */
void joueur_tuer(Joueur *j)
{
    j->vivant = 0;
}