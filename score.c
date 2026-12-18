#include <stdio.h>
#include <string.h>
#include "score.h"


/* Calcul du score */

int score_points_rapidite(long duree_ms) {
    long secondes = duree_ms / 1000;

    if (secondes < 0) {
        secondes = 0;
    }

    if (secondes >= TEMPS_REFERENCE_S) {
        return 0;
    }

    return POINTS_RAPIDITE * (TEMPS_REFERENCE_S - (int)secondes);
}

void score_niveau_termine(int *score, long duree_ms) {
    *score += POINTS_NIVEAU + score_points_rapidite(duree_ms);
}

void score_mur_detruit(int *score) {
    *score += POINTS_MUR;
}

void score_bonus_ramasse(int *score) {
    *score += POINTS_BONUS;
}

/* Classement */

void classement_init(Classement *c) {
    c->nb = 0;
}

void copier_nom(char *dest, char *src) {
    int i = 0;

    if (src[0] == '\0') {
        src = "Joueur";
    }

    while (src[i] != '\0' && i < NOM_MAX - 1) {
        if (src[i] == ' ' || src[i] == '\t' || src[i] == '\n') {
            dest[i] = '_';
        } else {
            dest[i] = src[i];
        }
        i++;
    }

    dest[i] = '\0';
}

int est_meilleur_ou_egal(int a, int b, int plus_grand_meilleur) {
    if (plus_grand_meilleur) {
        return a >= b;
    }

    return a <= b;
}

int classement_inserer(Classement *c, char *nom, int valeur,
                       int plus_grand_meilleur) {
    char nom_propre[NOM_MAX];
    int pos = -1;
    int rang = 0;
    int i;

    copier_nom(nom_propre, nom);

    /* Recherche du joueur */
    for (i = 0; i < c->nb; i++) {
        if (strcmp(c->liste[i].nom, nom_propre) == 0) {
            pos = i;
            break;
        }
    }

    /* Conservation du meilleur resultat */
    if (pos != -1) {
        if (est_meilleur_ou_egal(c->liste[pos].valeur, valeur,
                                 plus_grand_meilleur)) {
            return -1;
        }

        for (i = pos; i < c->nb - 1; i++) {
            c->liste[i] = c->liste[i + 1];
        }

        c->nb--;
    }

    /* Recherche de la position */
    while (rang < c->nb &&
           est_meilleur_ou_egal(c->liste[rang].valeur, valeur,
                                plus_grand_meilleur)) {
        rang++;
    }

    if (rang >= NB_MEILLEURS) {
        return -1;
    }

    if (c->nb < NB_MEILLEURS) {
        c->nb++;
    }

    /* Decalage des entrees */
    for (i = c->nb - 1; i > rang; i--) {
        c->liste[i] = c->liste[i - 1];
    }

    copier_nom(c->liste[rang].nom, nom_propre);
    c->liste[rang].valeur = valeur;

    return rang;
}

int classement_sauver(Classement *c, char *nom_fichier) {
    FILE *fichier;
    int i;

    fichier = fopen(nom_fichier, "w");

    if (fichier == NULL) {
        return 0;
    }

    for (i = 0; i < c->nb; i++) {
        fprintf(fichier, "%s %d\n",
                c->liste[i].nom, c->liste[i].valeur);
    }

    fclose(fichier);
    return 1;
}

int classement_charger(Classement *c, char *nom_fichier,
                       int plus_grand_meilleur) {
    FILE *fichier;
    char nom[NOM_MAX];
    int valeur;
    int lu;

    classement_init(c);

    fichier = fopen(nom_fichier, "r");

    if (fichier == NULL) {
        return classement_sauver(c, nom_fichier);
    }

    lu = fscanf(fichier, "%19s %d", nom, &valeur);

    while (lu == 2 && valeur >= 0) {
        classement_inserer(c, nom, valeur, plus_grand_meilleur);
        lu = fscanf(fichier, "%19s %d", nom, &valeur);
    }

    fclose(fichier);
    return 1;
}

void classement_afficher(Classement *c) {
    int i;

    for (i = 0; i < c->nb; i++) {
        printf("%2d. %-19s %d\n",
               i + 1, c->liste[i].nom, c->liste[i].valeur);
    }
}
