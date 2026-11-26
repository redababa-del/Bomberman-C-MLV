#include <stdio.h>
#include <stdlib.h>
#include <MLV/MLV_all.h>

#include "affichage.h"
#include "bombe.h"
#include "explosion.h"
#include "bonus.h"
#include "score.h"

static void dessiner_sol_3d(const Plateau *p, int l, int c, int x, int y) {
    MLV_Color couleur_sol;

    if ((l + c) % 2 == 0) {
        couleur_sol = MLV_rgba(52, 172, 82, 255);
    } else {
        couleur_sol = MLV_rgba(40, 148, 68, 255);
    }

    MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, couleur_sol);
    MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(0, 0, 0, 25));

    /* Ombre portee projetee par un mur ou une caisse juste au-dessus */
    if (plateau_get(p, l - 1, c) != LIBRE) {
        MLV_draw_filled_rectangle(x, y, TAILLE_CASE, 14, MLV_rgba(0, 0, 0, 75));
        MLV_draw_filled_rectangle(x, y + 14, TAILLE_CASE, 6, MLV_rgba(0, 0, 0, 35));
    }

    /* Legere ombre portee sur la gauche */
    if (plateau_get(p, l, c - 1) != LIBRE) {
        MLV_draw_filled_rectangle(x, y, 8, TAILLE_CASE, MLV_rgba(0, 0, 0, 40));
    }
}

static void dessiner_mur_solide_3d(int x, int y) {
    int h_face;
    int h_haut;

    h_face = TAILLE_CASE / 4;
    h_haut = TAILLE_CASE - h_face;

    /* Face superieure (toit du bloc) */
    MLV_draw_filled_rectangle(x, y, TAILLE_CASE, h_haut, MLV_rgba(120, 130, 150, 255));
    MLV_draw_filled_rectangle(x, y, TAILLE_CASE, 4, MLV_rgba(170, 182, 204, 255));
    MLV_draw_filled_rectangle(x, y, 4, h_haut, MLV_rgba(155, 168, 190, 255));
    MLV_draw_filled_rectangle(x + TAILLE_CASE - 4, y, 4, h_haut, MLV_rgba(88, 96, 114, 255));
    MLV_draw_filled_rectangle(x, y + h_haut - 3, TAILLE_CASE, 3, MLV_rgba(82, 90, 108, 255));
    MLV_draw_rectangle(x + 10, y + 10, TAILLE_CASE - 20, h_haut - 20, MLV_rgba(95, 104, 122, 255));

    /* Face avant verticale */
    MLV_draw_filled_rectangle(x, y + h_haut, TAILLE_CASE, h_face, MLV_rgba(55, 62, 78, 255));
    MLV_draw_filled_rectangle(x, y + TAILLE_CASE - 4, TAILLE_CASE, 4, MLV_rgba(35, 40, 52, 255));

    /* Contours nets */
    MLV_draw_line(x, y + h_haut, x + TAILLE_CASE - 1, y + h_haut, MLV_rgba(30, 34, 44, 255));
    MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(25, 28, 36, 255));
}

static void dessiner_mur_destructible_3d(int x, int y) {
    int h_face;
    int h_haut;

    h_face = TAILLE_CASE / 4;
    h_haut = TAILLE_CASE - h_face;

    /* Face superieure de la caisse en bois */
    MLV_draw_filled_rectangle(x, y, TAILLE_CASE, h_haut, MLV_rgba(225, 155, 72, 255));
    MLV_draw_filled_rectangle(x, y, TAILLE_CASE, 4, MLV_rgba(248, 198, 125, 255));
    MLV_draw_filled_rectangle(x, y, 4, h_haut, MLV_rgba(240, 182, 105, 255));

    /* Panneau renfonce et croisillon */
    MLV_draw_filled_rectangle(x + 10, y + 9, TAILLE_CASE - 20, h_haut - 18, MLV_rgba(195, 126, 52, 255));
    MLV_draw_rectangle(x + 10, y + 9, TAILLE_CASE - 20, h_haut - 18, MLV_rgba(130, 76, 26, 255));
    MLV_draw_line(x + 12, y + 11, x + TAILLE_CASE - 12, y + h_haut - 11, MLV_rgba(140, 82, 30, 255));
    MLV_draw_line(x + 12, y + h_haut - 11, x + TAILLE_CASE - 12, y + 11, MLV_rgba(140, 82, 30, 255));

    /* Face avant verticale avec planches */
    MLV_draw_filled_rectangle(x, y + h_haut, TAILLE_CASE, h_face, MLV_rgba(150, 88, 32, 255));
    MLV_draw_line(x + TAILLE_CASE / 3, y + h_haut, x + TAILLE_CASE / 3, y + TAILLE_CASE - 1, MLV_rgba(105, 58, 18, 255));
    MLV_draw_line(x + (2 * TAILLE_CASE) / 3, y + h_haut, x + (2 * TAILLE_CASE) / 3, y + TAILLE_CASE - 1, MLV_rgba(105, 58, 18, 255));
    MLV_draw_filled_rectangle(x, y + TAILLE_CASE - 4, TAILLE_CASE, 4, MLV_rgba(95, 52, 16, 255));

    /* Contours */
    MLV_draw_line(x, y + h_haut, x + TAILLE_CASE - 1, y + h_haut, MLV_rgba(95, 52, 16, 255));
    MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(65, 35, 10, 255));
}

