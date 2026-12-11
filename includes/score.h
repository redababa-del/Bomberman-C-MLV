#ifndef SCORE_H
#define SCORE_H

/* Constantes du score */

#define POINTS_NIVEAU      100
#define POINTS_MUR          10
#define POINTS_BONUS        20
#define POINTS_RAPIDITE      5
#define TEMPS_REFERENCE_S  120

/* Constantes du classement */

#define NB_MEILLEURS 10
#define NOM_MAX      20

#define FICHIER_SCORES "scores.txt"
#define FICHIER_TEMPS  "temps.txt"

/* Structure d'une entree du classement */

typedef struct {
    char nom[NOM_MAX];
    int valeur;
} Entree;

/* Structure du classement */

typedef struct {
    Entree liste[NB_MEILLEURS];
    int nb;
} Classement;


/* Gestion du score */

/* Calcule les points bonus selon le temps passe sur un niveau. */
int score_points_rapidite(long duree_ms);

/* Ajoute les points d'un niveau termine et les points de rapidite. */
void score_niveau_termine(int *score, long duree_ms);

/* Ajoute les points gagnes en detruisant un mur. */
void score_mur_detruit(int *score);

/* Ajoute les points gagnes en ramassant un bonus. */
void score_bonus_ramasse(int *score);


/* Gestion du classement */

/* Initialise un classement vide. */
void classement_init(Classement *c);

/* Ajoute un joueur a sa place et conserve son meilleur resultat. */
int classement_inserer(Classement *c, char *nom, int valeur, int plus_grand_meilleur);

/* Charge les resultats depuis un fichier. */
int classement_charger(Classement *c, char *nom_fichier, int plus_grand_meilleur);

/* Enregistre le classement dans un fichier. */
int classement_sauver(Classement *c, char *nom_fichier);

/* Affiche le classement dans le terminal. */
void classement_afficher(Classement *c);

#endif
