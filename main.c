#include <stdio.h>
#include <MLV/MLV_all.h>
#include "types.h"
#include "temps.h"

int main(void) {
    struct timespec debut, fin, precedent;
    int quitter = 0;
    double dt;
    double duree_frame;
    double chrono = 0.0;
    char texte[64];

    MLV_Keyboard_button touche;
    MLV_Button_state etat_touche;
    MLV_Event evenement;

    MLV_create_window("Bomberman", "Bomberman", LARGEUR_FENETRE, HAUTEUR_FENETRE);
    temps_capturer(&precedent);

    /* Boucle de jeu image par image */
    while (!quitter) {
        /* 1. Temps au debut de l'image */
        temps_capturer(&debut);
        dt = temps_ecoule_sec(precedent, debut);
        precedent = debut;
        if (dt > 0.1) {
            dt = 0.1;
        }

        /* 2. Affichage (un seul MLV_actualise_window par image) */
        MLV_clear_window(MLV_COLOR_BLACK);
        sprintf(texte, "Temps : %.2f s (Echap pour quitter)", chrono);
        MLV_draw_text(20, 20, texte, MLV_COLOR_WHITE);
        MLV_actualise_window();

        /* 3. Au plus un evenement clavier par image */
        evenement = MLV_get_event(
            &touche, NULL, NULL,
            NULL, NULL,
            NULL, NULL, NULL,
            &etat_touche
        );

        /* 4. Resolution de l'evenement */
        if (evenement == MLV_KEY && etat_touche == MLV_PRESSED &&
            touche == MLV_KEYBOARD_ESCAPE) {
            quitter = 1;
        }

        /* 5. Mise a jour du jeu (test temporaire) */
        chrono += dt;

        /* 6. Resolution des collisions (a venir) */

        /* 7. Temps en fin d'image et attente si trop rapide */
        temps_capturer(&fin);
        duree_frame = temps_ecoule_sec(debut, fin);
        temps_attendre_sec(DUREE_IMAGE - duree_frame);
    }

    MLV_free_window();
    return 0;
}