#ifndef TYPES_H
#define TYPES_H


/* --- Dimensions du plateau et de la fenetre --- */
#define LARGEUR_GRILLE 15   /* impair pour aligner bordures et piliers */
#define HAUTEUR_GRILLE 13
#define TAILLE_CASE 48      /* en pixels */
#define HAUTEUR_HUD 64      /* bandeau score / niveau / stats */
#define LARGEUR_FENETRE (LARGEUR_GRILLE * TAILLE_CASE)
#define HAUTEUR_FENETRE (HAUTEUR_GRILLE * TAILLE_CASE + HAUTEUR_HUD)

/* --- Capacites maximales --- */
#define MAX_BOMBES 10
#define MAX_EXPLOSIONS (LARGEUR_GRILLE * HAUTEUR_GRILLE)
#define MAX_ENNEMIS 16
#define NB_SLOTS_SAUVEGARDE 4
#define NB_MEILLEURS_SCORES 10
#define TAILLE_PSEUDO 20

/* --- Cadence et durees (en secondes) --- */
#define FPS_CIBLE 24
#define DUREE_IMAGE (1.0 / FPS_CIBLE)
#define DUREE_BOMBE 2.0
#define DUREE_EXPLOSION 0.45
#define DELAI_PAS_JOUEUR_INIT 0.18
#define DELAI_PAS_JOUEUR_MIN 0.08
#define DELAI_PAS_ENNEMI_BASIQUE 0.45
#define DELAI_PAS_ENNEMI_RAPIDE 0.28

/* --- Parametres par defaut du joueur --- */
#define PORTEE_BOMBE_INIT 2
#define PORTEE_BOMBE_MAX 6
#define NB_BOMBES_INIT 1
#define NB_BOMBES_MAX MAX_BOMBES

/* --- Enumerations --- */

typedef enum {
    CASE_LIBRE,
    CASE_MUR_INDESTRUCTIBLE,
    CASE_MUR_DESTRUCTIBLE
} TypeCase;

typedef enum {
    BONUS_AUCUN,
    BONUS_BOMBE_PLUS,
    BONUS_PORTEE_PLUS,
    BONUS_VITESSE_PLUS,
    NB_TYPES_BONUS
} TypeBonus;

typedef enum {
    DIR_AUCUNE,
    DIR_HAUT,
    DIR_BAS,
    DIR_GAUCHE,
    DIR_DROITE,
    NB_DIRECTIONS
} Direction;

typedef enum {
    ENNEMI_BASIQUE,
    ENNEMI_RAPIDE
} TypeEnnemi;

typedef enum {
    ETAT_MENU,
    ETAT_EN_COURS,
    ETAT_PAUSE,
    ETAT_CHARGER,
    ETAT_SAUVEGARDER,
    ETAT_SCORES,
    ETAT_VICTOIRE,
    ETAT_DEFAITE
} EtatJeu;

typedef enum {
    ACTION_AUCUNE,
    ACTION_HAUT,
    ACTION_BAS,
    ACTION_GAUCHE,
    ACTION_DROITE,
    ACTION_POSER_BOMBE,
    ACTION_PAUSE,
    ACTION_VALIDER,
    ACTION_RETOUR,
    ACTION_QUITTER
} Action;

/* --- Structures de donnees --- */

typedef struct {
    TypeCase type;
    TypeBonus bonus;   /* cache tant que type == CASE_MUR_DESTRUCTIBLE */
} Case;

typedef struct {
    /* Convention : cases[y][x] (y = ligne, x = colonne) */
    Case cases[HAUTEUR_GRILLE][LARGEUR_GRILLE];
    int largeur;
    int hauteur;
} Plateau;

typedef struct {
    int x;
    int y;
    int vivant;
    Direction dir;
    int nb_bombes_max;
    int portee_bombe;
    double delai_deplacement;
    double temps_avant_pas;
} Joueur;

typedef struct {
    int x;
    int y;
    int portee;
    double temps_restant;
    int active;
} Bombe;

typedef struct {
    int x;
    int y;
    double temps_restant;
    int active;
} Explosion;

typedef struct {
    int x;
    int y;
    TypeEnnemi type;
    Direction dir;
    double delai_deplacement;
    double temps_avant_pas;
    int vivant;
} Ennemi;

typedef struct {
    int score;
    int niveau_atteint;
    double temps_total;
    char pseudo[TAILLE_PSEUDO];
} EntreeScore;

typedef struct {
    EtatJeu etat;
    int quitter;
    int option_menu;
    int niveau_courant;
    int score;
    double temps_ecoule;
    Plateau plateau;
    Joueur joueur;
    Bombe bombes[MAX_BOMBES];
    Explosion explosions[MAX_EXPLOSIONS];
    Ennemi ennemis[MAX_ENNEMIS];
    int nb_ennemis;
    int dir_maintenues[NB_DIRECTIONS];
} Jeu;


#endif