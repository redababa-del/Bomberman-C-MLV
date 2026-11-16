#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <MLV/MLV_all.h>

#include "affichage.h"
#include "bombe.h"
#include "explosion.h"
#include "bonus.h"
#include "score.h"

/* Dessine une case du plateau selon son type : mur solide, destructible ou sol */
static void dessiner_case(const Plateau *p, int l, int c) {
    int x;
    int y;
    int type;
    MLV_Image *img;

    /* Calcule la position en pixels du coin haut-gauche de la case (l, c) */
    x = c * TAILLE_CASE;
    y = l * TAILLE_CASE;

    /* Recupere le type de case dans le plateau et initialise le pointeur image */
    type = plateau_get(p, l, c);
    img = NULL;

    if (type == MUR_SOLIDE) {
        /* Charge l'image du mur indestructible */
        img = MLV_load_image("assets/BLOC_INDESTRUCTIBLE.png.png");
        if (img != NULL) {
            /* Redimensionne a la taille d'une case, dessine puis libere l'image */
            MLV_resize_image(img, TAILLE_CASE, TAILLE_CASE);
            MLV_draw_image(img, x, y);
            MLV_free_image(img);
        } else {
            /* Solution de secours si l'image est introuvable : rectangle gris et contour noir */
            MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(65, 70, 80, 255));
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_BLACK);
        }
    } else {
        if (type == MUR_DESTRUCTIBLE) {
            /* Charge l'image du mur destructible */
            img = MLV_load_image("assets/BLOC_DESTRUCTIBLE.png");
            if (img != NULL) {
                /* Redimensionne, dessine puis libere l'image */
                MLV_resize_image(img, TAILLE_CASE, TAILLE_CASE);
                MLV_draw_image(img, x, y);
                MLV_free_image(img);
            } else {
                /* Solution de secours : bloc marron avec contour fonce */
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(145, 95, 45, 255));
                MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(90, 55, 20, 255));
            }
        } else {
            /* Case vide / sol : charge l'image du sol vert */
            img = MLV_load_image("assets/BLOC_VERT.png.png");
            if (img != NULL) {
                /* Redimensionne, dessine puis libere l'image */
                MLV_resize_image(img, TAILLE_CASE, TAILLE_CASE);
                MLV_draw_image(img, x, y);
                MLV_free_image(img);
            } else {
                /* Solution de secours : sol vert et contour vert fonce */
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(45, 110, 55, 255));
                MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(35, 90, 45, 255));
            }
        }
    }
}

/* Dessine un bonus centre en (cx, cy) selon son type */
static void dessiner_bonus(TypeBonus tb, int cx, int cy) {
    int rayon;
    int taille;
    MLV_Color couleur;
    const char *lettre;
    MLV_Image *img;

    /* Calcule le rayon et la taille du sprite a partir de TAILLE_CASE */
    rayon = TAILLE_CASE / 4;
    taille = rayon * 2;
    img = NULL;

    /* Choisit le chemin de l'image correspondant au bonus */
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
        /* MLV_draw_image prend le coin haut-gauche : on decale de -rayon depuis le centre */
        MLV_resize_image(img, taille, taille);
        MLV_draw_image(img, cx - rayon, cy - rayon);
        MLV_free_image(img);
    } else {
        /* Solution de secours : choisit la couleur et l'initiale du bonus */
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

        /* Dessine un disque colore avec une lettre noire au centre */
        MLV_draw_filled_circle(cx, cy, rayon, couleur);
        MLV_draw_text(cx - 4, cy - 6, lettre, MLV_COLOR_BLACK);
    }
}

/* Dessine une bombe centree en (cx, cy) avec son image ou un cercle de secours */
static void dessiner_bombe(MLV_Image *img, int cx, int cy) {
    int taille;
    int coin_x;
    int coin_y;

    /* Laisse une petite marge autour de la bombe dans la case */
    taille = TAILLE_CASE - 16;

    if (img != NULL) {
        /* Centre l'image sur (cx, cy) */
        coin_x = cx - taille / 2;
        coin_y = cy - taille / 2;
        MLV_draw_image(img, coin_x, coin_y);
    } else {
        /* Solution de secours si l'image n'est pas chargee : cercle noir */
        MLV_draw_filled_circle(cx, cy, TAILLE_CASE / 3, MLV_COLOR_BLACK);
    }
}

