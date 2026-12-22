#include <stdio.h>
#include <string.h>
#include "score.h"


/* Calcul du score */

int score_points_rapidite(long duree_ms) {
    long secondes;
    int res;

    secondes = duree_ms / 1000L;
    if (secondes < 0L) {
        secondes = 0L;
    }
    if (secondes >= TEMPS_REFERENCE_S) {
        res = 0;
    } else {
        res = POINTS_RAPIDITE * (TEMPS_REFERENCE_S - (int)secondes);
    }
    return res;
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

static void copier_nom(char *dest, const char *src) {
    const char *source;
    int i;

    source = src;
    if (source[0] == '\0') {
        source = "Joueur";
    }
    i = 0;
    while (source[i] != '\0' && i < NOM_MAX - 1) {
        if (source[i] == ' ' || source[i] == '\t' || source[i] == '\n') {
            dest[i] = '_';
        } else {
            dest[i] = source[i];
        }
        i++;
    }
    dest[i] = '\0';
}

static int est_meilleur_ou_egal(int a, int b, int plus_grand_meilleur) {
    int res;

    if (plus_grand_meilleur) {
        res = (a >= b);
    } else {
        res = (a <= b);
    }
    return res;
}

int classement_inserer(Classement *c, char *nom, int valeur,
                       int plus_grand_meilleur) {
    char nom_propre[NOM_MAX];
    int pos, rang, i, ok, trouve;

    copier_nom(nom_propre, nom);
    pos = -1;
    trouve = 0;
    i = 0;
    while (i < c->nb && !trouve) {
        if (strcmp(c->liste[i].nom, nom_propre) == 0) {
            pos = i;
            trouve = 1;
        }
        i++;
    }

    ok = 1;
    if (pos != -1) {
        if (est_meilleur_ou_egal(c->liste[pos].valeur, valeur,
                                 plus_grand_meilleur)) {
            ok = 0;
        } else {
            for (i = pos; i < c->nb - 1; i++) {
                c->liste[i] = c->liste[i + 1];
            }
            c->nb--;
        }
    }

    rang = 0;
    if (ok) {
        while (rang < c->nb &&
               est_meilleur_ou_egal(c->liste[rang].valeur, valeur,
                                    plus_grand_meilleur)) {
            rang++;
        }
        if (rang >= NB_MEILLEURS) {
            ok = 0;
        }
    }

    if (ok) {
        if (c->nb < NB_MEILLEURS) {
            c->nb++;
        }
        for (i = c->nb - 1; i > rang; i--) {
            c->liste[i] = c->liste[i - 1];
        }
        copier_nom(c->liste[rang].nom, nom_propre);
        c->liste[rang].valeur = valeur;
    } else {
        rang = -1;
    }
    return rang;
}

int classement_sauver(Classement *c, char *nom_fichier) {
    FILE *fichier;
    int i, ok;

    ok = 0;
    fichier = fopen(nom_fichier, "w");
    if (fichier != NULL) {
        for (i = 0; i < c->nb; i++) {
            fprintf(fichier, "%s %d\n",
                    c->liste[i].nom, c->liste[i].valeur);
        }
        fclose(fichier);
        ok = 1;
    }
    return ok;
}

int classement_charger(Classement *c, char *nom_fichier,
                       int plus_grand_meilleur) {
    FILE *fichier;
    char nom[NOM_MAX];
    int valeur, lu, ok;

    classement_init(c);
    ok = 0;
    fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        ok = classement_sauver(c, nom_fichier);
    } else {
        lu = fscanf(fichier, "%19s %d", nom, &valeur);
        while (lu == 2 && valeur >= 0) {
            classement_inserer(c, nom, valeur, plus_grand_meilleur);
            lu = fscanf(fichier, "%19s %d", nom, &valeur);
        }
        fclose(fichier);
        ok = 1;
    }
    return ok;
}

void classement_afficher(Classement *c) {
    int i;

    for (i = 0; i < c->nb; i++) {
        printf("%2d. %-19s %d\n",
               i + 1, c->liste[i].nom, c->liste[i].valeur);
    }
}