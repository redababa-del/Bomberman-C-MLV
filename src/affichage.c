
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <MLV/MLV_all.h>

#include "affichage.h"
#include "bombe.h"
#include "explosion.h"
#include "bonus.h"
#include "score.h"
#include "types.h"

/* Images chargees une seule fois. */
static MLV_Image *img_solide = NULL;
static MLV_Image *img_dest = NULL;
static MLV_Image *img_sol = NULL;
static MLV_Image *img_bombe = NULL;
static MLV_Image *img_flamme = NULL;
static MLV_Image *img_joueur = NULL;
static MLV_Image *img_b_bombe = NULL;
static MLV_Image *img_b_patins = NULL;
static MLV_Image *img_b_flamme = NULL;

static int images_chargees = 0;

/* Charge toutes les images du jeu. */
static void charger_images(void) {
    int taille_b, taille_j;

    if (images_chargees) {
        return;
    }

    taille_b = TAILLE_CASE / 2;
    taille_j = DEMI_JOUEUR * 2;

    img_solide = MLV_load_image("ressources/BLOC_INDESTRUCTIBLE.png");
    if (img_solide != NULL) {
        MLV_resize_image(img_solide, TAILLE_CASE, TAILLE_CASE);
    }

    img_dest = MLV_load_image("ressources/BLOC_DESTRUCTIBLE.png");
    if (img_dest != NULL) {
        MLV_resize_image(img_dest, TAILLE_CASE, TAILLE_CASE);
    }

    img_sol = MLV_load_image("ressources/BLOC_VERT.png");
    if (img_sol != NULL) {
        MLV_resize_image(img_sol, TAILLE_CASE, TAILLE_CASE);
    }

    img_bombe = MLV_load_image("ressources/BOMBE.png");
    if (img_bombe != NULL) {
        MLV_resize_image(img_bombe, TAILLE_CASE - 16, TAILLE_CASE - 16);
    }

    img_flamme = MLV_load_image("ressources/FLAMME.png");
    if (img_flamme != NULL) {
        MLV_resize_image(img_flamme, TAILLE_CASE - 12, TAILLE_CASE - 12);
    }

    img_joueur = MLV_load_image("ressources/BOMBER_MAN.png");
    if (img_joueur != NULL) {
        MLV_resize_image(img_joueur, taille_j, taille_j);
    }

    img_b_bombe = MLV_load_image("ressources/BONUS_BOMBE.png");
    if (img_b_bombe != NULL) {
        MLV_resize_image(img_b_bombe, taille_b, taille_b);
    }

    img_b_patins = MLV_load_image("ressources/BONUS_PATTINS.png");
    if (img_b_patins != NULL) {
        MLV_resize_image(img_b_patins, taille_b, taille_b);
    }

    img_b_flamme = MLV_load_image("ressources/BONUS_FLAMME.png");
    if (img_b_flamme != NULL) {
        MLV_resize_image(img_b_flamme, taille_b, taille_b);
    }

    images_chargees = 1;
}

/* Libere les images du jeu. */
void affichage_fermer(void) {
    if (img_solide != NULL) {
        MLV_free_image(img_solide);
        img_solide = NULL;
    }

    if (img_dest != NULL) {
        MLV_free_image(img_dest);
        img_dest = NULL;
    }

    if (img_sol != NULL) {
        MLV_free_image(img_sol);
        img_sol = NULL;
    }

    if (img_bombe != NULL) {
        MLV_free_image(img_bombe);
        img_bombe = NULL;
    }

    if (img_flamme != NULL) {
        MLV_free_image(img_flamme);
        img_flamme = NULL;
    }

    if (img_joueur != NULL) {
        MLV_free_image(img_joueur);
        img_joueur = NULL;
    }

    if (img_b_bombe != NULL) {
        MLV_free_image(img_b_bombe);
        img_b_bombe = NULL;
    }

    if (img_b_patins != NULL) {
        MLV_free_image(img_b_patins);
        img_b_patins = NULL;
    }

    if (img_b_flamme != NULL) {
        MLV_free_image(img_b_flamme);
        img_b_flamme = NULL;
    }

    images_chargees = 0;
}

