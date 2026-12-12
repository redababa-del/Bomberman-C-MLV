#include <stdlib.h>
#include <time.h>
#include <MLV/MLV_all.h>

#include "types.h"
#include "niveau.h"
#include "menu.h"
#include "affichage.h"
#include "jeu.h"

int main(void) {
    int largeur, hauteur, quitter_app, choix_m;
    srand(time(NULL));
    
    /* Calcule la taille de la fenetre. */
    largeur = NIVEAU_COLONNES * TAILLE_CASE;
    hauteur = NIVEAU_LIGNES * TAILLE_CASE;

    MLV_create_window("Bomberman", "Bomberman", largeur, hauteur);

    /* Affiche le menu principal tant que le joueur ne quitte pas. */
    quitter_app = 0;
    while (!quitter_app) {
        choix_m = menu_principal(largeur, hauteur);

        if (choix_m == MENU_QUITTER) {
            quitter_app = 1;
        } else if (choix_m == MENU_MEILLEURS_SCORES) {
            affichage_meilleurs_scores(largeur, hauteur);
        } else if (choix_m == MENU_NOUVELLE_PARTIE) {
            jeu_lancer_partie(largeur, hauteur, 0);
        } else if (choix_m == MENU_CHARGER_PARTIE) {
            jeu_lancer_partie(largeur, hauteur, 1);
        }
    }
    /* Ferme la fenetre avant de quitter. */
    affichage_fermer(); /* Libere les images chargees en memoire. */
    MLV_free_window();  /* Ferme la fenetre du jeu. */
    return 0;
}
