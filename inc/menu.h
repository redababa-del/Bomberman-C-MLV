#ifndef MENU_H
#define MENU_H

#define CHEMIN_IMAGE_MENU        "assets/MENU_PRINCIPALE.jpeg"
#define CHEMIN_IMAGE_PAUSE       "assets/MENU_PAUSE.jpeg"
#define CHEMIN_IMAGE_VICTOIRE    "assets/MENU_VICTOIRE.jpeg"
#define CHEMIN_IMAGE_DEFAITE     "assets/MENU_DEFAITE.jpeg"
#define CHEMIN_IMAGE_SAUVEGARDES "assets/MENU_SAUVEGARDES.jpeg"

#define MENU_ANNULER 0

/* Options du menu principal */
#define MENU_NOUVELLE_PARTIE 1
#define MENU_CHARGER_PARTIE 2
#define MENU_MEILLEURS_SCORES 3
#define MENU_QUITTER 4

/* Options du menu de pause */
#define MENU_PAUSE_REPRENDRE 5
#define MENU_PAUSE_SAUVEGARDER 6
#define MENU_PAUSE_REVENIR_MENU_PRINCIPAL 7

/* Options de l ecran de fin */
#define MENU_FIN_NIVEAU_SUIVANT 8
#define MENU_FIN_MENU_PRINCIPAL 9

/*Affiche le menu principal*/
int menu_principal (int largeur, int hauteur);

/*Affiche l'ecran de pause*/
int menu_pause (int largeur, int hauteur);

/*Affiche l'ecran de fin*/
int ecran_fin (int largeur, int hauteur, int gagne);

/*Choix du slot*/
int choix_slot (int largeur, int hauteur);

/*Message de confirmation*/
int confirmer_ecrasement(int largeur, int hauteur); 


#endif 
