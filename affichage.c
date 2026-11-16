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

    /* Passage des indices (ligne, colonne) aux coordonnees en pixels */
    x = c * TAILLE_CASE;
    y = l * TAILLE_CASE;
    type = plateau_get(p, l, c);
    img = NULL;

    if (type == MUR_SOLIDE) {
        /* Charge le sprite ou dessine un rectangle gris de secours */
        img = MLV_load_image("assets/BLOC_INDESTRUCTIBLE.png.png");
        if (img != NULL) {
            MLV_resize_image(img, TAILLE_CASE, TAILLE_CASE);
            MLV_draw_image(img, x, y);
            MLV_free_image(img);
        } else {
            MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(65, 70, 80, 255));
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_BLACK);
        }
    } else if (type == MUR_DESTRUCTIBLE) {
        /* Charge le sprite destructible ou dessine un bloc marron */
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
        /* Case vide : sprite d'herbe ou rectangle vert */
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

/* Dessine un bonus centre en (cx, cy) */
static void dessiner_bonus(TypeBonus tb, int cx, int cy) {
    int rayon;
    int taille;
    MLV_Image *img;

    rayon = TAILLE_CASE / 4;
    taille = rayon * 2;
    img = NULL;

    /* Choix du sprite selon le bonus */
    if (tb == BONUS_BOMBE) {
        img = MLV_load_image("assets/BONUS_BOMBE.png.png");
    } else if (tb == BONUS_PATINS) {
        img = MLV_load_image("assets/BONUS_PATTINS.png");
    } else {
        img = MLV_load_image("assets/BONUS_FLAMME.png.png");
    }

    if (img != NULL) {
        MLV_resize_image(img, taille, taille);
        MLV_draw_image(img, cx - rayon, cy - rayon);
        MLV_free_image(img);
    } else {
        /* Secours simple : couleur et lettre selon le bonus */
        if (tb == BONUS_BOMBE) {
            MLV_draw_filled_circle(cx, cy, rayon, MLV_COLOR_BLUE);
            MLV_draw_text(cx - 4, cy - 6, "B", MLV_COLOR_BLACK);
        } else if (tb == BONUS_PATINS) {
            MLV_draw_filled_circle(cx, cy, rayon, MLV_COLOR_YELLOW);
            MLV_draw_text(cx - 4, cy - 6, "P", MLV_COLOR_BLACK);
        } else {
            MLV_draw_filled_circle(cx, cy, rayon, MLV_COLOR_RED);
            MLV_draw_text(cx - 4, cy - 6, "F", MLV_COLOR_BLACK);
        }
    }
}

/* Dessine une bombe centree en (cx, cy) */
static void dessiner_bombe(int cx, int cy) {
    int taille;
    MLV_Image *img;

    taille = TAILLE_CASE - 16;
    img = MLV_load_image("assets/BOMBE.png.png");

    if (img != NULL) {
        MLV_resize_image(img, taille, taille);
        MLV_draw_image(img, cx - taille / 2, cy - taille / 2);
        MLV_free_image(img);
    } else {
        MLV_draw_filled_circle(cx, cy, TAILLE_CASE / 3, MLV_COLOR_BLACK);
    }
}

/* Dessine une explosion sur la case (x, y) */
static void dessiner_explosion(int x, int y) {
    int marge;
    int taille;
    MLV_Image *img;

    marge = 6;
    taille = TAILLE_CASE - 2 * marge;
    img = MLV_load_image("assets/FLAMME.png.png");

    if (img != NULL) {
        MLV_resize_image(img, taille, taille);
        MLV_draw_image(img, x + marge, y + marge);
        MLV_free_image(img);
    } else {
        MLV_draw_filled_rectangle(x + marge, y + marge, taille, taille, MLV_COLOR_ORANGE);
    }
}

/* Dessine le joueur a sa position pixel (px, py) */
static void dessiner_joueur(int px, int py) {
    int taille;
    MLV_Image *img;

    taille = TAILLE_CASE + 14;
    img = MLV_load_image("assets/BOMBER_MAN_2.png");

    if (img != NULL) {
        MLV_resize_image(img, taille, taille);
        MLV_draw_image(img, px - taille / 2, py - taille / 2);
        MLV_free_image(img);
    } else {
        /* Disque cyan de secours si l'image ne charge pas */
        MLV_draw_filled_circle(px, py, TAILLE_CASE / 3, MLV_COLOR_CYAN);
        MLV_draw_circle(px, py, TAILLE_CASE / 3, MLV_COLOR_WHITE);
    }
}

/* Convertit un entier positif en texte et l'affiche en (x, y) */
static void dessiner_nombre(int x, int y, int valeur) {
    char texte[16];
    char chiffres[16];
    int i;
    int k;

    if (valeur <= 0) {
        MLV_draw_text(x, y, "0", MLV_COLOR_WHITE);
    } else {
        /* Recupere les chiffres a l'envers */
        i = 0;
        while (valeur > 0 && i < 15) {
            chiffres[i] = (char)('0' + (valeur % 10));
            valeur = valeur / 10;
            i++;
        }

        /* Remet les chiffres dans le bon ordre */
        k = 0;
        while (i > 0) {
            i--;
            texte[k] = chiffres[i];
            k++;
        }
        texte[k] = '\0';

        MLV_draw_text(x, y, texte, MLV_COLOR_WHITE);
    }
}

/* Dessine la barre d'informations en haut de l'ecran */
static void dessiner_hud(int largeur_plateau, const Entites *e, int niveau, long temps_ms) {
    int sec;

    /* Conversion simple en secondes (troncature entiere) */
    sec = (int)(temps_ms / 1000L);
    if (sec < 0) {
        sec = 0;
    }

    MLV_draw_filled_rectangle(0, 0, largeur_plateau, 26, MLV_rgba(15, 25, 45, 220));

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

/* Affiche une image complete de la partie en cours */
void affichage_jeu(const Plateau *p, const Entites *e, int niveau, long temps_ms) {
    int l;
    int c;
    int x;
    int y;
    int cx;
    int cy;
    TypeBonus tb;

    MLV_clear_window(MLV_COLOR_BLACK);

    /* Parcours case par case du plateau */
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
                dessiner_bombe(cx, cy);
            }

            if (explosion_presente(e->explosions, l, c)) {
                dessiner_explosion(x, y);
            }
        }
    }

    if (e->joueur.vivant) {
        dessiner_joueur((int)e->joueur.x, (int)e->joueur.y);
    }

    dessiner_hud(p->colonnes * TAILLE_CASE, e, niveau, temps_ms);
    MLV_actualise_window();
}