/* Dessine une explosion sur la case (x, y) avec son image ou un rectangle orange */
static void dessiner_explosion(MLV_Image *img, int x, int y) {
    int marge;

    /* Marge interieure pour eviter de coller exactement au bord de la case */
    marge = 6;

    if (img != NULL) {
        MLV_draw_image(img, x + marge, y + marge);
    } else {
        /* Solution de secours : rectangle orange */
        MLV_draw_filled_rectangle(x + marge, y + marge,
                                  TAILLE_CASE - 2 * marge,
                                  TAILLE_CASE - 2 * marge,
                                  MLV_COLOR_ORANGE);
    }
}

/* Dessine le joueur a sa position en pixels (px, py) */
static void dessiner_joueur(int px, int py) {
    int taille;
    MLV_Image *img;

<<<<<<< HEAD
    rayon = TAILLE_CASE / 3;

    /* Disque cyan avec contour blanc pour bien distinguer le joueur */
    MLV_draw_filled_circle(px, py, rayon, MLV_COLOR_CYAN);
    MLV_draw_circle(px, py, rayon, MLV_COLOR_WHITE);
=======
    taille = TAILLE_CASE + 14;

    img = MLV_load_image("assets/BOMBER_MAN_2.png");
    if (img != NULL) {
        MLV_resize_image(img, taille, taille);
        MLV_draw_image(img, px - taille / 2, py - taille / 2);
        MLV_free_image(img);
    } else {
        MLV_draw_filled_circle(px, py, TAILLE_CASE / 3, MLV_COLOR_CYAN);
        MLV_draw_circle(px, py, TAILLE_CASE / 3, MLV_COLOR_WHITE);
    }
>>>>>>> d2d6d3c08ce7f2da6954aa5e3f2d7463fe333110
}

/* Convertit un entier en chaine de caracteres et l'affiche en (x, y) */
static void dessiner_nombre(int x, int y, int valeur) {
    char texte[16];
    char chiffres[16];
    int i;
    int k;

    /* Remplace une valeur negative par 0 par securite */
    if (valeur < 0) {
        valeur = 0;
    }

    if (valeur == 0) {
        /* Cas zero : affiche directement "0" */
        MLV_draw_text(x, y, "0", MLV_COLOR_WHITE);
    } else {
        /* Extrait chaque chiffre de droite a gauche avec modulo 10 puis division par 10 */
        i = 0;
        while (valeur > 0 && i < 15) {
            chiffres[i] = '0' + (valeur % 10);
            valeur = valeur / 10;
            i++;
        }

        /* Recopie les chiffres dans le bon ordre (de gauche a droite) dans texte */
        k = 0;
        while (i > 0) {
            i--;
            texte[k] = chiffres[i];
            k++;
        }
        /* Ajoute le caractere de fin de chaine '\0' */
        texte[k] = '\0';

        /* Affiche la chaine construite a la position (x, y) */
        MLV_draw_text(x, y, texte, MLV_COLOR_WHITE);
    }
}