static void dessiner_bonus_3d(TypeBonus tb, int cx, int cy) {
    int rayon;
    MLV_Color c_haut;
    MLV_Color c_fond;
    MLV_Color c_texte;
    const char *lettre;

    rayon = TAILLE_CASE / 4;
    if (tb == BONUS_FLAMME) {
        c_haut = MLV_rgba(235, 55, 55, 255);
        c_fond = MLV_rgba(145, 25, 25, 255);
        c_texte = MLV_COLOR_WHITE;
        lettre = "F";
    } else if (tb == BONUS_PATINS) {
        c_haut = MLV_rgba(245, 215, 45, 255);
        c_fond = MLV_rgba(165, 135, 15, 255);
        c_texte = MLV_COLOR_BLACK;
        lettre = "P";
    } else {
        c_haut = MLV_COLOR_CYAN;
        c_fond = MLV_rgba(0, 125, 155, 255);
        c_texte = MLV_COLOR_BLACK;
        lettre = "B";
    }

    MLV_draw_filled_ellipse(cx, cy + 16, rayon - 2, 7, MLV_rgba(0, 0, 0, 90));
    MLV_draw_filled_circle(cx, cy + 2, rayon, c_fond);
    MLV_draw_filled_circle(cx, cy - 3, rayon, c_haut);
    MLV_draw_filled_circle(cx - 6, cy - 10, 4, MLV_rgba(255, 255, 255, 140));
    MLV_draw_circle(cx, cy - 3, rayon, MLV_COLOR_WHITE);
    MLV_draw_text(cx - 4, cy - 9, lettre, c_texte);
}

static void dessiner_bombe_3d(int cx, int cy) {
    int rayon;

    rayon = TAILLE_CASE / 3;

    MLV_draw_filled_ellipse(cx, cy + 20, rayon - 2, 9, MLV_rgba(0, 0, 0, 110));
    MLV_draw_filled_rectangle(cx - 6, cy - rayon - 4, 12, 8, MLV_rgba(130, 135, 145, 255));
    MLV_draw_filled_circle(cx, cy - 2, rayon, MLV_rgba(28, 30, 38, 255));
    MLV_draw_filled_circle(cx - 3, cy - 5, rayon - 5, MLV_rgba(52, 56, 68, 255));
    MLV_draw_filled_circle(cx - 9, cy - 11, 6, MLV_rgba(175, 185, 205, 190));

    MLV_draw_line(cx, cy - rayon - 4, cx + 10, cy - rayon - 12, MLV_rgba(210, 185, 130, 255));
    MLV_draw_filled_circle(cx + 11, cy - rayon - 13, 6, MLV_COLOR_ORANGE);
    MLV_draw_filled_circle(cx + 11, cy - rayon - 13, 3, MLV_COLOR_YELLOW);
}

static void dessiner_explosion_3d(int x, int y) {
    MLV_draw_filled_rectangle(x + 2, y + 2, TAILLE_CASE - 4, TAILLE_CASE - 4, MLV_rgba(230, 70, 20, 220));
    MLV_draw_filled_rectangle(x + 8, y + 8, TAILLE_CASE - 16, TAILLE_CASE - 16, MLV_COLOR_ORANGE);
    MLV_draw_filled_rectangle(x + 18, y + 18, TAILLE_CASE - 36, TAILLE_CASE - 36, MLV_COLOR_YELLOW);
}

