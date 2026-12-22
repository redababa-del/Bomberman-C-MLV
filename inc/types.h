#ifndef TYPES_H
#define TYPES_H


/* Dimensions d'une case en pixels */
#define TAILLE_CASE           80

/* Bombes */
#define DELAI_BOMBE_MS        2000
#define PORTEE_DEPART         2
#define PORTEE_MAX            10
#define BOMBES_DEPART         1
#define BOMBES_MAX            8

/* Explosions */
#define DUREE_EXPLOSION_MS    500

/* Deplacement du joueur */
#define VITESSE_DEPART        12.0
#define VITESSE_MAX           20.0
#define GAIN_VITESSE_PATINS   2.0
#define DEMI_JOUEUR           26

/* Bonus */
#define PROBA_BONUS           3

/* Boucle de jeu */
#define DUREE_IMAGE_MS        41

/* Tailles des tableaux */
#define MAX_BOMBES            10
#define MAX_EXPLOSIONS        400
#define MAX_BONUS             200

/* Constantes du score */
#define POINTS_NIVEAU         100
#define POINTS_MUR            10
#define POINTS_BONUS          20
#define POINTS_RAPIDITE       5
#define TEMPS_REFERENCE_S 120

/* Constantes du classement des scores */
#define NB_MEILLEURS          10
#define NOM_MAX               20
#define FICHIER_SCORES        "scores.txt"
#define FICHIER_TEMPS "meilleurs_temps.txt"

/* ---------- Plateau ---------- */

/* Dimensions maximales de la grille */
#define LIGNES_MAX   21
#define COLONNES_MAX 31

/* Types de cases */
#define LIBRE            0
#define MUR_SOLIDE       1
#define MUR_DESTRUCTIBLE 2

typedef int TypeCase;

typedef int Grille[LIGNES_MAX][COLONNES_MAX];

typedef struct {
    int ligne;
    int colonne;
} Position;

typedef struct {
    int lignes;
    int colonnes;
    Grille cases;
} Plateau;

/* ---------- Joueur, bombes, explosions, bonus ---------- */

/* Directions */
typedef enum {
    DIR_AUCUNE,
    DIR_HAUT,
    DIR_BAS,
    DIR_GAUCHE,
    DIR_DROITE
} Direction;

/* Types de bonus */
typedef enum {
    BONUS_AUCUN,
    BONUS_BOMBE,
    BONUS_FLAMME,
    BONUS_PATINS
} TypeBonus;

/* Resultat de partie */
typedef enum {
    RES_VICTOIRE,
    RES_DEFAITE,
    RES_PAUSE,
    RES_QUITTER
} ResultatPartie;

/* Touches du joueur */
typedef struct {
    int haut;
    int bas;
    int gauche;
    int droite;
} Touches;

/* Informations du joueur */
typedef struct {
    int ligne;
    int colonne;
    double x;
    double y;
    double vitesse;
    Direction direction;
    int vivant;
    int portee;
    int bombes_max;
    int ligne_bombe;
    int colonne_bombe;
    int score;
} Joueur;

/* Informations d'une bombe */
typedef struct {
    int ligne;
    int colonne;
    long instant_pose_ms;
    int portee;
    int actif;
} Bombe;

/* Informations d'une explosion */
typedef struct {
    int ligne;
    int colonne;
    long instant_debut_ms;
    int actif;
} Explosion;

/* Informations d'un bonus */
typedef struct {
    int ligne;
    int colonne;
    TypeBonus type;
    int actif;
} Bonus;

/* Toutes les entites du jeu */
typedef struct {
    Joueur joueur;
    Touches touches;
    Bombe bombes[MAX_BOMBES];
    Explosion explosions[MAX_EXPLOSIONS];
    Bonus bonus[MAX_BONUS];
} Entites;

/* Une entree du classement */
typedef struct {
    char nom[NOM_MAX];
    int valeur;
} Entree;

/* Classement des meilleurs scores */
typedef struct {
    Entree liste[NB_MEILLEURS];
    int nb;
} Classement;


#endif
