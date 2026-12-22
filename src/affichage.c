#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <MLV/MLV_all.h>

#include "types.h"
#include "affichage.h"
#include "bombe.h"
#include "explosion.h"
#include "bonus.h"
#include "score.h"

Assets g_assets = {
    NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL,
    0
};

/* Charge une image et la redimensionne */
MLV_Image *charger_asset(const char *chemin, int largeur, int hauteur) {
    MLV_Image *img;

    img = MLV_load_image(chemin);
    if (img != NULL) {
        MLV_resize_image(img, largeur, hauteur);
    }
    return img;
}

/* Libere un pointeur d'image et le remet a NULL */
void liberer_asset(MLV_Image **img) {
    if (img != NULL && *img != NULL) {
        MLV_free_image(*img);
        *img = NULL;
    }
}

/* Charge toutes les images du jeu une seule fois */
void charger_assets(Assets *a) {
    int taille_b, taille_j;

    if (!a->chargees) {
        taille_b = TAILLE_CASE / 2;
        taille_j = DEMI_JOUEUR * 2;

        a->img_solide = charger_asset(CHEMIN_IMG_BLOC_INDESTRUCTIBLE, TAILLE_CASE, TAILLE_CASE);
        a->img_dest = charger_asset(CHEMIN_IMG_BLOC_DESTRUCTIBLE, TAILLE_CASE, TAILLE_CASE);
        a->img_sol = charger_asset(CHEMIN_IMG_BLOC_VERT, TAILLE_CASE, TAILLE_CASE);
        a->img_bombe = charger_asset(CHEMIN_IMG_BOMBE, TAILLE_CASE - 16, TAILLE_CASE - 16);
        a->img_flamme = charger_asset(CHEMIN_IMG_FLAMME, TAILLE_CASE - 12, TAILLE_CASE - 12);
        a->img_joueur = charger_asset(CHEMIN_IMG_BOMBER_MAN, taille_j, taille_j);
        a->img_b_bombe = charger_asset(CHEMIN_IMG_BONUS_BOMBE, taille_b, taille_b);
        a->img_b_patins = charger_asset(CHEMIN_IMG_BONUS_PATTINS, taille_b, taille_b);
        a->img_b_flamme = charger_asset(CHEMIN_IMG_BONUS_FLAMME, taille_b, taille_b);
        a->chargees = 1;
    }
}

/* Dessine un fond d'ecran mis en cache et applique un repli si absent */
void dessiner_fond(MLV_Image **cache, const char *chemin, int largeur, int hauteur) {
    MLV_clear_window(MLV_COLOR_BLACK);
    if (cache != NULL) {
        if (*cache == NULL) {
            *cache = charger_asset(chemin, largeur, hauteur);
        }
        if (*cache != NULL) {
            MLV_draw_image(*cache, 0, 0);
        } else {
            MLV_clear_window(MLV_rgba(20, 35, 65, 255));
        }
    } else {
        MLV_clear_window(MLV_rgba(20, 35, 65, 255));
    }
}

/* Libere les images du jeu. */
void affichage_fermer(void) {
    liberer_asset(&g_assets.img_solide);
    liberer_asset(&g_assets.img_dest);
    liberer_asset(&g_assets.img_sol);
    liberer_asset(&g_assets.img_bombe);
    liberer_asset(&g_assets.img_flamme);
    liberer_asset(&g_assets.img_joueur);
    liberer_asset(&g_assets.img_b_bombe);
    liberer_asset(&g_assets.img_b_patins);
    liberer_asset(&g_assets.img_b_flamme);
    liberer_asset(&g_assets.img_menu_scores);
    liberer_asset(&g_assets.img_menu_principale);
    liberer_asset(&g_assets.img_menu_pause);
    liberer_asset(&g_assets.img_menu_victoire);
    liberer_asset(&g_assets.img_menu_defaite);
    liberer_asset(&g_assets.img_menu_sauvegardes);
    g_assets.chargees = 0;
}

