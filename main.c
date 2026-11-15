#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <MLV/MLV_all.h>

/* Inclusion des modules de la Personne A */
#include "plateau.h"
#include "niveau.h"
#include "temps.h"

<<<<<<< HEAD
#define DELAI_IMAGE_MS 16 /* Pour viser environ 60 images par seconde */
=======
#define TAILLE_CASE 40 // Chaque case fera 40x40 pixels

void afficher_plateau_mlv(Plateau *p) {
    // Création de la fenêtre
    MLV_create_window("Bomberman - Test Plateau", "Bomberman",
                      p->colonnes * TAILLE_CASE,
                      p->lignes * TAILLE_CASE);

    // Dessin des cases
    for (int l = 0; l < p->lignes; l++) {
        for (int c = 0; c < p->colonnes; c++) {
            int x = c * TAILLE_CASE;
            int y = l * TAILLE_CASE;
            TypeCase t = plateau_get(p, l, c);

            if (t == MUR_SOLIDE) {
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_DARK_GREY);
            } else if (t == MUR_DESTRUCTIBLE) {
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_BROWN);
            } else {
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_DARK_GREEN);
            }

            // Bordure noire
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_BLACK);
        }
    }

    MLV_actualise_window();
    MLV_wait_seconds(40); // On laisse la fenêtre ouverte 40 secondes
    MLV_free_window();
}
>>>>>>> e25c69e70db39de1a4684db8c8036af306534f3d

int main(void) {
    /* 1. Déclaration de TOUTES les variables en début de fonction (Norme C89) */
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
        MLV_create_window("Bomberman", "Bomberman", 800, 600);
    }

    /* 3. La boucle de jeu imposée par l'énoncé */
    while (continuer) {
        /* Temps de début d'image */
        clock_gettime(CLOCK_REALTIME, &debut);

<<<<<<< HEAD
        /* A. Au plus un événement clavier par image (Personne B) */
        if (MLV_get_keyboard_state(MLV_KEYBOARD_ESCAPE) == MLV_PRESSED) {
            continuer = 0;
        }

        /* B. Mise à jour, déplacements, bombes et collisions (Personne B) */
        /* joueur_mettre_a_jour(...); */
        
        /* C. Affichage (Personne C) */
        MLV_clear_window(MLV_COLOR_BLACK);
        /* affichage_dessiner_plateau(&p); */
        
        /* Un seul actualise par image */
        MLV_actualise_window();

        /* D. Temps de fin et attente */
        clock_gettime(CLOCK_REALTIME, &fin);
        
        /* Calcul de la durée de l'image en millisecondes */
        duree_ms = (fin.tv_sec - debut.tv_sec) * 1000 + 
                   (fin.tv_nsec - debut.tv_nsec) / 1000000;

        /* Si l'image a été calculée trop vite, on attend */
        if (duree_ms < DELAI_IMAGE_MS) {
            MLV_wait_milliseconds(DELAI_IMAGE_MS - duree_ms);
        }
    }

    if (statut == EXIT_SUCCESS) {
        MLV_free_window();
    }

    /* 4. Un seul return / exit à la fin */
    exit(statut);
    return statut;
}
=======
    plateau_liberer(&p);

    return 0;
}
>>>>>>> e25c69e70db39de1a4684db8c8036af306534f3d
