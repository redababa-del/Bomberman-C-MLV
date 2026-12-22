#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "types.h"
#include "plateau.h"

#define CHEMIN_IMG_MENU_SCORES      "assets/IMG_MENU_SCORES.jpeg"
#define CHEMIN_IMG_MENU_PRINCIPALE  "assets/IMG_MENU_PRINCIPALE.jpeg"
#define CHEMIN_IMG_MENU_PAUSE       "assets/IMG_MENU_PAUSE.jpeg"
#define CHEMIN_IMG_MENU_VICTOIRE    "assets/IMG_MENU_VICTOIRE.jpeg"
#define CHEMIN_IMG_MENU_DEFAITE     "assets/IMG_MENU_DEFAITE.jpeg"
#define CHEMIN_IMG_MENU_SAUVEGARDES "assets/IMG_MENU_SAUVEGARDES.jpeg"

#define CHEMIN_IMG_BLOC_INDESTRUCTIBLE "assets/IMG_BLOC_INDESTRUCTIBLE.png"
#define CHEMIN_IMG_BLOC_DESTRUCTIBLE   "assets/IMG_BLOC_DESTRUCTIBLE.png"
#define CHEMIN_IMG_BLOC_VERT           "assets/IMG_BLOC_VERT.png"
#define CHEMIN_IMG_BOMBE               "assets/IMG_BOMBE.png"
#define CHEMIN_IMG_FLAMME              "assets/IMG_FLAMME.png"
#define CHEMIN_IMG_BOMBER_MAN          "assets/IMG_BOMBER_MAN.png"
#define CHEMIN_IMG_BONUS_BOMBE         "assets/IMG_BONUS_BOMBE.png"
#define CHEMIN_IMG_BONUS_PATTINS       "assets/IMG_BONUS_PATTINS.png"
#define CHEMIN_IMG_BONUS_FLAMME        "assets/IMG_BONUS_FLAMME.png"

typedef struct {
    MLV_Image *img_solide;
    MLV_Image *img_dest;
    MLV_Image *img_sol;
    MLV_Image *img_bombe;
    MLV_Image *img_flamme;
    MLV_Image *img_joueur;
    MLV_Image *img_b_bombe;
    MLV_Image *img_b_patins;
    MLV_Image *img_b_flamme;
    MLV_Image *img_menu_scores;
    MLV_Image *img_menu_principale;
    MLV_Image *img_menu_pause;
    MLV_Image *img_menu_victoire;
    MLV_Image *img_menu_defaite;
    MLV_Image *img_menu_sauvegardes;
    int chargees;
} Assets;

extern Assets g_assets;

MLV_Image *charger_asset(const char *chemin, int largeur, int hauteur);
void liberer_asset(MLV_Image **img);
void charger_assets(Assets *a);
void dessiner_fond(MLV_Image **cache, const char *chemin, int largeur, int hauteur);

/* Dessine le plateau, les entites, le joueur et le bandeau d'infos */
void affichage_jeu(const Plateau *p, const Entites *e, int niveau, long temps_ms);

/* Affiche le classement des meilleurs scores et des meilleurs temps */
void affichage_meilleurs_scores(int largeur, int hauteur);

/* Affiche une boite de saisie pour recuperer le nom du joueur */
void affichage_saisir_nom(int largeur, int hauteur, char *nom, int taille_max);

/* libere les images */
void affichage_fermer(void);

#endif