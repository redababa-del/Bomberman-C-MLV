#include <MLV/MLV_all.h>
#include "menu.h"

static void dessiner_bouton(int x, int y, int largeur, int hauteur,
                            const char *texte) {
    int largeur_txt;
    int hauteur_txt;
    int pos_x;
    int pos_y;

    /* 1. Dessiner le fond bleu nuit semi-transparent et le contour dore */
    MLV_draw_filled_rectangle(x, y, largeur, hauteur, MLV_rgba(20, 35, 65, 220));
    MLV_draw_rectangle(x, y, largeur, hauteur, MLV_COLOR_GOLD);

    /* 2. Recuperer les dimensions en pixels du mot texte */
    MLV_get_size_of_text(texte, &largeur_txt, &hauteur_txt);

    /* 3. Position pour centrer le texte dans le cadre largeur x hauteur */
    pos_x = x + (largeur - largeur_txt) / 2;
    pos_y = y + (hauteur - hauteur_txt) / 2;

    /* 4. Ecrire le texte centre en dore */
    MLV_draw_text(pos_x, pos_y, texte, MLV_COLOR_GOLD);
}

static int clic_dans_bouton(int clic_x, int clic_y, int x, int y, int largeur,
                            int hauteur) {
    int res;

    /* Verification que le point (clic_x, clic_y) est dans les bornes du rectangle */
    if (clic_x >= x && clic_x <= x + largeur
        && clic_y >= y && clic_y <= y + hauteur) {
        res = 1;
    } else {
        res = 0;
    }

    return res;
}

int menu_principal(int largeur, int hauteur) {
    int choix;
    int clic_x;
    int clic_y;
    int bouton_x, y1, y2, y3, y4;
    MLV_Image *image;

    /* 1. Calcul de placement (boutons de 200x50 centres) */
    /* Pour avoir la meme marge a gauche et a droite, on divise ce vide par deux */
    bouton_x = (largeur - 200) / 2;

    /* Hauteur totale = 4 boutons (200 px) + 3 espaces (60 px) = 260 px */
    /* Chaque bouton suivant est decale de 70 px (50 px de bouton + 20 px d'espace) */
    y1 = (hauteur - 260) / 2;
    y2 = y1 + 70;
    y3 = y2 + 70;
    y4 = y3 + 70;

    /* 2. Dessin de l'ecran */
    /* Efface la fenetre avant de dessiner pour eviter les restes de l'ecran precedent */
    MLV_clear_window(MLV_COLOR_BLACK);

    /* Chargement et redimensionnement de l'image en gardant les proportions */
    image = MLV_load_image("assets/image.jpg");
    if (image != NULL) {
        MLV_resize_image_with_proportions(image, largeur, hauteur);
        MLV_draw_image(image, 0, 0);
        MLV_free_image(image);
    } else {
        MLV_clear_window(MLV_COLOR_DARK_GRAY);
    }

    dessiner_bouton(bouton_x, y1, 200, 50, "Nouvelle partie");
    dessiner_bouton(bouton_x, y2, 200, 50, "Charger partie");
    dessiner_bouton(bouton_x, y3, 200, 50, "Meilleurs scores");
    dessiner_bouton(bouton_x, y4, 200, 50, "Quitter");
    MLV_actualise_window();

    /* 3. Attente d'un clic valide */
    choix = 0;
    while (choix == 0) {
        MLV_wait_mouse(&clic_x, &clic_y);
        if (clic_dans_bouton(clic_x, clic_y, bouton_x, y1, 200, 50)) {
            choix = MENU_NOUVELLE_PARTIE;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y2, 200, 50)) {
            choix = MENU_CHARGER_PARTIE;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y3, 200, 50)) {
            choix = MENU_MEILLEURS_SCORES;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y4, 200, 50)) {
            choix = MENU_QUITTER;
        }
    }

    return choix;
}


int menu_pause(int largeur, int hauteur) {
    int choix;
    int clic_x;
    int clic_y;
    int bouton_x, y1, y2, y3;
    MLV_Image *image;

    /* Pour avoir la meme marge a gauche et a droite, on divise ce vide par deux */
    bouton_x = (largeur - 200) / 2;

    y1 = (hauteur - 190) / 2;
    y2 = y1 + 70;
    y3 = y2 + 70;

    /* 2. Dessin de l'ecran */
    /* Chargement et redimensionnement de l'image en gardant les proportions */
    image = MLV_load_image("assets/image_pause.jpg");
    if (image != NULL) {
        MLV_resize_image_with_proportions(image, largeur, hauteur);
        MLV_draw_image(image, 0, 0);
        MLV_free_image(image);
    } else {
        MLV_clear_window(MLV_COLOR_DARK_GRAY);
    }

    dessiner_bouton(bouton_x, y1, 200, 50, "Reprendre");
    dessiner_bouton(bouton_x, y2, 200, 50, "Sauvegarder");
    dessiner_bouton(bouton_x, y3, 200, 50, "Menu principal");
    MLV_actualise_window();

    /* 3. Attente d'un clic valide */
    choix = 0;
    while (choix == 0) {
        MLV_wait_mouse(&clic_x, &clic_y);
        if (clic_dans_bouton(clic_x, clic_y, bouton_x, y1, 200, 50)) {
            choix = MENU_PAUSE_REPRENDRE;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y2, 200, 50)) {
            choix = MENU_PAUSE_SAUVEGARDER;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y3, 200, 50)) {
            choix = MENU_PAUSE_REVENIR_MENU_PRINCIPAL;
        }
    }

    return choix;
}

