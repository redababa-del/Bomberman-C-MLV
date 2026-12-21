#include <MLV/MLV_all.h>
#include "menu.h"

#define CHEMIN_MENU_PRINCIPAL   "assets/MENU_PRINCIPALE.jpeg"
#define CHEMIN_MENU_PAUSE       "assets/MENU_PAUSE.jpeg"
#define CHEMIN_MENU_VICTOIRE    "assets/MENU_VICTOIRE.jpeg"
#define CHEMIN_MENU_DEFAITE     "assets/MENU_DEFAITE.jpeg"
#define CHEMIN_MENU_SAUVEGARDES "assets/MENU_SAUVEGARDES.jpeg"

#define BOUTON_LARGEUR 300
#define BOUTON_HAUTEUR 70
#define BOUTON_ECART   20
#define BOUTON_PAS     (BOUTON_HAUTEUR + BOUTON_ECART)

static void dessiner_fond(const char *chemin, int largeur, int hauteur) {
    MLV_Image *image;

    MLV_clear_window(MLV_COLOR_BLACK);
    image = MLV_load_image(chemin);
    if (image != NULL) {
        MLV_resize_image(image, largeur, hauteur);
        MLV_draw_image(image, 0, 0);
        MLV_free_image(image);
    } else {
        MLV_clear_window(MLV_COLOR_DARK_GRAY);
    }
}

static void dessiner_bouton(int x, int y, int largeur, int hauteur, const char *texte) {
    int largeur_txt, hauteur_txt, pos_x, pos_y;

    MLV_draw_filled_rectangle(x, y, largeur, hauteur, MLV_rgba(20, 35, 65, 220));
    MLV_draw_rectangle(x, y, largeur, hauteur, MLV_COLOR_GOLD);

    MLV_get_size_of_text(texte, &largeur_txt, &hauteur_txt);
    pos_x = x + (largeur - largeur_txt) / 2;
    pos_y = y + (hauteur - hauteur_txt) / 2;

    MLV_draw_text(pos_x, pos_y, texte, MLV_COLOR_GOLD);
}

static int clic_dans_bouton(int clic_x, int clic_y, int x, int y, int largeur,
                            int hauteur) {
    int res;

    if (clic_x >= x && clic_x <= x + largeur
        && clic_y >= y && clic_y <= y + hauteur) {
        res = 1;
    } else {
        res = 0;
    }
    return res;
}

