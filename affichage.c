#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <MLV/MLV_all.h>

#include "affichage.h"
#include "bombe.h"
#include "explosion.h"
#include "bonus.h"
#include "score.h"

/* Dessine une case du plateau : mur solide, mur destructible ou sol */
static void dessiner_case(const Plateau *p, int l, int c,
                          MLV_Image *img_solide, MLV_Image *img_dest, MLV_Image *img_sol) {
    int x;
    int y;
    int type;

    /* Calcule la position en pixels du coin haut-gauche de la case */
    x = c * TAILLE_CASE;
    y = l * TAILLE_CASE;

    /* Recupere le type de la case (mur solide, destructible ou case libre) */
    type = plateau_get(p, l, c);

    if (type == MUR_SOLIDE) {
        /* Affiche l'image si elle est chargee, sinon un rectangle gris de secours */
        if (img_solide != NULL) {
            MLV_draw_image(img_solide, x, y);
        } else {
            MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(65, 70, 80, 255));
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_BLACK);
        }
    } else if (type == MUR_DESTRUCTIBLE) {
        /* Affiche l'image si elle est chargee, sinon un rectangle marron de secours */
        if (img_dest != NULL) {
            MLV_draw_image(img_dest, x, y);
        } else {
            MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(145, 95, 45, 255));
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(90, 55, 20, 255));
        }
    } else {
        /* Case libre (sol) : image si disponible, sinon rectangle vert */
        if (img_sol != NULL) {
            MLV_draw_image(img_sol, x, y);
        } else {
            MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(45, 110, 55, 255));
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(35, 90, 45, 255));
        }
    }
}

/* Dessine un bonus autour du centre (cx, cy) selon son type */
static void dessiner_bonus(TypeBonus tb, int cx, int cy,
                           MLV_Image *img_b, MLV_Image *img_p, MLV_Image *img_f) {
    int rayon;

    /* Rayon correspondant a un quart de case (diametre = demi-case) */
    rayon = TAILLE_CASE / 4;

    if (tb == BONUS_BOMBE) {
        if (img_b != NULL) {
            /* On recule de rayon en x et en y pour centrer autour de (cx, cy) */
            MLV_draw_image(img_b, cx - rayon, cy - rayon);
        } else {
            /* Secours : cercle bleu avec la lettre B */
            MLV_draw_filled_circle(cx, cy, rayon, MLV_COLOR_BLUE);
            MLV_draw_text(cx - 4, cy - 6, "B", MLV_COLOR_BLACK);
        }
    } else if (tb == BONUS_PATINS) {
        if (img_p != NULL) {
            MLV_draw_image(img_p, cx - rayon, cy - rayon);
        } else {
            /* Secours : cercle jaune avec la lettre P */
            MLV_draw_filled_circle(cx, cy, rayon, MLV_COLOR_YELLOW);
            MLV_draw_text(cx - 4, cy - 6, "P", MLV_COLOR_BLACK);
        }
    } else {
        if (img_f != NULL) {
            MLV_draw_image(img_f, cx - rayon, cy - rayon);
        } else {
            /* Secours : cercle rouge avec la lettre F */
            MLV_draw_filled_circle(cx, cy, rayon, MLV_COLOR_RED);
            MLV_draw_text(cx - 4, cy - 6, "F", MLV_COLOR_BLACK);
        }
    }
}

/* Dessine une bombe centree sur (cx, cy) */
static void dessiner_bombe(MLV_Image *img, int cx, int cy) {
    int taille;

    /* On laisse une marge autour de la bombe par rapport a la taille d'une case */
    taille = TAILLE_CASE - 16;

    if (img != NULL) {
        MLV_draw_image(img, cx - taille / 2, cy - taille / 2);
    } else {
        /* Secours : disque noir */
        MLV_draw_filled_circle(cx, cy, TAILLE_CASE / 3, MLV_COLOR_BLACK);
    }
}

/* Dessine une explosion dans la case dont le coin haut-gauche est (x, y) */
static void dessiner_explosion(MLV_Image *img, int x, int y) {
    int marge;

    /* Marge interieure pour ne pas coller aux bords de la case */
    marge = 6;

    if (img != NULL) {
        MLV_draw_image(img, x + marge, y + marge);
    } else {
        /* Secours : carre orange en retirant la marge des deux cotes */
        MLV_draw_filled_rectangle(x + marge, y + marge,
                                  TAILLE_CASE - 2 * marge,
                                  TAILLE_CASE - 2 * marge,
                                  MLV_COLOR_ORANGE);
    }
}

