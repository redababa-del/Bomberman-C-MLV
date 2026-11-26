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

/* Renvoie 1 si la hitbox actuelle du joueur chevauche la case (l, c) */
static int hitbox_touche_case(double x, double y, int l, int c) {
    int c_min, c_max, l_min, l_max;

    c_min = (int)((x - DEMI_JOUEUR) / TAILLE_CASE);
    c_max = (int)((x + DEMI_JOUEUR) / TAILLE_CASE);
    l_min = (int)((y - DEMI_JOUEUR) / TAILLE_CASE);
    l_max = (int)((y + DEMI_JOUEUR) / TAILLE_CASE);

    return (l >= l_min && l <= l_max && c >= c_min && c <= c_max);
}

/* Renvoie 1 si la case (l, c) bloque le deplacement du joueur */
static int case_bloquante(const Entites *e, const Plateau *p, int l, int c) {
    TypeCase t;

    if (l < 0 || l >= p->lignes || c < 0 || c >= p->colonnes) {
        return 1;
    }
    t = plateau_get(p, l, c);
    if (t == MUR_SOLIDE || t == MUR_DESTRUCTIBLE) {
        return 1;
    }
    if (bombe_presente(e->bombes, l, c)) {
        /* Permet de quitter une bombe qu'on vient de poser sous ses pieds */
        if (hitbox_touche_case(e->joueur.x, e->joueur.y, l, c)) {
            return 0;
        }
        return 1;
    }
    return 0;
}

/* Renvoie 1 si le point en pixels (px, py) tombe dans une case bloquante */
static int point_bloquant(const Entites *e, const Plateau *p, double px, double py) {
    int l, c;

    if (px < 0.0 || py < 0.0) {
        return 1;
    }
    c = (int)(px / TAILLE_CASE);
    l = (int)(py / TAILLE_CASE);
    return case_bloquante(e, p, l, c);
}

/* Renvoie 1 si les 4 coins de la hitbox en (nx, ny) sont libres */
static int position_valide(const Entites *e, const Plateau *p, double nx, double ny) {
    if (point_bloquant(e, p, nx - DEMI_JOUEUR, ny - DEMI_JOUEUR)) {
        return 0;
    }
    if (point_bloquant(e, p, nx + DEMI_JOUEUR, ny - DEMI_JOUEUR)) {
        return 0;
    }
    if (point_bloquant(e, p, nx - DEMI_JOUEUR, ny + DEMI_JOUEUR)) {
        return 0;
    }
    if (point_bloquant(e, p, nx + DEMI_JOUEUR, ny + DEMI_JOUEUR)) {
        return 0;
    }
    return 1;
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
    if (t->haut) {
        return DIR_HAUT;
    }
    if (t->bas) {
        return DIR_BAS;
    }
    if (t->gauche) {
        return DIR_GAUCHE;
    }
    if (t->droite) {
        return DIR_DROITE;
    }
    return DIR_AUCUNE;
}

/* Renvoie 1 si le joueur peut entrer dans la case (ligne, colonne) */
int joueur_peut_aller(const Entites *e, const Plateau *p, int ligne, int colonne) {
    return !case_bloquante(e, p, ligne, colonne);
}

/* Deplace le joueur au pixel pres avec glissement dans les angles */
void joueur_maj(Entites *e, const Plateau *p) {
    Joueur *j;
    Direction dir;
    int dligne, dcolonne, pas, i;
    int gauche_bloque, droite_bloque, haut_bloque, bas_bloque;
    double sx, sy, nx, ny;

    j = &e->joueur;
    dir = joueur_direction_voulue(&e->touches);

    if (!j->vivant || dir == DIR_AUCUNE) {
        return;
    }

    j->direction = dir;
    delta_direction(dir, &dligne, &dcolonne);
    sx = (double)dcolonne;
    sy = (double)dligne;
    pas = (int)j->vitesse;

    for (i = 0; i < pas; i++) {
        nx = j->x + sx;
        ny = j->y + sy;

        if (position_valide(e, p, nx, ny)) {
            j->x = nx;
            j->y = ny;
        } else if (sy != 0.0) {
            /* Deplacement vertical bloque : glissement horizontal dans l'angle */
            gauche_bloque = point_bloquant(e, p, j->x - DEMI_JOUEUR, ny + sy * DEMI_JOUEUR);
            droite_bloque = point_bloquant(e, p, j->x + DEMI_JOUEUR, ny + sy * DEMI_JOUEUR);
            if (gauche_bloque && !droite_bloque && position_valide(e, p, j->x + 1.0, j->y)) {
                j->x += 1.0;
            } else if (droite_bloque && !gauche_bloque && position_valide(e, p, j->x - 1.0, j->y)) {
                j->x -= 1.0;
            } else {
                break;
            }
        } else if (sx != 0.0) {
            /* Deplacement horizontal bloque : glissement vertical dans l'angle */
            haut_bloque = point_bloquant(e, p, nx + sx * DEMI_JOUEUR, j->y - DEMI_JOUEUR);
            bas_bloque = point_bloquant(e, p, nx + sx * DEMI_JOUEUR, j->y + DEMI_JOUEUR);
            if (haut_bloque && !bas_bloque && position_valide(e, p, j->x, j->y + 1.0)) {
                j->y += 1.0;
            } else if (bas_bloque && !haut_bloque && position_valide(e, p, j->x, j->y - 1.0)) {
                j->y -= 1.0;
            } else {
                break;
            }
        }
    }

    /* Synchronisation de la case courante pour bombes, bonus et explosions */
    j->colonne = (int)(j->x / TAILLE_CASE);
    j->ligne = (int)(j->y / TAILLE_CASE);
}

/* Marque le joueur comme mort */
void joueur_tuer(Joueur *j) {
    j->vivant = 0;
}