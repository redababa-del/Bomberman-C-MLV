#include "joueur.h"
#include "bombe.h"

/* Traduit une direction en decalage de ligne et de colonne */
static void delta_direction(Direction d, int *dligne, int *dcolonne) {
    *dligne = 0;
    *dcolonne = 0;
    if (d == DIR_HAUT) {
        *dligne = -1;
    } else if (d == DIR_BAS) {
        *dligne = 1;
    } else if (d == DIR_GAUCHE) {
        *dcolonne = -1;
    } else if (d == DIR_DROITE) {
        *dcolonne = 1;
    }
}

/* Renvoie 1 si la hitbox actuelle du joueur chevauche la case (l, c), 0 sinon */
static int hitbox_touche_case(double x, double y, int l, int c) {
    int c_min;
    int c_max;
    int l_min;
    int l_max;

    c_min = (int)((x - DEMI_JOUEUR) / TAILLE_CASE);
    c_max = (int)((x + DEMI_JOUEUR) / TAILLE_CASE);
    l_min = (int)((y - DEMI_JOUEUR) / TAILLE_CASE);
    l_max = (int)((y + DEMI_JOUEUR) / TAILLE_CASE);

    return (l >= l_min && l <= l_max && c >= c_min && c <= c_max);
}

/* Renvoie 1 si la case (l, c) bloque le deplacement du joueur, 0 sinon */
static int case_bloquante(const Entites *e, const Plateau *p, int l, int c) {
    int bloque;
    TypeCase t;

    bloque = 0;
    if (l < 0 || l >= p->lignes || c < 0 || c >= p->colonnes) {
        bloque = 1;
    } else {
        t = plateau_get(p, l, c);
        if (t == MUR_SOLIDE || t == MUR_DESTRUCTIBLE) {
            bloque = 1;
        } else if (bombe_presente(e->bombes, l, c)) {
            if (!hitbox_touche_case(e->joueur.x, e->joueur.y, l, c)) {
                bloque = 1;
            }
        }
    }
    return bloque;
}

/* Renvoie 1 si le point en pixels (px, py) tombe dans une case bloquante, 0 sinon */
static int point_bloquant(const Entites *e, const Plateau *p, double px, double py) {
    int bloque;
    int l;
    int c;

    bloque = 1;
    if (px >= 0.0 && py >= 0.0) {
        c = (int)(px / TAILLE_CASE);
        l = (int)(py / TAILLE_CASE);
        bloque = case_bloquante(e, p, l, c);
    }
    return bloque;
}

/* Renvoie 1 si les 4 coins de la hitbox en (nx, ny) sont libres, 0 sinon */
static int position_valide(const Entites *e, const Plateau *p, double nx, double ny) {
    int valide;

    valide = 1;
    if (point_bloquant(e, p, nx - DEMI_JOUEUR, ny - DEMI_JOUEUR)
        || point_bloquant(e, p, nx + DEMI_JOUEUR, ny - DEMI_JOUEUR)
        || point_bloquant(e, p, nx - DEMI_JOUEUR, ny + DEMI_JOUEUR)
        || point_bloquant(e, p, nx + DEMI_JOUEUR, ny + DEMI_JOUEUR)) {
        valide = 0;
    }
    return valide;
}

/* Initialise le joueur au centre de la case donnee */
void joueur_init(Joueur *j, int ligne, int colonne) {
    j->ligne = ligne;
    j->colonne = colonne;
    j->x = colonne * TAILLE_CASE + TAILLE_CASE / 2.0;
    j->y = ligne * TAILLE_CASE + TAILLE_CASE / 2.0;
    j->vitesse = VITESSE_DEPART;
    j->direction = DIR_BAS;
    j->vivant = 1;
    j->portee = PORTEE_DEPART;
    j->bombes_max = BOMBES_DEPART;
    j->ligne_bombe = -1;
    j->colonne_bombe = -1;
    j->score = 0;
}

/* Met toutes les touches a l'etat relache */
void touches_init(Touches *t) {
    t->haut = 0;
    t->bas = 0;
    t->gauche = 0;
    t->droite = 0;
}

