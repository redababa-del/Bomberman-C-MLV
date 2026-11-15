#ifndef SCORE_H
#define SCORE_H

/**
 * @file score.h
 * @brief Calcul du score et classements (top 10 des scores, top 10 des
 *        meilleurs temps) sauvegardes dans des fichiers texte.
 *
 * Formule du score (a recopier dans le README) :
 *   score = 100 x niveaux termines
 *         + 10  x murs detruits
 *         + 5   x max(0, 120 - secondes passees sur le niveau)
 *               (cumule par niveau)
 *         + 20  x bonus ramasses
 */

#define POINTS_NIVEAU      100  /* par niveau termine */
#define POINTS_MUR          10  /* par mur destructible detruit */
#define POINTS_BONUS        20  /* par bonus ramasse */
#define POINTS_RAPIDITE      5  /* par seconde gagnee sur TEMPS_REFERENCE_S */
#define TEMPS_REFERENCE_S  120  /* secondes */

#define NB_MEILLEURS    10      /* taille d'un classement */
#define NOM_MAX         20      /* nom du joueur : 19 caracteres + '\0' */

#define FICHIER_SCORES  "scores.txt"
#define FICHIER_TEMPS   "temps.txt"

/* Une ligne d'un classement : un nom et une valeur (score ou temps en ms) */
typedef struct {
    char nom[NOM_MAX];
    int valeur;
} Entree;

/* Un classement : nb lignes utilisees sur NB_MEILLEURS, du meilleur au pire */
typedef struct {
    Entree liste[NB_MEILLEURS];
    int nb;
} Classement;

/* Calcul du score : on passe l'adresse du score courant de la partie */
int  score_points_rapidite(long duree_ms);
void score_niveau_termine(int *score, long duree_ms);
void score_mur_detruit(int *score);
void score_bonus_ramasse(int *score);

/* Classements : plus_grand_meilleur = 1 pour les scores, 0 pour les temps */
void classement_init(Classement *c);
int  classement_inserer(Classement *c, char *nom, int valeur,
                        int plus_grand_meilleur);
int  classement_charger(Classement *c, char *nom_fichier,
                        int plus_grand_meilleur);
int  classement_sauver(Classement *c, char *nom_fichier);
void classement_afficher(Classement *c);

#endif