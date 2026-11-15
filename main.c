#include <stdio.h>
#include <MLV/MLV_all.h>
#include "plateau.h"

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

int main(void) {
    Plateau p;

    if (!plateau_creer(&p, 11, 13)) {
        printf("Erreur d'allocation memoire.\n");
        return 1;
    }

    plateau_poser_bordure_et_piliers(&p);
    plateau_set(&p, 1, 3, MUR_DESTRUCTIBLE);
    plateau_set(&p, 3, 1, MUR_DESTRUCTIBLE);

    // C'est cette fonction qui ouvre la vraie fenêtre !
    afficher_plateau_mlv(&p);

    while (MLV_get_event(NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL) != MLV_WINDOW_CLOSED){}

    plateau_liberer(&p);

    return 0;
}