/* Dessine le joueur a sa position en pixels (px, py) */
static void dessiner_joueur(MLV_Image *img, int px, int py) {
    int taille;

    /* Taille prevue pour le sprite du joueur */
    taille = TAILLE_CASE + 14;

    if (img != NULL) {
        MLV_draw_image(img, px - taille / 2, py - taille / 2);
    } else {
        /* Secours : disque cyan avec contour blanc */
        MLV_draw_filled_circle(px, py, TAILLE_CASE / 3, MLV_COLOR_CYAN);
        MLV_draw_circle(px, py, TAILLE_CASE / 3, MLV_COLOR_WHITE);
    }
}

/* Convertit un entier en texte et l'affiche a la position (x, y) */
static void dessiner_nombre(int x, int y, int valeur) {
    char texte[16];
    char chiffres[16];
    int i;
    int k;

    /* Si valeur vaut 0 ou moins, on affiche directement "0" */
    if (valeur <= 0) {
        MLV_draw_text(x, y, "0", MLV_COLOR_WHITE);
    } else {
        /* Extrait chaque chiffre de droite a gauche avec modulo 10 et division par 10 */
        i = 0;
        while (valeur > 0 && i < 15) {
            chiffres[i] = '0' + (valeur % 10);
            valeur = valeur / 10;
            i++;
        }

        /* Replace les chiffres dans l'ordre normal de gauche a droite */
        k = 0;
        while (i > 0) {
            i--;
            texte[k] = chiffres[i];
            k++;
        }

        /* Termine la chaine de caracteres par '\0' */
        texte[k] = '\0';

        /* Affiche le texte a l'ecran */
        MLV_draw_text(x, y, texte, MLV_COLOR_WHITE);
    }
}

