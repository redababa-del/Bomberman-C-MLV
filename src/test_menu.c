#include <stdio.h>
#include <MLV/MLV_all.h>
#include "menu.h"

int main(void) {
    int choix;

    MLV_create_window("Test Menu", "Bomberman", 1300, 1100);
    choix = menu_principal(1300, 1100);
    printf("Bouton clique : %d\n", choix);

    /* 1. Test du menu pause (attendu : 5, 6 ou 7) */
    choix = menu_pause(1300, 1100);
    printf("Menu pause : %d\n", choix);

    /* 2. Test ecran fin victoire (attendu : 8 ou 9) */
    choix = ecran_fin(1300, 1100, 1);
    printf("Ecran fin victoire : %d\n", choix);

    /* 3. Test ecran fin defaite (attendu : 9) */
    choix = ecran_fin(1300, 1100, 0);
    printf("Ecran fin defaite : %d\n", choix);

    /* 4. Test choix du slot (attendu : 1 a 4, ou 0 pour Retour) */
    choix = choix_slot(1300, 1100);
    printf("Choix slot : %d\n", choix);

    MLV_free_window();

    return 0;
}
