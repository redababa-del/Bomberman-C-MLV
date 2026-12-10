#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <MLV/MLV_all.h>

#include "affichage.h"
#include "bombe.h"
#include "explosion.h"
#include "bonus.h"
#include "score.h"

static void dessiner_case(const Plateau *p, int l, int c) {
    int x;
    int y;
    int type;
    MLV_Image *img;

    x = c * TAILLE_CASE;
    y = l * TAILLE_CASE;
    type = plateau_get(p, l, c);
    img = NULL;

    if (type == MUR_SOLIDE) {
        img = MLV_load_image("assets/BLOC_INDESTRUCTIBLE.png.png");
        if (img != NULL) {
            MLV_resize_image(img, TAILLE_CASE, TAILLE_CASE);
            MLV_draw_image(img, x, y);
            MLV_free_image(img);
        } else {
            MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(65, 70, 80, 255));
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_BLACK);
        }
    } else {
        if (type == MUR_DESTRUCTIBLE) {
            img = MLV_load_image("assets/BLOC_DESTRUCTIBLE.png");
            if (img != NULL) {
                MLV_resize_image(img, TAILLE_CASE, TAILLE_CASE);
                MLV_draw_image(img, x, y);
                MLV_free_image(img);
            } else {
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(145, 95, 45, 255));
                MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(90, 55, 20, 255));
            }
        } else {
            img = MLV_load_image("assets/BLOC_VERT.png.png");
            if (img != NULL) {
                MLV_resize_image(img, TAILLE_CASE, TAILLE_CASE);
                MLV_draw_image(img, x, y);
                MLV_free_image(img);
            } else {
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(45, 110, 55, 255));
                MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(35, 90, 45, 255));
            }
        }
    }
}


static void dessiner_bonus(TypeBonus tb, int cx, int cy) {
    int rayon;
    int taille;
    MLV_Color couleur;
    const char *lettre;
    MLV_Image *img;

    rayon = TAILLE_CASE / 4;
    taille = rayon * 2;
    img = NULL;

    if (tb == BONUS_BOMBE) {
        img = MLV_load_image("assets/BONUS_BOMBE.png.png");
    } else {
        if (tb == BONUS_PATINS) {
            img = MLV_load_image("assets/BONUS_PATTINS.png");
        } else {
            img = MLV_load_image("assets/BONUS_FLAMME.png.png");
        }
    }

    if (img != NULL) {
        MLV_resize_image(img, taille, taille);
        MLV_draw_image(img, cx - rayon, cy - rayon);
        MLV_free_image(img);
    } else {
        if (tb == BONUS_BOMBE) {
            couleur = MLV_COLOR_BLUE;
            lettre = "B";
        } else {
            if (tb == BONUS_PATINS) {
                couleur = MLV_COLOR_YELLOW;
                lettre = "P";
            } else {
                couleur = MLV_COLOR_RED;
                lettre = "F";
            }
        }

        MLV_draw_filled_circle(cx, cy, rayon, couleur);
        MLV_draw_text(cx - 4, cy - 6, lettre, MLV_COLOR_BLACK);
    }
}

static void dessiner_bombe(MLV_Image *img, int cx, int cy) {
    int taille;
    int coin_x;
    int coin_y;

    taille = TAILLE_CASE - 16;
    if (img != NULL) {
        coin_x = cx - taille / 2;
        coin_y = cy - taille / 2;
        MLV_draw_image(img, coin_x, coin_y);
    } else {
        MLV_draw_filled_circle(cx, cy, TAILLE_CASE / 3, MLV_COLOR_BLACK);
    }
}

static void dessiner_explosion(MLV_Image *img, int x, int y) {
    int marge;

    marge = 6;
    if (img != NULL) {
        MLV_draw_image(img, x + marge, y + marge);
    } else {
        MLV_draw_filled_rectangle(x + marge, y + marge,
                                  TAILLE_CASE - 2 * marge,
                                  TAILLE_CASE - 2 * marge,
                                  MLV_COLOR_ORANGE);
    }
}