/* Dessine la barre d'informations en haut de l'ecran */
static void dessiner_hud(int largeur_plateau, const Entites *e, int niveau, long temps_ms) {
    int sec;

    /* Convertit les millisecondes en secondes entieres */
    sec = temps_ms / 1000L;
    if (sec < 0) {
        sec = 0;
    }

    /* Fond sombre en haut de l'ecran */
    MLV_draw_filled_rectangle(0, 0, largeur_plateau, 26, MLV_rgba(15, 25, 45, 220));

    /* Affichage des informations du joueur et de la partie */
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

/* Dessine une image complete du jeu */
void affichage_jeu(const Plateau *p, const Entites *e, int niveau, long temps_ms) {
    int l;
    int c;
    int x;
    int y;
    int cx;
    int cy;
    int taille_b;
    int taille_j;
    TypeBonus tb;
    MLV_Image *img_solide;
    MLV_Image *img_dest;
    MLV_Image *img_sol;
    MLV_Image *img_bombe;
    MLV_Image *img_flamme;
    MLV_Image *img_joueur;
    MLV_Image *img_b_bombe;
    MLV_Image *img_b_patins;
    MLV_Image *img_b_flamme;

    taille_b = (TAILLE_CASE / 4) * 2;
    taille_j = TAILLE_CASE + 14;

    /* Nettoie la fenetre avant de redessiner la nouvelle image */
    MLV_clear_window(MLV_COLOR_BLACK);

    /* Charge et redimensionne les images une seule fois pour cette frame */
    img_solide = MLV_load_image("assets/BLOC_INDESTRUCTIBLE.png");
    if (img_solide != NULL) {
        MLV_resize_image_with_proportions(img_solide, TAILLE_CASE, TAILLE_CASE);
    }

    img_dest = MLV_load_image("assets/BLOC_DESTRUCTIBLE.png");
    if (img_dest != NULL) {
        MLV_resize_image_with_proportions(img_dest, TAILLE_CASE, TAILLE_CASE);
    }

    img_sol = MLV_load_image("assets/BLOC_VERT.png");
    if (img_sol != NULL) {
        MLV_resize_image_with_proportions(img_sol, TAILLE_CASE, TAILLE_CASE);
    }

    img_bombe = MLV_load_image("assets/BOMBE.png");
    if (img_bombe != NULL) {
        MLV_resize_image_with_proportions(img_bombe, TAILLE_CASE - 16, TAILLE_CASE - 16);
    }

    img_flamme = MLV_load_image("assets/FLAMME.png");
    if (img_flamme != NULL) {
        MLV_resize_image_with_proportions(img_flamme, TAILLE_CASE - 12, TAILLE_CASE - 12);
    }

    img_joueur = MLV_load_image("assets/BOMBER_MAN_2.png");
    if (img_joueur != NULL) {
        MLV_resize_image_with_proportions(img_joueur, taille_j, taille_j);
    }

    img_b_bombe = MLV_load_image("assets/BONUS_BOMBE.png");
    if (img_b_bombe != NULL) {
        MLV_resize_image_with_proportions(img_b_bombe, taille_b, taille_b);
    }

    img_b_patins = MLV_load_image("assets/BONUS_PATTINS.png");
    if (img_b_patins != NULL) {
        MLV_resize_image_with_proportions(img_b_patins, taille_b, taille_b);
    }

    img_b_flamme = MLV_load_image("assets/BONUS_FLAMME.png");
    if (img_b_flamme != NULL) {
        MLV_resize_image_with_proportions(img_b_flamme, taille_b, taille_b);
    }

    /* Parcourt toutes les lignes puis toutes les colonnes du plateau */
    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            /* Coin haut-gauche et centre de la case courante */
            x = c * TAILLE_CASE;
            y = l * TAILLE_CASE;
            cx = x + TAILLE_CASE / 2;
            cy = y + TAILLE_CASE / 2;

            /* Dessine la case */
            dessiner_case(p, l, c, img_solide, img_dest, img_sol);

            /* Dessine un bonus present sur cette case */
            tb = bonus_a(e->bonus, l, c);
            if (tb != BONUS_AUCUN) {
                dessiner_bonus(tb, cx, cy, img_b_bombe, img_b_patins, img_b_flamme);
            }

            /* Dessine une bombe presente sur cette case */
            if (bombe_presente(e->bombes, l, c)) {
                dessiner_bombe(img_bombe, cx, cy);
            }

            /* Dessine une explosion presente sur cette case */
            if (explosion_presente(e->explosions, l, c)) {
                dessiner_explosion(img_flamme, x, y);
            }
        }
    }

    /* Dessine le joueur s'il est vivant */
    if (e->joueur.vivant) {
        dessiner_joueur(img_joueur, e->joueur.x, e->joueur.y);
    }

    /* Libere toutes les images chargees  */
    if (img_solide != NULL) {
        MLV_free_image(img_solide);
    }
    if (img_dest != NULL) {
        MLV_free_image(img_dest);
    }
    if (img_sol != NULL) {
        MLV_free_image(img_sol);
    }
    if (img_bombe != NULL) {
        MLV_free_image(img_bombe);
    }
    if (img_flamme != NULL) {
        MLV_free_image(img_flamme);
    }
    if (img_joueur != NULL) {
        MLV_free_image(img_joueur);
    }
    if (img_b_bombe != NULL) {
        MLV_free_image(img_b_bombe);
    }
    if (img_b_patins != NULL) {
        MLV_free_image(img_b_patins);
    }
    if (img_b_flamme != NULL) {
        MLV_free_image(img_b_flamme);
    }

    /* Dessine le HUD en haut et met a jour la fenetre a l'ecran */
    dessiner_hud(p->colonnes * TAILLE_CASE, e, niveau, temps_ms);
    MLV_actualise_window();
}

/* Lit un fichier texte (nom puis entier) et affiche une colonne */
static void afficher_colonne_fichier(const char *nom_fichier, int x, int est_temps) {
    FILE *f;
    char nom[32];
    int valeur;
    int rang;
    int y;
    int sec;

    rang = 1;
    y = 200;

    /* Ouvre le fichier en lecture seule */
    f = fopen(nom_fichier, "r");

    if (f == NULL) {
        /* Affiche un message si le fichier n'existe pas */
        if (est_temps) {
            MLV_draw_text(x, y, "Aucun temps enregistre.", MLV_COLOR_WHITE);
        } else {
            MLV_draw_text(x, y, "Aucun score enregistre.", MLV_COLOR_WHITE);
        }
    } else {
        /* Lit jusqu'a 10 lignes contenant un nom et un entier */
        while (rang <= 10 && fscanf(f, "%s %d", nom, &valeur) == 2) {
            dessiner_nombre(x, y, rang);
            MLV_draw_text(x + 25, y, nom, MLV_COLOR_WHITE);

            if (est_temps) {
                /* Convertit des millisecondes en secondes */
                sec = valeur / 1000;
                dessiner_nombre(x + 175, y, sec);
                MLV_draw_text(x + 230, y, "s", MLV_COLOR_GOLD);
            } else {
                /* Affiche directement le score en points */
                dessiner_nombre(x + 175, y, valeur);
                MLV_draw_text(x + 230, y, "pts", MLV_COLOR_GOLD);
            }

            /* Passe a la ligne suivante vers le bas */
            y = y + 28;
            rang++;
        }

        /* Si aucune ligne valide n'a ete lue */
        if (rang == 1) {
            MLV_draw_text(x, y, "Aucune donnee.", MLV_COLOR_WHITE);
        }

        /* Ferme le fichier */
        fclose(f);
    }
}

