#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <MLV/MLV_all.h>

/* Inclusion des modules de la Personne A */
#include "plateau.h"
#include "niveau.h"
#include "temps.h"

#define DELAI_IMAGE_MS 16 /* Pour viser environ 60 images par seconde */
#define TAILLE_CASE 100   /* Chaque case fera 100x100 pixels */

/* Fonction d'affichage du plateau par MLV - reservee a la Personne C par la suite */
void afficher_plateau_mlv(Plateau *p) {
    int l, c, x, y;
    TypeCase t;

    /* Dessin des cases */
    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            x = c * TAILLE_CASE;
            y = l * TAILLE_CASE;
            t = plateau_get(p, l, c);

            if (t == MUR_SOLIDE) {
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_DARK_GREY);
            } else if (t == MUR_DESTRUCTIBLE) {
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_BROWN);
            } else {
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_DARK_GREEN);
            }

            /* Bordure noire */
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_BLACK);
        }
    }
}

int main(void) {
    /* 1. Declaration de TOUTES les variables en debut de fonction (Norme C89) */
    int statut;
    int continuer;
    Plateau p;
    Position depart;
    struct timespec debut, fin;
    long duree_ms;

    /* 2. Initialisations */
    statut = EXIT_SUCCESS;
    continuer = 1;

    /* Initialisation du plateau (sans malloc, selon le contrat du PDF) */
    plateau_init(&p, NIVEAU_LIGNES, NIVEAU_COLONNES);

    /* Chargement du niveau 1 (fixe) */
    if (!niveau_charger(&p, 1, &depart)) {
        printf("Erreur lors du chargement du niveau 1.\n");
        statut = EXIT_FAILURE;
        continuer = 0;
    }

    if (continuer) {
        MLV_create_window("Bomberman", "Bomberman", 
                          p.colonnes * TAILLE_CASE, 
                          p.lignes * TAILLE_CASE);
    }

    /* 3. La boucle de jeu imposee par l'enonce */
    while (continuer) {
        /* Temps de debut d'image */
        clock_gettime(CLOCK_REALTIME, &debut);

        /* A. Au plus un evenement clavier par image (Personne B) */
        if (MLV_get_keyboard_state(MLV_KEYBOARD_ESCAPE) == MLV_PRESSED) {
            continuer = 0;
        }

        /* B. Mise a jour, deplacements, bombes et collisions (Personne B) */
        /* joueur_mettre_a_jour(...); */
        
        /* C. Affichage (Personne C) */
        MLV_clear_window(MLV_COLOR_BLACK);
        afficher_plateau_mlv(&p);
        
        /* Un seul actualise par image */
        MLV_actualise_window();

        /* D. Temps de fin et attente */
        clock_gettime(CLOCK_REALTIME, &fin);
        
        /* Calcul de la duree de l'image en millisecondes */
        duree_ms = (fin.tv_sec - debut.tv_sec) * 1000 + 
                   (fin.tv_nsec - debut.tv_nsec) / 1000000;

        /* Si l'image a ete calculee trop vite, on attend */
        if (duree_ms < DELAI_IMAGE_MS) {
            MLV_wait_milliseconds(DELAI_IMAGE_MS - duree_ms);
        }
    }

    if (statut == EXIT_SUCCESS) {
        MLV_free_window();
    }
    
    /* 4. Un seul return a la fin */
    return statut;
}