/* Dessine une case du plateau. */
void dessiner_case(const Plateau *p, int l, int c, const Assets *a) {
    int x, y, type;

    x = c * TAILLE_CASE;
    y = l * TAILLE_CASE;
    type = plateau_get(p, l, c);

    if (type == MUR_SOLIDE) {
        if (a->img_solide != NULL) {
            MLV_draw_image(a->img_solide, x, y);
        } else {
            MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(65, 70, 80, 255));
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_BLACK);
        }
    } else if (type == MUR_DESTRUCTIBLE) {
        if (a->img_dest != NULL) {
            MLV_draw_image(a->img_dest, x, y);
        } else {
            MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(145, 95, 45, 255));
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(90, 55, 20, 255));
        }
    } else {
        if (a->img_sol != NULL) {
            MLV_draw_image(a->img_sol, x, y);
        } else {
            MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(45, 110, 55, 255));
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(35, 90, 45, 255));
        }
    }
}

/* Dessine un bonus. */
void dessiner_bonus(TypeBonus tb, int cx, int cy, const Assets *a) {
    int rayon;

    rayon = TAILLE_CASE / 4;
    if (tb == BONUS_BOMBE) {
        if (a->img_b_bombe != NULL) {
            MLV_draw_image(a->img_b_bombe, cx - rayon, cy - rayon);
        } else {
            MLV_draw_filled_circle(cx, cy, rayon, MLV_COLOR_BLUE);
            MLV_draw_text(cx - 4, cy - 6, "B", MLV_COLOR_BLACK);
        }
    } else if (tb == BONUS_PATINS) {
        if (a->img_b_patins != NULL) {
            MLV_draw_image(a->img_b_patins, cx - rayon, cy - rayon);
        } else {
            MLV_draw_filled_circle(cx, cy, rayon, MLV_COLOR_YELLOW);
            MLV_draw_text(cx - 4, cy - 6, "P", MLV_COLOR_BLACK);
        }
    } else {
        if (a->img_b_flamme != NULL) {
            MLV_draw_image(a->img_b_flamme, cx - rayon, cy - rayon);
        } else {
            MLV_draw_filled_circle(cx, cy, rayon, MLV_COLOR_RED);
            MLV_draw_text(cx - 4, cy - 6, "F", MLV_COLOR_BLACK);
        }
    }
}

/* Dessine une bombe. */
void dessiner_bombe(MLV_Image *img, int cx, int cy) {
    int taille;

    taille = TAILLE_CASE - 16;
    if (img != NULL) {
        MLV_draw_image(img, cx - taille / 2, cy - taille / 2);
    } else {
        MLV_draw_filled_circle(cx, cy, TAILLE_CASE / 3, MLV_COLOR_BLACK);
    }
}