/* Dessine une case du plateau. */
static void dessiner_case(const Plateau *p, int l, int c,
                          MLV_Image *solide, MLV_Image *dest, MLV_Image *sol) {
    int x, y, type;

    x = c * TAILLE_CASE;
    y = l * TAILLE_CASE;
    type = plateau_get(p, l, c);

    if (type == MUR_SOLIDE) {
        if (solide != NULL) {
            MLV_draw_image(solide, x, y);
        } else {
            MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(65, 70, 80, 255));
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_BLACK);
        }
    } else if (type == MUR_DESTRUCTIBLE) {
        if (dest != NULL) {
            MLV_draw_image(dest, x, y);
        } else {
            MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(145, 95, 45, 255));
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(90, 55, 20, 255));
        }
    } else {
        if (sol != NULL) {
            MLV_draw_image(sol, x, y);
        } else {
            MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(45, 110, 55, 255));
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(35, 90, 45, 255));
        }
    }
}

/* Dessine un bonus. */
static void dessiner_bonus(TypeBonus tb, int cx, int cy,
                           MLV_Image *b, MLV_Image *p, MLV_Image *f) {
    int rayon;

    rayon = TAILLE_CASE / 4;

    if (tb == BONUS_BOMBE) {
        if (b != NULL) {
            MLV_draw_image(b, cx - rayon, cy - rayon);
        } else {
            MLV_draw_filled_circle(cx, cy, rayon, MLV_COLOR_BLUE);
            MLV_draw_text(cx - 4, cy - 6, "B", MLV_COLOR_BLACK);
        }
    } else if (tb == BONUS_PATINS) {
        if (p != NULL) {
            MLV_draw_image(p, cx - rayon, cy - rayon);
        } else {
            MLV_draw_filled_circle(cx, cy, rayon, MLV_COLOR_YELLOW);
            MLV_draw_text(cx - 4, cy - 6, "P", MLV_COLOR_BLACK);
        }
    } else {
        if (f != NULL) {
            MLV_draw_image(f, cx - rayon, cy - rayon);
        } else {
            MLV_draw_filled_circle(cx, cy, rayon, MLV_COLOR_RED);
            MLV_draw_text(cx - 4, cy - 6, "F", MLV_COLOR_BLACK);
        }
    }
}

/* Dessine une bombe. */
static void dessiner_bombe(MLV_Image *img, int cx, int cy) {
    int taille;

    taille = TAILLE_CASE - 16;

    if (img != NULL) {
        MLV_draw_image(img, cx - taille / 2, cy - taille / 2);
    } else {
        MLV_draw_filled_circle(cx, cy, TAILLE_CASE / 3, MLV_COLOR_BLACK);
    }
}

/* Dessine une explosion. */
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

/* Dessine le joueur. */
static void dessiner_joueur(MLV_Image *img, int px, int py, int taille) {
    if (img != NULL) {
        MLV_draw_image(img, px - taille / 2, py - taille / 2);
    } else {
        MLV_draw_filled_circle(px, py, taille / 2, MLV_COLOR_CYAN);
        MLV_draw_circle(px, py, taille / 2, MLV_COLOR_WHITE);
    }
}