static void dessiner_joueur_3d(int cx, int cy) {
    int rayon;

    rayon = TAILLE_CASE / 3;

    MLV_draw_filled_ellipse(cx, cy + 22, rayon - 2, 9, MLV_rgba(0, 0, 0, 115));
    MLV_draw_filled_circle(cx, cy - 2, rayon, MLV_rgba(20, 75, 185, 255));
    MLV_draw_filled_circle(cx - 2, cy - 6, rayon - 4, MLV_rgba(45, 130, 250, 255));
    MLV_draw_filled_circle(cx - 9, cy - 14, 6, MLV_rgba(175, 215, 255, 180));

    MLV_draw_filled_rectangle(cx - 14, cy - 10, 28, 12, MLV_rgba(245, 235, 215, 255));
    MLV_draw_filled_rectangle(cx - 8, cy - 8, 4, 8, MLV_COLOR_BLACK);
    MLV_draw_filled_rectangle(cx + 4, cy - 8, 4, 8, MLV_COLOR_BLACK);
    MLV_draw_circle(cx, cy - 2, rayon, MLV_COLOR_WHITE);
}

static void dessiner_hud(int largeur_plateau, const Entites *e, int niveau, long temps_ms) {
    int total_s;
    int min;
    int sec;
    char hud[160];

    total_s = (int)(temps_ms / 1000);
    if (total_s < 0) {
        total_s = 0;
    }
    min = total_s / 60;
    sec = total_s % 60;

    sprintf(hud, "Niveau %d | Temps: %02d:%02d | Score: %d | Bombes: %d | Portee: %d | [ECHAP] Pause",
            niveau, min, sec, e->joueur.score, e->joueur.bombes_max, e->joueur.portee);
    MLV_draw_filled_rectangle(0, 0, largeur_plateau, 26, MLV_rgba(12, 18, 32, 215));
    MLV_draw_line(0, 26, largeur_plateau, 26, MLV_COLOR_GOLD);
    MLV_draw_text(10, 6, hud, MLV_COLOR_GOLD);
}

void affichage_jeu(const Plateau *p, const Entites *e, int niveau, long temps_ms) {
    int l;
    int c;
    int x;
    int y;
    int cx;
    int cy;
    TypeCase t;
    TypeBonus tb;

    MLV_clear_window(MLV_COLOR_BLACK);

    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            x = c * TAILLE_CASE;
            y = l * TAILLE_CASE;
            cx = x + TAILLE_CASE / 2;
            cy = y + TAILLE_CASE / 2;
            t = plateau_get(p, l, c);

            if (t == MUR_SOLIDE) {
                dessiner_mur_solide_3d(x, y);
            } else if (t == MUR_DESTRUCTIBLE) {
                dessiner_mur_destructible_3d(x, y);
            } else {
                dessiner_sol_3d(p, l, c, x, y);
            }

            tb = bonus_a(e->bonus, l, c);
            if (tb != BONUS_AUCUN) {
                dessiner_bonus_3d(tb, cx, cy);
            }

            if (bombe_presente(e->bombes, l, c)) {
                dessiner_bombe_3d(cx, cy);
            }

            if (explosion_presente(e->explosions, l, c)) {
                dessiner_explosion_3d(x, y);
            }
        }
    }

    if (e->joueur.vivant) {
        cx = (int)e->joueur.x;
        cy = (int)e->joueur.y;
        dessiner_joueur_3d(cx, cy);
    }

    dessiner_hud(p->colonnes * TAILLE_CASE, e, niveau, temps_ms);
    MLV_actualise_window();
}