int ecran_fin(int largeur, int hauteur, int gagne) {
    int choix;
    int clic_x;
    int clic_y;
    int bouton_x, y1, y2;
    MLV_Image *image;

    /* y2 = 0 pour que ca ne signale pas que y2 reste non initialisee
       dans le cas de defaite. */
    y2 = 0;

    /* Pour avoir la meme marge a gauche et a droite, on divise ce vide par deux */
    bouton_x = (largeur - 200) / 2;

    if (gagne != 0) {
        y1 = (hauteur / 2) + 20;
        y2 = y1 + 70;
        image = MLV_load_image("assets/image_victoire.jpg");
        if (image != NULL) {
            MLV_resize_image_with_proportions(image, largeur, hauteur);
            MLV_draw_image(image, 0, 0);
            MLV_free_image(image);
        } else {
            MLV_clear_window(MLV_COLOR_DARK_GRAY);
        }

        dessiner_bouton(bouton_x, y1, 200, 50, "Niveau suivant");
        dessiner_bouton(bouton_x, y2, 200, 50, "Menu principal");
        MLV_actualise_window();
    } else {
        y1 = (hauteur - 50) / 2;
        image = MLV_load_image("assets/image_defaite.jpg");
        if (image != NULL) {
            MLV_resize_image_with_proportions(image, largeur, hauteur);
            MLV_draw_image(image, 0, 0);
            MLV_free_image(image);
        } else {
            MLV_clear_window(MLV_COLOR_DARK_GRAY);
        }

        dessiner_bouton(bouton_x, y1, 200, 50, "Menu principal");
        MLV_actualise_window();
    }

    choix = 0;
    while (choix == 0) {
        MLV_wait_mouse(&clic_x, &clic_y);
        if (gagne != 0) {
            if (clic_dans_bouton(clic_x, clic_y, bouton_x, y1, 200, 50)) {
                choix = MENU_FIN_NIVEAU_SUIVANT;
            } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y2, 200, 50)) {
                choix = MENU_FIN_MENU_PRINCIPAL;
            }
        } else {
            if (clic_dans_bouton(clic_x, clic_y, bouton_x, y1, 200, 50)) {
                choix = MENU_FIN_MENU_PRINCIPAL;
            }
        }
    }

    return choix;
}

int choix_slot(int largeur, int hauteur) {
    int choix;
    int clic_x;
    int clic_y;
    int bouton_x, y1, y2, y3, y4, y5;
    MLV_Image *image;

    /* Pour avoir la meme marge a gauche et a droite, on divise ce vide par deux */
    bouton_x = (largeur - 200) / 2;

    y1 = (hauteur - 330) / 2;
    y2 = y1 + 70;
    y3 = y2 + 70;
    y4 = y3 + 70;
    y5 = y4 + 70;

    /* 2. Dessin de l'ecran */
    /* Chargement et redimensionnement de l'image en gardant les proportions */
    image = MLV_load_image("assets/image_sauvegardes.jpg");
    if (image != NULL) {
        MLV_resize_image_with_proportions(image, largeur, hauteur);
        MLV_draw_image(image, 0, 0);
        MLV_free_image(image);
    } else {
        MLV_clear_window(MLV_COLOR_DARK_GRAY);
    }

    dessiner_bouton(bouton_x, y1, 200, 50, "Emplacement 1");
    dessiner_bouton(bouton_x, y2, 200, 50, "Emplacement 2");
    dessiner_bouton(bouton_x, y3, 200, 50, "Emplacement 3");
    dessiner_bouton(bouton_x, y4, 200, 50, "Emplacement 4");
    dessiner_bouton(bouton_x, y5, 200, 50, "Retour");
    MLV_actualise_window();

    /* 3. Attente d'un clic valide */
    choix = -1;
    while (choix == -1) {
        MLV_wait_mouse(&clic_x, &clic_y);
        if (clic_dans_bouton(clic_x, clic_y, bouton_x, y1, 200, 50)) {
            choix = 1;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y2, 200, 50)) {
            choix = 2;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y3, 200, 50)) {
            choix = 3;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y4, 200, 50)) {
            choix = 4;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y5, 200, 50)) {
            choix = MENU_ANNULER;
        }
    }

    return choix;
}

/* Demande confirmation avant d'ecraser une sauvegarde existante */
/* Retourne 1 si l'utilisateur confirme, 0 s'il refuse */
int confirmer_ecrasement(int largeur, int hauteur) {
    int choix, clic_x, clic_y;
    int bouton_x, y_oui, y_non;

    /* Centre les deux boutons horizontalement  */
    bouton_x = (largeur - 200) / 2;

    /* Place les deux boutons l'un sous l'autre sous le message */
    y_oui = hauteur / 2;
    y_non = y_oui + 70;

    /* Fond sombre et message d'avertissement */
    MLV_clear_window(MLV_COLOR_DARK_GRAY);
    MLV_draw_text(largeur / 2 - 175, hauteur / 2 - 50,
                  "Une sauvegarde existe deja. L'ecraser ?",
                  MLV_COLOR_GOLD);

    /* Dessine les deux boutons et met a jour la fenetre */
    dessiner_bouton(bouton_x, y_oui, 200, 50, "Oui");
    dessiner_bouton(bouton_x, y_non, 200, 50, "Non");
    MLV_actualise_window();

    /* Attend un clic sur l'un des deux boutons */
    choix = -1;
    while (choix == -1) {
        MLV_wait_mouse(&clic_x, &clic_y);
        if (clic_dans_bouton(clic_x, clic_y, bouton_x, y_oui, 200, 50)) {
            choix = 1;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y_non, 200, 50)) {
            choix = 0;
        }
    }

    return choix;
}