/* Lit simplement un fichier texte (nom puis valeur) et affiche les lignes */
static void afficher_colonne_fichier(const char *nom_fichier, int x, int est_temps) {
    FILE *f;
    char nom[32];
    long valeur;
    int rang;
    int y;
    int sec;

    rang = 1;
    y = 200;

    f = fopen(nom_fichier, "r");
    if (f == NULL) {
        if (est_temps) {
            MLV_draw_text(x, y, "Aucun temps enregistre.", MLV_COLOR_WHITE);
        } else {
            MLV_draw_text(x, y, "Aucun score enregistre.", MLV_COLOR_WHITE);
        }
    } else {
        /* Lit au maximum 10 lignes sans tri particulier */
        while (rang <= 10 && fscanf(f, "%31s %ld", nom, &valeur) == 2) {
            dessiner_nombre(x, y, rang);
            /* Decalage fixe : peut chevaucher si le nom est tres long */
            MLV_draw_text(x + 25, y, nom, MLV_COLOR_WHITE);

            if (est_temps) {
                sec = (int)(valeur / 1000L);
                dessiner_nombre(x + 175, y, sec);
                MLV_draw_text(x + 230, y, "s", MLV_COLOR_GOLD);
            } else {
                dessiner_nombre(x + 175, y, (int)valeur);
                MLV_draw_text(x + 230, y, "pts", MLV_COLOR_GOLD);
            }

            y = y + 28;
            rang++;
        }

        if (rang == 1) {
            MLV_draw_text(x, y, "Aucune donnee.", MLV_COLOR_WHITE);
        }

        fclose(f);
    }
}

/* Affiche l'ecran des meilleurs scores et temps */
void affichage_meilleurs_scores(int largeur, int hauteur) {
    int cx;
    int cy;
    int g;
    int d;
    MLV_Image *fond;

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
    afficher_colonne_fichier(FICHIER_SCORES, g + 15, 0);

    MLV_draw_text(d + 15, 165, "TOP 10 MEILLEURS TEMPS", MLV_COLOR_GOLD);
    afficher_colonne_fichier(FICHIER_TEMPS, d + 15, 1);

    MLV_draw_filled_rectangle(largeur / 2 - 135, hauteur - 50, 270, 28, MLV_rgba(12, 22, 42, 220));
    MLV_draw_text(largeur / 2 - 115, hauteur - 43, "Cliquez pour revenir au menu", MLV_COLOR_GOLD);

    MLV_actualise_window();
    MLV_wait_mouse(&cx, &cy);
}

/* Remplace les espaces par des underscores et met "Joueur" si vide */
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

/* Demande et recupere le nom du joueur */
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