void affichage_meilleurs_scores(int largeur, int hauteur) {
    Classement cl_scores;
    Classement cl_temps;
    char fichier_scores[] = FICHIER_SCORES;
    char fichier_temps[] = FICHIER_TEMPS;
    char ligne[80];
    int i;
    int cx;
    int cy;
    int col_gauche;
    int col_droite;
    int larg_carte;
    int haut_carte;
    int sec;
    int dix;
    MLV_Image *fond;

    classement_init(&cl_scores);
    classement_charger(&cl_scores, fichier_scores, 1);

    classement_init(&cl_temps);
    classement_charger(&cl_temps, fichier_temps, 0);

    fond = MLV_load_image("assets/image_scores.jpg");
    if (fond != NULL) {
        MLV_resize_image(fond, largeur, hauteur);
        MLV_draw_image(fond, 0, 0);
        MLV_free_image(fond);
    } else {
        MLV_clear_window(MLV_rgba(20, 35, 65, 255));
    }

    larg_carte = largeur / 3;
    if (larg_carte < 220) {
        larg_carte = 220;
    }
    haut_carte = hauteur - 250;
    if (haut_carte < 180) {
        haut_carte = 180;
    }

    col_gauche = largeur / 2 - larg_carte - 20;
    col_droite = largeur / 2 + 20;

    MLV_draw_filled_rectangle(col_gauche, 145, larg_carte, haut_carte, MLV_rgba(12, 22, 42, 210));
    MLV_draw_rectangle(col_gauche, 145, larg_carte, haut_carte, MLV_COLOR_GOLD);

    MLV_draw_filled_rectangle(col_droite, 145, larg_carte, haut_carte, MLV_rgba(12, 22, 42, 210));
    MLV_draw_rectangle(col_droite, 145, larg_carte, haut_carte, MLV_COLOR_GOLD);

    MLV_draw_text(col_gauche + 16, 160, "TOP 10 SCORES", MLV_COLOR_GOLD);
    if (cl_scores.nb == 0) {
        MLV_draw_text(col_gauche + 16, 195, "Aucun score enregistre.", MLV_COLOR_WHITE);
    } else {
        for (i = 0; i < cl_scores.nb; i++) {
            sprintf(ligne, "%2d. %-12s %d pts", i + 1, cl_scores.liste[i].nom, cl_scores.liste[i].valeur);
            MLV_draw_text(col_gauche + 16, 195 + i * 28, ligne, MLV_COLOR_WHITE);
        }
    }

    MLV_draw_text(col_droite + 16, 160, "TOP 10 MEILLEURS TEMPS", MLV_COLOR_GOLD);
    if (cl_temps.nb == 0) {
        MLV_draw_text(col_droite + 16, 195, "Aucun temps enregistre.", MLV_COLOR_WHITE);
    } else {
        for (i = 0; i < cl_temps.nb; i++) {
            sec = cl_temps.liste[i].valeur / 1000;
            dix = (cl_temps.liste[i].valeur % 1000) / 100;
            sprintf(ligne, "%2d. %-12s %d.%ds", i + 1, cl_temps.liste[i].nom, sec, dix);
            MLV_draw_text(col_droite + 16, 195 + i * 28, ligne, MLV_COLOR_WHITE);
        }
    }

    MLV_draw_filled_rectangle(largeur / 2 - 135, hauteur - 52, 270, 28, MLV_rgba(12, 22, 42, 220));
    MLV_draw_text(largeur / 2 - 115, hauteur - 45, "Cliquez pour revenir au menu", MLV_COLOR_GOLD);

    MLV_actualise_window();
    MLV_wait_mouse(&cx, &cy);
}

void affichage_saisir_nom(int largeur, int hauteur, char *nom, int taille_max) {
    char *saisie;
    int i;
    int j;

    saisie = NULL;
    MLV_clear_window(MLV_rgba(20, 35, 65, 255));
    MLV_wait_input_box(
        largeur / 2 - 200, hauteur / 2 - 40,
        largeur / 2 + 200, hauteur / 2 + 40,
        MLV_COLOR_GOLD, MLV_COLOR_WHITE, MLV_rgba(10, 20, 40, 255),
        "Votre nom (sans espace) : ",
        &saisie
    );

    j = 0;
    if (saisie != NULL) {
        for (i = 0; saisie[i] != '\0' && j < taille_max - 1; i++) {
            if (saisie[i] == ' ' || saisie[i] == '\t') {
                nom[j] = '_';
            } else {
                nom[j] = saisie[i];
            }
            j++;
        }
        free(saisie);
    }
    nom[j] = '\0';

    if (j == 0) {
        sprintf(nom, "Anonyme");
    }
}