int menu_principal(int largeur, int hauteur) {
    int choix, clic_x, clic_y, bouton_x, y1, y2, y3, y4;
    int hauteur_bloc;

    bouton_x = (largeur - BOUTON_LARGEUR) / 2;
    hauteur_bloc = 4 * BOUTON_HAUTEUR + 3 * BOUTON_ECART;
    y1 = (hauteur - hauteur_bloc) / 2 - 20;
    y2 = y1 + BOUTON_PAS;
    y3 = y2 + BOUTON_PAS;
    y4 = y3 + BOUTON_PAS;

    dessiner_fond(CHEMIN_MENU_PRINCIPAL, largeur, hauteur);
    dessiner_bouton(bouton_x, y1, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Nouvelle partie");
    dessiner_bouton(bouton_x, y2, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Charger partie");
    dessiner_bouton(bouton_x, y3, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Meilleurs scores");
    dessiner_bouton(bouton_x, y4, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Quitter");
    MLV_actualise_window();

    choix = 0;
    while (choix == 0) {
        MLV_wait_mouse(&clic_x, &clic_y);
        if (clic_dans_bouton(clic_x, clic_y, bouton_x, y1, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = MENU_NOUVELLE_PARTIE;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y2, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = MENU_CHARGER_PARTIE;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y3, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = MENU_MEILLEURS_SCORES;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y4, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = MENU_QUITTER;
        }
    }
    return choix;
}

int menu_pause(int largeur, int hauteur) {
    int choix, clic_x, clic_y, bouton_x, y1, y2, y3;
    int hauteur_bloc;

    bouton_x = (largeur - BOUTON_LARGEUR) / 2;
    hauteur_bloc = 3 * BOUTON_HAUTEUR + 2 * BOUTON_ECART;
    y1 = (hauteur - hauteur_bloc) / 2;
    y2 = y1 + BOUTON_PAS;
    y3 = y2 + BOUTON_PAS;

    dessiner_fond(CHEMIN_MENU_PAUSE, largeur, hauteur);
    dessiner_bouton(bouton_x, y1, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Reprendre");
    dessiner_bouton(bouton_x, y2, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Sauvegarder");
    dessiner_bouton(bouton_x, y3, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Menu principal");
    MLV_actualise_window();

    choix = 0;
    while (choix == 0) {
        MLV_wait_mouse(&clic_x, &clic_y);
        if (clic_dans_bouton(clic_x, clic_y, bouton_x, y1, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = MENU_PAUSE_REPRENDRE;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y2, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = MENU_PAUSE_SAUVEGARDER;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y3, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = MENU_PAUSE_REVENIR_MENU_PRINCIPAL;
        }
    }
    return choix;
}

int ecran_fin(int largeur, int hauteur, int gagne) {
    int choix, clic_x, clic_y, bouton_x, y1, y2;

    bouton_x = (largeur - BOUTON_LARGEUR) / 2;
    y2 = 0;

    if (gagne != 0) {
        y1 = (hauteur / 2) + 20;
        y2 = y1 + BOUTON_PAS;
        dessiner_fond(CHEMIN_MENU_VICTOIRE, largeur, hauteur);
        dessiner_bouton(bouton_x, y1, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Niveau suivant");
        dessiner_bouton(bouton_x, y2, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Menu principal");
    } else {
        y1 = (hauteur - BOUTON_HAUTEUR) / 2;
        dessiner_fond(CHEMIN_MENU_DEFAITE, largeur, hauteur);
        dessiner_bouton(bouton_x, y1, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Menu principal");
    }
    MLV_actualise_window();

    choix = 0;
    while (choix == 0) {
        MLV_wait_mouse(&clic_x, &clic_y);
        if (gagne != 0) {
            if (clic_dans_bouton(clic_x, clic_y, bouton_x, y1, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
                choix = MENU_FIN_NIVEAU_SUIVANT;
            } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y2, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
                choix = MENU_FIN_MENU_PRINCIPAL;
            }
        } else {
            if (clic_dans_bouton(clic_x, clic_y, bouton_x, y1, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
                choix = MENU_FIN_MENU_PRINCIPAL;
            }
        }
    }
    return choix;
}

int choix_slot(int largeur, int hauteur) {
    int choix, clic_x, clic_y, bouton_x, y1, y2, y3, y4, y5;
    int hauteur_bloc;

    bouton_x = (largeur - BOUTON_LARGEUR) / 2;
    hauteur_bloc = 5 * BOUTON_HAUTEUR + 4 * BOUTON_ECART;
    y1 = (hauteur - hauteur_bloc) / 2 + 20;
    y2 = y1 + BOUTON_PAS;
    y3 = y2 + BOUTON_PAS;
    y4 = y3 + BOUTON_PAS;
    y5 = y4 + BOUTON_PAS;

    dessiner_fond(CHEMIN_MENU_SAUVEGARDES, largeur, hauteur);
    dessiner_bouton(bouton_x, y1, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Emplacement 1");
    dessiner_bouton(bouton_x, y2, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Emplacement 2");
    dessiner_bouton(bouton_x, y3, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Emplacement 3");
    dessiner_bouton(bouton_x, y4, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Emplacement 4");
    dessiner_bouton(bouton_x, y5, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Retour");
    MLV_actualise_window();

    choix = -1;
    while (choix == -1) {
        MLV_wait_mouse(&clic_x, &clic_y);
        if (clic_dans_bouton(clic_x, clic_y, bouton_x, y1, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = 1;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y2, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = 2;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y3, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = 3;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y4, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = 4;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y5, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = MENU_ANNULER;
        }
    }
    return choix;
}

int confirmer_ecrasement(int largeur, int hauteur) {
    int choix, clic_x, clic_y, bouton_x, y_oui, y_non;

    bouton_x = (largeur - BOUTON_LARGEUR) / 2;
    y_oui = hauteur / 2;
    y_non = y_oui + BOUTON_PAS;

    MLV_clear_window(MLV_COLOR_DARK_GRAY);
    MLV_draw_text(largeur / 2 - 175, hauteur / 2 - 50,
                  "Une sauvegarde existe deja. L'ecraser ?",
                  MLV_COLOR_GOLD);

    dessiner_bouton(bouton_x, y_oui, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Oui");
    dessiner_bouton(bouton_x, y_non, BOUTON_LARGEUR, BOUTON_HAUTEUR, "Non");
    MLV_actualise_window();

    choix = -1;
    while (choix == -1) {
        MLV_wait_mouse(&clic_x, &clic_y);
        if (clic_dans_bouton(clic_x, clic_y, bouton_x, y_oui, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = 1;
        } else if (clic_dans_bouton(clic_x, clic_y, bouton_x, y_non, BOUTON_LARGEUR, BOUTON_HAUTEUR)) {
            choix = 0;
        }
    }
    return choix;
}