/* Convertit un nombre en texte et l'affiche. */
static void dessiner_nombre(int x, int y, int valeur) {
    char texte[16], chiffres[16];
    int i, k;

    if (valeur <= 0) {
        MLV_draw_text(x, y, "0", MLV_COLOR_WHITE);
    } else {
        i = 0;

        while (valeur > 0 && i < 15) {
            chiffres[i] = '0' + (valeur % 10);
            valeur = valeur / 10;
            i++;
        }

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

/* Dessine les informations de la partie. */
static void dessiner_hud(int largeur_plateau, const Entites *e,
                         int niveau, long temps_ms) {
    int sec;

    sec = (int)(temps_ms / 1000L);

    if (sec < 0) {
        sec = 0;
    }

    MLV_draw_filled_rectangle(0, 0, largeur_plateau, 26,
                              MLV_rgba(15, 25, 45, 220));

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

/* Dessine une image complete du jeu. */
void affichage_jeu(const Plateau *p, const Entites *e,
                   int niveau, long temps_ms) {
    int l, c, x, y, cx, cy;
    int taille_j;
    TypeBonus tb;

    charger_images();

    taille_j = DEMI_JOUEUR * 2;

    MLV_clear_window(MLV_COLOR_BLACK);

    /* Parcourt toutes les cases du plateau. */
    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            x = c * TAILLE_CASE;
            y = l * TAILLE_CASE;
            cx = x + TAILLE_CASE / 2;
            cy = y + TAILLE_CASE / 2;

            dessiner_case(p, l, c, img_solide, img_dest, img_sol);

            tb = bonus_a(e->bonus, l, c);
            if (tb != BONUS_AUCUN) {
                dessiner_bonus(tb, cx, cy,
                               img_b_bombe, img_b_patins, img_b_flamme);
            }

            if (bombe_presente(e->bombes, l, c)) {
                dessiner_bombe(img_bombe, cx, cy);
            }

            if (explosion_presente(e->explosions, l, c)) {
                dessiner_explosion(img_flamme, x, y);
            }
        }
    }

    if (e->joueur.vivant) {
        dessiner_joueur(img_joueur, (int)e->joueur.x,
                        (int)e->joueur.y, taille_j);
    }

    dessiner_hud(p->colonnes * TAILLE_CASE, e, niveau, temps_ms);
    MLV_actualise_window();
}

/* Affiche une colonne du classement. */
static void afficher_colonne_scores(const char *nom_fichier, int x,
                                    int en_temps) {
    FILE *f;
    char nom[32];
    int valeur, rang, y, minutes, secondes;
    char texte_secondes[3];

    rang = 1;
    y = 200;

    f = fopen(nom_fichier, "r");

    if (f == NULL) {
        MLV_draw_text(x, y, "Aucun score enregistre.", MLV_COLOR_WHITE);
    } else {
        while (rang <= 10 && fscanf(f, "%31s %d", nom, &valeur) == 2) {
            dessiner_nombre(x, y, rang);
            MLV_draw_text(x + 25, y, nom, MLV_COLOR_WHITE);

            if (en_temps) {
                minutes = valeur / 60000;
                secondes = (valeur / 1000) % 60;

                texte_secondes[0] = '0' + secondes / 10;
                texte_secondes[1] = '0' + secondes % 10;
                texte_secondes[2] = '\0';

                dessiner_nombre(x + 175, y, minutes);
                MLV_draw_text(x + 195, y, ":", MLV_COLOR_WHITE);
                MLV_draw_text(x + 205, y, texte_secondes, MLV_COLOR_WHITE);
            } else {
                dessiner_nombre(x + 175, y, valeur);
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

/* Affiche l'ecran des meilleurs scores et des meilleurs temps. */
void affichage_meilleurs_scores(int largeur, int hauteur) {
    int cx, cy, gauche, droite;
    MLV_Image *fond;

    MLV_clear_window(MLV_COLOR_BLACK);

    fond = MLV_load_image("ressources/image_scores.jpg");

    if (fond != NULL) {
        MLV_resize_image(fond, largeur, hauteur);
        MLV_draw_image(fond, 0, 0);
        MLV_free_image(fond);
    } else {
        MLV_clear_window(MLV_rgba(20, 35, 65, 255));
    }

    gauche = largeur / 2 - 320;
    droite = largeur / 2 + 20;

    /* Cadre des scores. */
    MLV_draw_filled_rectangle(gauche, 150, 300, 340,
                              MLV_rgba(12, 22, 42, 210));
    MLV_draw_rectangle(gauche, 150, 300, 340, MLV_COLOR_GOLD);
    MLV_draw_text(gauche + 15, 165, "TOP 10 SCORES", MLV_COLOR_GOLD);
    afficher_colonne_scores(FICHIER_SCORES, gauche + 15, 0);

    /* Cadre des meilleurs temps. */
    MLV_draw_filled_rectangle(droite, 150, 300, 340,
                              MLV_rgba(12, 22, 42, 210));
    MLV_draw_rectangle(droite, 150, 300, 340, MLV_COLOR_GOLD);
    MLV_draw_text(droite + 15, 165, "MEILLEURS TEMPS", MLV_COLOR_GOLD);
    afficher_colonne_scores(FICHIER_TEMPS, droite + 15, 1);

    MLV_draw_filled_rectangle(largeur / 2 - 135, hauteur - 50,
                              270, 28, MLV_rgba(12, 22, 42, 220));
    MLV_draw_text(largeur / 2 - 115, hauteur - 43,
                  "Cliquez pour revenir au menu", MLV_COLOR_GOLD);

    MLV_actualise_window();
    MLV_wait_mouse(&cx, &cy);
}

/* Nettoie le nom du joueur. */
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

/* Demande le nom du joueur. */
void affichage_saisir_nom(int largeur, int hauteur,
                          char *saisie, int taille_max) {
    char *texte;
    int i;

    if (saisie != NULL && taille_max > 1) {
        texte = NULL;
        saisie[0] = '\0';

        MLV_clear_window(MLV_rgba(20, 35, 65, 255));
        MLV_draw_text(largeur / 2 - 110, hauteur / 2 - 40,
                      "Entrez votre nom :", MLV_COLOR_GOLD);

        MLV_wait_input_box(largeur / 2 - 140, hauteur / 2,
                           280, 30, MLV_COLOR_GOLD, MLV_COLOR_WHITE,
                           MLV_rgba(12, 22, 42, 240), "Nom : ", &texte);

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
