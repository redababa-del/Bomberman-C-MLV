#include <stdio.h>
#include <stdlib.h>
#include <MLV/MLV_all.h>

#include "plateau.h"

#define TAILLE_CASE 80 /* Chaque case fera 80x80 pixels */

/* Dessine le plateau dans une nouvelle fenêtre MLV. */
void afficher_plateau_mlv(Plateau *p) {
    /* Création de la fenêtre */
    MLV_create_window("Bomberman - Test Plateau", "Bomberman",
                      p->colonnes * TAILLE_CASE,
                      p->lignes * TAILLE_CASE);

    /* Dessin des cases */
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

            /* Bordure noire */
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_BLACK);
        }
    }

    MLV_actualise_window();
}

/* Appelée quand l'utilisateur clique sur la croix de la fenêtre :
   libère le plateau et la fenêtre, puis quitte le programme. */
void quitter(void *donnees) {
    Plateau *p = (Plateau *)donnees;

    plateau_liberer(p);
    MLV_free_window();
    exit(0);
}

int main(void) {
    Plateau p;

    if (!plateau_creer(&p, 11, 13)) {
        printf("Erreur d'allocation memoire.\n");
        return 1;
    }

    plateau_poser_bordure_et_piliers(&p);
    plateau_set(&p, 1, 3, MUR_DESTRUCTIBLE);
    plateau_set(&p, 3, 1, MUR_DESTRUCTIBLE);

    /* Affichage du plateau (crée la fenêtre) */
    afficher_plateau_mlv(&p);

    /* Fermeture par la croix : appelle quitter() avec le plateau */
    MLV_execute_at_exit(quitter, &p);

    /* Attendre la fermeture de la fenêtre */
    MLV_wait_seconds(3600);
    MLV_free_window();
    plateau_liberer(&p);

    return 0;
}