static void dessiner_joueur(int px, int py) {
    int rayon;
    int taille;
    MLV_Image *img;

    rayon = TAILLE_CASE / 3;
    taille = TAILLE_CASE * 3 / 2;

    img = MLV_load_image("assets/BOMBER_MAN.png.png");
    if (img != NULL) {
        MLV_resize_image(img, taille, taille);
        MLV_draw_image(img, px - rayon, py - rayon);
        MLV_free_image(img);
    } else {
        MLV_draw_filled_circle(px, py, rayon, MLV_COLOR_CYAN);
        MLV_draw_circle(px, py, rayon, MLV_COLOR_WHITE);
    }
}

/* Convertit un entier en texte et l'affiche avec MLV_draw_text a la position (x, y) */
static void dessiner_nombre(int x, int y, int valeur) {
    char texte[16];
    char chiffres[16];
    int i;
    int k;

    /* Evite d'afficher un nombre negatif */
    if (valeur < 0) {
        valeur = 0;
    }

    if (valeur == 0) {
        /* Cas particulier : zero s'affiche directement */
        MLV_draw_text(x, y, "0", MLV_COLOR_WHITE);
    } else {
        /* Extrait chaque chiffre de droite a gauche (unites, dizaines, etc.) */
        i = 0;
        while (valeur > 0 && i < 15) {
            chiffres[i] = '0' + (valeur % 10);
            valeur = valeur / 10;
            i++;
        }

        /* Recopie les chiffres dans le bon ordre dans texte */
        k = 0;
        while (i > 0) {
            i--;
            texte[k] = chiffres[i];
            k++;
        }
        /* Termine la chaine de caracteres par le caractere nul */
        texte[k] = '\0';

        MLV_draw_text(x, y, texte, MLV_COLOR_WHITE);
    }
}

/* Dessine la barre d'informations en haut de l'ecran */
static void dessiner_hud(int largeur_plateau, const Entites *e, int niveau, long temps_ms) {
    int sec;

    /* Convertit les millisecondes en secondes */
    sec = temps_ms / 1000L;
    if (sec < 0) {
        sec = 0;
    }

    /* Fond sombre de la barre du haut */
    MLV_draw_filled_rectangle(0, 0, largeur_plateau, 26, MLV_rgba(15, 25, 45, 220));

    /* Labels puis valeurs alignees horizontalement */
    MLV_draw_text(10, 6, "Niveau:", MLV_COLOR_GOLD);
    dessiner_nombre(75, 6, niveau);

    MLV_draw_text(120, 6, "Temps(s):", MLV_COLOR_GOLD);
    dessiner_nombre(205, 6, sec);

    MLV_draw_text(260, 6, "Score:", MLV_COLOR_GOLD);
    dessiner_nombre(320, 6, e->joueur.score);

    MLV_draw_text(390, 6, "Bombes:", MLV_COLOR_GOLD);
    dessiner_nombre(460, 6, e->joueur.bombes_max);

    MLV_draw_text(515, 6, "Portee:", MLV_COLOR_GOLD);
    dessiner_nombre(580, 6, e->joueur.portee);
}


