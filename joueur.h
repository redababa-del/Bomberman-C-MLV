#ifndef JOUEUR_H
#define JOUEUR_H
/* le fichier contient les fonctions du joueur */

#include <MLV/MLV_ALL.h>
#include "types.h"
#include "plateau.h"


/* met le j a pos depart (tt valeurs par default) */
void joueur_init(joueur *j, int ligne, int colonne);

/* met tt les touches en relachement */
void touches_init(Touches *t);

/* enregiste appui/relachement (fleches/ZQSD) */
void touches_maj(Touches *t, MLV_Keyboard_button, MLV_Button_state etat);

/* donne la dirct demande par les touches */
Direction joueur_direction_voulue(const Touches *t);

/* pouvoir d'entrer ds la case par j: 1 si oui; 0 sinon */
int joueur_peut_aller(const Entites *e, const Plateau *p, int ligne, int colonne);

/* fait avencer le j d'une case si le delai est ecoule */
void joueur_maj(Entites *e, const Plateau *p);

/* marque le j comme mort */
void joueur_tuer(Joueur *j);


#endif