/* Dessine la barre d'informations (HUD) en haut de l'ecran */
static void dessiner_hud(int largeur_plateau, const Entites *e, int niveau, long temps_ms) {
    int sec;

    /* Convertit la duree en millisecondes en secondes entieres */
    sec = temps_ms / 1000L;
    if (sec < 0) {
        sec = 0;
    }

    /* Dessine le bandeau sombre en haut de la zone de jeu */
    MLV_draw_filled_rectangle(0, 0, largeur_plateau, 26, MLV_rgba(15, 25, 45, 220));

    /* Affiche chaque etiquette en dore puis sa valeur numerique en blanc */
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
    MLV_Image *img_bombe;
    MLV_Image *img_explosion;

    /* Nettoie toute la fenetre avant de redessiner la frame */
    MLV_clear_window(MLV_COLOR_BLACK);

    /* Charge et redimensionne l'image de bombe une seule fois pour la frame */
    img_bombe = MLV_load_image("assets/BOMBE.png.png");
    if (img_bombe != NULL) {
        MLV_resize_image(img_bombe, TAILLE_CASE - 16, TAILLE_CASE - 16);
    }

    /* Charge et redimensionne l'image d'explosion une seule fois pour la frame */
    img_explosion = MLV_load_image("assets/FLAMME.png.png");
    if (img_explosion != NULL) {
        MLV_resize_image(img_explosion, TAILLE_CASE - 12, TAILLE_CASE - 12);
    }

    /* Parcourt toutes les cases du plateau ligne par ligne, colonne par colonne */
    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            /* Calcule coin haut-gauche (x, y) et centre (cx, cy) de la case */
            x = c * TAILLE_CASE;
            y = l * TAILLE_CASE;
            cx = x + TAILLE_CASE / 2;
            cy = y + TAILLE_CASE / 2;

            /* Dessine la case de base (sol ou mur) */
            dessiner_case(p, l, c);

            /* Dessine un bonus si un bonus est present sur cette case */
            tb = bonus_a(e->bonus, l, c);
            if (tb != BONUS_AUCUN) {
                dessiner_bonus(tb, cx, cy);
            }

            /* Dessine une bombe si une bombe est presente sur cette case */
            if (bombe_presente(e->bombes, l, c)) {
                dessiner_bombe(img_bombe, cx, cy);
            }

            /* Dessine une explosion si une explosion est active sur cette case */
            if (explosion_presente(e->explosions, l, c)) {
                dessiner_explosion(img_explosion, x, y);
            }
        }
    }

    /* Dessine le joueur s'il est toujours vivant */
    if (e->joueur.vivant) {
        dessiner_joueur((int)e->joueur.x, (int)e->joueur.y);
    }

    /* Libere les deux images chargees pour cette frame */
    if (img_bombe != NULL) {
        MLV_free_image(img_bombe);
    }
    if (img_explosion != NULL) {
        MLV_free_image(img_explosion);
    }

    /* Dessine le HUD en haut puis rafraichit l'affichage MLV */
    dessiner_hud(p->colonnes * TAILLE_CASE, e, niveau, temps_ms);
    MLV_actualise_window();
}