/* Dessine une explosion. */
void dessiner_explosion(MLV_Image *img, int x, int y) {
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
void dessiner_joueur(MLV_Image *img, int px, int py, int taille) {
    if (img != NULL) {
        MLV_draw_image(img, px - taille / 2, py - taille / 2);
    } else {
        MLV_draw_filled_circle(px, py, taille / 2, MLV_COLOR_CYAN);
        MLV_draw_circle(px, py, taille / 2, MLV_COLOR_WHITE);
    }
}

/* Convertit un nombre en texte et l'affiche. */
void dessiner_nombre(int x, int y, int valeur) {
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
void dessiner_hud(int largeur_plateau, const Entites *e, int niveau, long temps_ms) {
    int sec;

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

/* Dessine une image complete du jeu. */
void affichage_jeu(const Plateau *p, const Entites *e, int niveau, long temps_ms) {
    int l, c, x, y, cx, cy;
    int taille_j;
    TypeBonus tb;

    charger_assets(&g_assets);
    taille_j = DEMI_JOUEUR * 2;

    MLV_clear_window(MLV_COLOR_BLACK);

    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            x = c * TAILLE_CASE;
            y = l * TAILLE_CASE;
            cx = x + TAILLE_CASE / 2;
            cy = y + TAILLE_CASE / 2;

            dessiner_case(p, l, c, &g_assets);

            tb = bonus_a(e->bonus, l, c);
            if (tb != BONUS_AUCUN) {
                dessiner_bonus(tb, cx, cy, &g_assets);
            }
            if (bombe_presente(e->bombes, l, c)) {
                dessiner_bombe(g_assets.img_bombe, cx, cy);
            }
            if (explosion_presente(e->explosions, l, c)) {
                dessiner_explosion(g_assets.img_flamme, x, y);
            }
        }
    }

    if (e->joueur.vivant) {
        dessiner_joueur(g_assets.img_joueur, (int)e->joueur.x, (int)e->joueur.y, taille_j);
    }
    dessiner_hud(p->colonnes * TAILLE_CASE, e, niveau, temps_ms);
    MLV_actualise_window();
}

/* Affiche une colonne du classement. */
void afficher_colonne_scores(const char *nom_fichier, int x, int en_temps) {
    FILE *f;
    char nom[32];
    int valeur, rang, y, minutes, secondes;
    char texte_secondes[3];

    rang = 1;
    y = 300;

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

    dessiner_fond(&g_assets.img_menu_scores, CHEMIN_IMG_MENU_SCORES, largeur, hauteur);

    gauche = largeur / 2 - 320;
    droite = largeur / 2 + 20;

    MLV_draw_filled_rectangle(gauche, 250, 300, 340, MLV_rgba(12, 22, 42, 240));
    MLV_draw_rectangle(gauche, 250, 300, 340, MLV_COLOR_GOLD);
    MLV_draw_text(gauche + 15, 265, "TOP 10 SCORES", MLV_COLOR_GOLD);
    afficher_colonne_scores(FICHIER_SCORES, gauche + 15, 0);

    MLV_draw_filled_rectangle(droite, 250, 300, 340, MLV_rgba(12, 22, 42, 240));
    MLV_draw_rectangle(droite, 250, 300, 340, MLV_COLOR_GOLD);
    MLV_draw_text(droite + 15, 265, "MEILLEURS TEMPS", MLV_COLOR_GOLD);
    afficher_colonne_scores(FICHIER_TEMPS, droite + 15, 1);

    MLV_draw_filled_rectangle(largeur / 2 - 135, hauteur - 50, 270, 28, MLV_rgba(12, 22, 42, 220));
    MLV_draw_text(largeur / 2 - 115, hauteur - 43, "Cliquez pour revenir au menu", MLV_COLOR_GOLD);

    MLV_actualise_window();
    MLV_wait_mouse(&cx, &cy);
}

/* Nettoie le nom du joueur. */
void nettoyer_nom(char *nom) {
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
void affichage_saisir_nom(int largeur, int hauteur, char *saisie, int taille_max) {
    char *texte;
    int i;

    if (saisie != NULL && taille_max > 1) {
        texte = NULL;
        saisie[0] = '\0';

        dessiner_fond(&g_assets.img_menu_defaite, CHEMIN_IMG_MENU_DEFAITE, largeur, hauteur);

        MLV_draw_filled_rectangle(largeur / 2 - 145, hauteur / 2 - 52,
                                  290, 36, MLV_rgba(12, 22, 42, 220));
        MLV_draw_rectangle(largeur / 2 - 145, hauteur / 2 - 52,
                           290, 36, MLV_COLOR_GOLD);
        MLV_draw_text(largeur / 2 - 110, hauteur / 2 - 42,
                      "Entrez votre nom :", MLV_COLOR_GOLD);

        MLV_wait_input_box(largeur / 2 - 140, hauteur / 2, 280, 30,
                             MLV_COLOR_GOLD, MLV_COLOR_WHITE,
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