/* Affiche les meilleurs scores et temps puis attend un clic souris */
void affichage_meilleurs_scores(int largeur, int hauteur) {
    int cx;
    int cy;
    int g;
    int d;
    MLV_Image *fond;

    /* Charge l'image de fond */
    fond = MLV_load_image("assets/image_scores.jpg");
    if (fond != NULL) {
        MLV_resize_image_with_proportions(fond, largeur, hauteur);
        MLV_draw_image(fond, 0, 0);
        MLV_free_image(fond);
    } else {
        MLV_clear_window(MLV_rgba(20, 35, 65, 255));
    }

    /* Abscisse gauche des deux cadres (scores a gauche, temps a droite) */
    g = largeur / 2 - 320;
    d = largeur / 2 + 20;

    MLV_draw_filled_rectangle(g, 150, 300, 340, MLV_rgba(12, 22, 42, 210));
    MLV_draw_rectangle(g, 150, 300, 340, MLV_COLOR_GOLD);

    MLV_draw_filled_rectangle(d, 150, 300, 340, MLV_rgba(12, 22, 42, 210));
    MLV_draw_rectangle(d, 150, 300, 340, MLV_COLOR_GOLD);

    /* Remplit les deux colonnes a partir des fichiers texte */
    MLV_draw_text(g + 15, 165, "TOP 10 SCORES", MLV_COLOR_GOLD);
    afficher_colonne_fichier("scores.txt", g + 15, 0);

    MLV_draw_text(d + 15, 165, "TOP 10 MEILLEURS TEMPS", MLV_COLOR_GOLD);
    afficher_colonne_fichier("temps.txt", d + 15, 1);

    /* Indication de retour au menu */
    MLV_draw_filled_rectangle(largeur / 2 - 135, hauteur - 50, 270, 28, MLV_rgba(12, 22, 42, 220));
    MLV_draw_text(largeur / 2 - 115, hauteur - 43, "Cliquez pour revenir au menu", MLV_COLOR_GOLD);

    /* Met a jour l'ecran et attend un clic */
    MLV_actualise_window();
    MLV_wait_mouse(&cx, &cy);
}

/* Remplace un nom vide par "Joueur" et change les espaces en '_' */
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

/* Affiche une boite de saisie pour recuperer le nom du joueur */
void affichage_saisir_nom(int largeur, int hauteur, char *saisie, int taille_max) {
    char *texte;
    int i;

    if (saisie != NULL && taille_max > 1) {
        texte = NULL;
        saisie[0] = '\0';

        MLV_clear_window(MLV_rgba(20, 35, 65, 255));
        MLV_draw_text(largeur / 2 - 110, hauteur / 2 - 40, "Entrez votre nom :", MLV_COLOR_GOLD);

        /* Ouvre la boite de saisie MLV */
        MLV_wait_input_box(
            largeur / 2 - 140, hauteur / 2, 280, 30,
            MLV_COLOR_GOLD, MLV_COLOR_WHITE, MLV_rgba(12, 22, 42, 240),
            "Nom : ", &texte
        );

        /* Copie la saisie de maniere bornee puis libere le tampon renvoye par MLV */
        if (texte != NULL) {
            i = 0;
            while (i < taille_max - 1 && texte[i] != '\0') {
                saisie[i] = texte[i];
                i++;
            }
            saisie[i] = '\0';
            free(texte);
        }

        /* Nettoie le nom */
        nettoyer_nom(saisie);
    }
}