/* Affiche les classements des meilleurs scores et meilleurs temps puis attend un clic */
void affichage_meilleurs_scores(int largeur, int hauteur) {
    Classement cl_scores;
    Classement cl_temps;
    char fichier_scores[] = FICHIER_SCORES;
    char fichier_temps[] = FICHIER_TEMPS;
    int i;
    int y;
    int cx;
    int cy;
    int g;
    int d;
    int sec;
    MLV_Image *fond;

    /* Initialise et charge le classement des meilleurs scores */
    classement_init(&cl_scores);
    classement_charger(&cl_scores, fichier_scores, 1);

    /* Initialise et charge le classement des meilleurs temps */
    classement_init(&cl_temps);
    classement_charger(&cl_temps, fichier_temps, 0);

    /* Affiche l'image de fond redimensionnee, ou un fond bleu nuit de secours */
    fond = MLV_load_image("assets/image_scores.jpg");
    if (fond != NULL) {
        MLV_resize_image(fond, largeur, hauteur);
        MLV_draw_image(fond, 0, 0);
        MLV_free_image(fond);
    } else {
        MLV_clear_window(MLV_rgba(20, 35, 65, 255));
    }

    /* Calcule l'abscisse gauche des deux cadres (scores a gauche, temps a droite) */
    g = largeur / 2 - 320;
    d = largeur / 2 + 20;

    /* Dessine les deux panneaux semi-transparents encadres de dore */
    MLV_draw_filled_rectangle(g, 150, 300, 340, MLV_rgba(12, 22, 42, 210));
    MLV_draw_rectangle(g, 150, 300, 340, MLV_COLOR_GOLD);

    MLV_draw_filled_rectangle(d, 150, 300, 340, MLV_rgba(12, 22, 42, 210));
    MLV_draw_rectangle(d, 150, 300, 340, MLV_COLOR_GOLD);

    /* Colonne gauche : meilleurs scores */
    MLV_draw_text(g + 15, 165, "TOP 10 SCORES", MLV_COLOR_GOLD);
    if (cl_scores.nb == 0) {
        MLV_draw_text(g + 15, 200, "Aucun score enregistre.", MLV_COLOR_WHITE);
    } else {
        for (i = 0; i < cl_scores.nb; i++) {
            y = 200 + i * 28;
            dessiner_nombre(g + 15, y, i + 1);
            MLV_draw_text(g + 40, y, cl_scores.liste[i].nom, MLV_COLOR_WHITE);
            dessiner_nombre(g + 190, y, cl_scores.liste[i].valeur);
            MLV_draw_text(g + 245, y, "pts", MLV_COLOR_GOLD);
        }
    }

    /* Colonne droite : meilleurs temps convertis en secondes */
    MLV_draw_text(d + 15, 165, "TOP 10 MEILLEURS TEMPS", MLV_COLOR_GOLD);
    if (cl_temps.nb == 0) {
        MLV_draw_text(d + 15, 200, "Aucun temps enregistre.", MLV_COLOR_WHITE);
    } else {
        for (i = 0; i < cl_temps.nb; i++) {
            y = 200 + i * 28;
            sec = cl_temps.liste[i].valeur / 1000L;
            dessiner_nombre(d + 15, y, i + 1);
            MLV_draw_text(d + 40, y, cl_temps.liste[i].nom, MLV_COLOR_WHITE);
            dessiner_nombre(d + 190, y, sec);
            MLV_draw_text(d + 245, y, "s", MLV_COLOR_GOLD);
        }
    }

    /* Affiche l'indication de retour au menu et attend un clic souris */
    MLV_draw_filled_rectangle(largeur / 2 - 135, hauteur - 50, 270, 28, MLV_rgba(12, 22, 42, 220));
    MLV_draw_text(largeur / 2 - 115, hauteur - 43, "Cliquez pour revenir au menu", MLV_COLOR_GOLD);

    MLV_actualise_window();
    MLV_wait_mouse(&cx, &cy);
}

/* Prepare un nom propre : "Joueur" si vide, et '_' a la place des espaces */
static void nettoyer_nom(char *nom) {
    int i;

    if (nom != NULL) {
        /* Si l'utilisateur n'a rien tape, on met un nom par defaut */
        if (nom[0] == '\0') {
            strcpy(nom, "Joueur");
        }

        /* Remplace chaque espace par un underscore pour garder un seul mot */
        for (i = 0; nom[i] != '\0'; i++) {
            if (nom[i] == ' ') {
                nom[i] = '_';
            }
        }
    }
}

/* Affiche une boite de saisie, recupere le nom du joueur et le nettoie */
void affichage_saisir_nom(int largeur, int hauteur, char *saisie, int taille_max) {
    char *texte;
    int i;

    /* Verifie que le buffer de destination est valide et assez grand */
    if (saisie != NULL && taille_max > 1) {
        texte = NULL;
        saisie[0] = '\0';

        /* Efface l'ecran et affiche la consigne au-dessus de la boite */
        MLV_clear_window(MLV_rgba(20, 35, 65, 255));
        MLV_draw_text(largeur / 2 - 110, hauteur / 2 - 40, "Entrez votre nom :", MLV_COLOR_GOLD);

        /* Ouvre la boite de saisie et attend que l'utilisateur valide */
        MLV_wait_input_box(
            largeur / 2 - 140, hauteur / 2, 280, 30,
            MLV_COLOR_GOLD, MLV_COLOR_WHITE, MLV_rgba(12, 22, 42, 240),
            "Nom : ", &texte
        );

        /* Recopie le texte saisi dans saisie sans depasser taille_max - 1 */
        if (texte != NULL) {
            i = 0;
            while (i < taille_max - 1 && texte[i] != '\0') {
                saisie[i] = texte[i];
                i++;
            }
            saisie[i] = '\0';

            /* Libere la chaine allouee par MLV_wait_input_box */
            free(texte);
        }

        /* Nettoie le nom (valeur par defaut si vide, underscores a la place des espaces) */
        nettoyer_nom(saisie);
    }
}