/* Met a jour l'etat des touches (fleches et ZQSD) d'apres un evenement */
void touches_maj(Touches *t, MLV_Keyboard_button touche, MLV_Button_state etat) {
    int appuyee;

    appuyee = (etat == MLV_PRESSED);
    if (touche == MLV_KEYBOARD_UP || touche == MLV_KEYBOARD_z) {
        t->haut = appuyee;
    } else if (touche == MLV_KEYBOARD_DOWN || touche == MLV_KEYBOARD_s) {
        t->bas = appuyee;
    } else if (touche == MLV_KEYBOARD_LEFT || touche == MLV_KEYBOARD_q) {
        t->gauche = appuyee;
    } else if (touche == MLV_KEYBOARD_RIGHT || touche == MLV_KEYBOARD_d) {
        t->droite = appuyee;
    }
}

/* Renvoie la direction voulue (priorite : haut, bas, gauche, droite) */
Direction joueur_direction_voulue(const Touches *t) {
    Direction dir;

    dir = DIR_AUCUNE;
    if (t->haut) {
        dir = DIR_HAUT;
    } else if (t->bas) {
        dir = DIR_BAS;
    } else if (t->gauche) {
        dir = DIR_GAUCHE;
    } else if (t->droite) {
        dir = DIR_DROITE;
    }
    return dir;
}

/* Renvoie 1 si le joueur peut entrer dans la case (ligne, colonne), 0 sinon */
int joueur_peut_aller(const Entites *e, const Plateau *p, int ligne, int colonne) {
    return !case_bloquante(e, p, ligne, colonne);
}

/* Deplace le joueur au pixel pres avec glissement dans les angles */
void joueur_maj(Entites *e, const Plateau *p) {
    Joueur *j;
    Direction dir;
    int dligne;
    int dcolonne;
    int pas;
    int i;
    int continuer;
    int gauche_bloque;
    int droite_bloque;
    int haut_bloque;
    int bas_bloque;
    double sx;
    double sy;
    double nx;
    double ny;

    j = &e->joueur;
    dir = joueur_direction_voulue(&e->touches);

    if (j->vivant && dir != DIR_AUCUNE) {
        j->direction = dir;
        delta_direction(dir, &dligne, &dcolonne);
        sx = (double)dcolonne;
        sy = (double)dligne;
        pas = (int)j->vitesse;
        continuer = 1;
        i = 0;

        while (i < pas && continuer) {
            nx = j->x + sx;
            ny = j->y + sy;

            if (position_valide(e, p, nx, ny)) {
                j->x = nx;
                j->y = ny;
            } else if (sy != 0.0) {
                gauche_bloque = point_bloquant(e, p, j->x - DEMI_JOUEUR, ny + sy * DEMI_JOUEUR);
                droite_bloque = point_bloquant(e, p, j->x + DEMI_JOUEUR, ny + sy * DEMI_JOUEUR);
                if (gauche_bloque && !droite_bloque && position_valide(e, p, j->x + 1.0, j->y)) {
                    j->x += 1.0;
                } else if (droite_bloque && !gauche_bloque && position_valide(e, p, j->x - 1.0, j->y)) {
                    j->x -= 1.0;
                } else {
                    continuer = 0;
                }
            } else if (sx != 0.0) {
                haut_bloque = point_bloquant(e, p, nx + sx * DEMI_JOUEUR, j->y - DEMI_JOUEUR);
                bas_bloque = point_bloquant(e, p, nx + sx * DEMI_JOUEUR, j->y + DEMI_JOUEUR);
                if (haut_bloque && !bas_bloque && position_valide(e, p, j->x, j->y + 1.0)) {
                    j->y += 1.0;
                } else if (bas_bloque && !haut_bloque && position_valide(e, p, j->x, j->y - 1.0)) {
                    j->y -= 1.0;
                } else {
                    continuer = 0;
                }
            } else {
                continuer = 0;
            }
            i++;
        }

        j->colonne = (int)(j->x / TAILLE_CASE);
        j->ligne = (int)(j->y / TAILLE_CASE);
    }
}

/* Marque le joueur comme mort */
void joueur_tuer(Joueur *j) {
    j->vivant = 0;
}