void affichage_jeu(const Plateau *p, const Entites *e, int niveau, long temps_ms) {
    int l;
    int c;
    int x;
    int y;
    int cx;
    int cy;
    TypeBonus tb;
    MLV_Image *img_bombe;
    MLV_Image *img_explosion;

    MLV_clear_window(MLV_COLOR_BLACK);

    img_bombe = MLV_load_image("assets/BOMBE.png.png");
    if (img_bombe != NULL) {
        MLV_resize_image(img_bombe, TAILLE_CASE - 16, TAILLE_CASE - 16);
    }

    img_explosion = MLV_load_image("assets/FLAMME.png.png");
    if (img_explosion != NULL) {
        MLV_resize_image(img_explosion, TAILLE_CASE - 12, TAILLE_CASE - 12);
    }

    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            x = c * TAILLE_CASE;
            y = l * TAILLE_CASE;
            cx = x + TAILLE_CASE / 2;
            cy = y + TAILLE_CASE / 2;

            dessiner_case(p, l, c);

            tb = bonus_a(e->bonus, l, c);
            if (tb != BONUS_AUCUN) {
                dessiner_bonus(tb, cx, cy);
            }

            if (bombe_presente(e->bombes, l, c)) {
                dessiner_bombe(img_bombe, cx, cy);
            }

            if (explosion_presente(e->explosions, l, c)) {
                dessiner_explosion(img_explosion, x, y);
            }
        }
    }

    if (e->joueur.vivant) {
        dessiner_joueur((int)e->joueur.x, (int)e->joueur.y);
    }

    if (img_bombe != NULL) {
        MLV_free_image(img_bombe);
    }
    if (img_explosion != NULL) {
        MLV_free_image(img_explosion);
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
    int g;
    int d;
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

    g = largeur / 2 - 320;
    d = largeur / 2 + 20;

    MLV_draw_filled_rectangle(g, 150, 300, 340, MLV_rgba(12, 22, 42, 210));
    MLV_draw_rectangle(g, 150, 300, 340, MLV_COLOR_GOLD);

    MLV_draw_filled_rectangle(d, 150, 300, 340, MLV_rgba(12, 22, 42, 210));
    MLV_draw_rectangle(d, 150, 300, 340, MLV_COLOR_GOLD);

    MLV_draw_text(g + 15, 165, "TOP 10 SCORES", MLV_COLOR_GOLD);
    if (cl_scores.nb == 0) {
        MLV_draw_text(g + 15, 200, "Aucun score enregistre.", MLV_COLOR_WHITE);
    } else {
        for (i = 0; i < cl_scores.nb; i++) {
            sprintf(ligne, "%2d. %-12s %d pts", i + 1, cl_scores.liste[i].nom, cl_scores.liste[i].valeur);
            MLV_draw_text(g + 15, 200 + i * 28, ligne, MLV_COLOR_WHITE);
        }
    }

    MLV_draw_text(d + 15, 165, "TOP 10 MEILLEURS TEMPS", MLV_COLOR_GOLD);
    if (cl_temps.nb == 0) {
        MLV_draw_text(d + 15, 200, "Aucun temps enregistre.", MLV_COLOR_WHITE);
    } else {
        for (i = 0; i < cl_temps.nb; i++) {
            sec = cl_temps.liste[i].valeur / 1000;
            dix = (cl_temps.liste[i].valeur % 1000) / 100;
            sprintf(ligne, "%2d. %-12s %d.%ds", i + 1, cl_temps.liste[i].nom, sec, dix);
            MLV_draw_text(d + 15, 200 + i * 28, ligne, MLV_COLOR_WHITE);
        }
    }

    MLV_draw_filled_rectangle(largeur / 2 - 135, hauteur - 50, 270, 28, MLV_rgba(12, 22, 42, 220));
    MLV_draw_text(largeur / 2 - 115, hauteur - 43, "Cliquez pour revenir au menu", MLV_COLOR_GOLD);

    MLV_actualise_window();
    MLV_wait_mouse(&cx, &cy);
}

static void nettoyer_nom(char *nom) {
    int i;

    if (nom != NULL) {
        if (nom[0] == '\0') {
            strcpy(nom, "Joueur");
        }

        for (i = 0; nom[i] != '\0'; i++) {
            if (nom[i] == ' ') {
                nom[i] = '_';
            }
        }
    }
}

void affichage_saisir_nom(int largeur, int hauteur, char *saisie, int taille_max) {
    char *texte;
    int i;

    if (saisie != NULL && taille_max > 1) {
        texte = NULL;
        saisie[0] = '\0';

        MLV_clear_window(MLV_rgba(20, 35, 65, 255));
        MLV_draw_text(largeur / 2 - 110, hauteur / 2 - 40, "Entrez votre nom :", MLV_COLOR_GOLD);

        MLV_wait_input_box(
            largeur / 2 - 140, hauteur / 2, 280, 30,
            MLV_COLOR_GOLD, MLV_COLOR_WHITE, MLV_rgba(12, 22, 42, 240),
            "Nom : ", &texte
        );

        if (texte != NULL) {
            i = 0;
            while (i < taille_max - 1 && texte[i] != '\0') {
                saisie[i] = texte[i];
                i++;
            }
            saisie[i] = '\0';
            free(texte);
        }

        nettoyer_nom(saisie);
    }
}



