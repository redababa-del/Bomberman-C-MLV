#ifndef TYPES_H
#define TYPES_H
/* le fichier contient tt les types et macros */


/* les Bombes */
#define DELAI_BOMBE_MS        2000
#define PORTEE_DEPART         2
#define PORTEE_MAX            10
#define BOMBES_DEPART         1
#define BOMBES_MAX            8

/* les Explosions */
#define DUREE_EXPLOSION_MS    500

/* le Déplacement du joueur */
#define DELAI_PAS_DEPART_MS   150
#define DELAI_PAS_MIN_MS      60
#define PAS_PATINS_MS         15

/* les Bonus */
#define PROBA_BONUS           3

/* la Boucle de jeu */
#define DUREE_IMAGE_MS        20

/* la Tailles des tableaux */
#define MAX_BOMBES            10
#define MAX_EXPLOSIONS        400
#define MAX_BONUS             200


typedef enum{
    DIR_AUCUNE,
    DIR_HAUT,
    DIR_BAS,
    DIR_GAUCHE,
    DIR_DROITE
}Direction;

typedef enum{
    BONUS_AUCUN,
    BONUS_BOMBE,
    BONUS_FLAMME,
    BONUS_PATINS
}TypeBonus;

typedef enum{
    RES_VICTOIRE,
    RES_DEFAITE,
    RES_PAUSE,
    RES_QUITTER
}ResultatPartie;

typedef struct{
    int haut;
    int bas;
    int gauche;
    int droite;
}Touches;

typedef struct{
    int ligne;
    int colonne;
    Direction direction;
    int vivant;
    int portee;
    int bombes_max;
    long delai_pas_ms;
    long dernier_pas_ms;
    int ligne_bombe;
    int colonne_bombe;
    int score;
}Joueur;

typedef struct{
    int ligne;
    int colonne;
    long instant_pose_ms;
    int portee;
    int actif;
}Bombe;

typedef struct{
    int ligne;
    int colonne;
    long instant_debut_ms;
    int actif;
}Explosion;

typedef struct{
    int ligne;
    int colonne;
    TypeBonus type;
    int actif;
}Bonus;

typedef struct{
    Joueur joueur;
    Touches touches;
    Bombe bombes[MAX_BOMBES];
    Explosion explosions[MAX_EXPLOSIONS];
    Bonus bonus[MAX_BONUS];
}Entites;

#endif