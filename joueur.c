#include <stdlib.h>
#include <time.h>

#include "joueur.h"
#include "temps.h"
#include "bombe.h"


void joueur_init(joueur *j, int ligne, int colonne){
    return 0;
}

void touches_init(Touches *t){
    return 0;
}

void touches_maj(Touches *t, MLV_Keyboard_button, MLV_Button_state etat){
    return 0;
}

Direction joueur_direction_voulue(const Touches *t){
    return 0;
}

int joueur_peut_aller(const Entites *e, const Plateau *p, int ligne, int colonne){
    return 0;
}

void joueur_maj(Entites *e, const Plateau *p){
    return 0;
}

void joueur_tuer(Joueur *j){
    return 0;
}