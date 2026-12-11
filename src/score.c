#include <stdio.h>
#include <string.h>
#include "score.h"

/* ---------- Calcul du score ---------- */

/**
- @brief Points de rapidite d'un niveau : 5 points par seconde gagnee sur
-        120 secondes, jamais negatifs (rester des heures ne rapporte rien).
- @param duree_ms temps de JEU passe sur le niveau (hors pauses).
 */
int score_points_rapidite(long duree_ms) {
    long secondes;
    int points;

    secondes = duree_ms / 1000;
    if (secondes < 0) {
        secondes = 0;
    }
    points = 0;
    if (secondes < TEMPS_REFERENCE_S) {
        points = POINTS_RAPIDITE * (int)(TEMPS_REFERENCE_S - secondes);
    }
    return points;
}

/* Un niveau vient d'etre termine : 100 points + points de rapidite */
void score_niveau_termine(int *score, long duree_ms) {
    *score = *score + POINTS_NIVEAU + score_points_rapidite(duree_ms);
}

/* Un mur destructible vient d'etre detruit : +10 points */
void score_mur_detruit(int *score) {
    *score = *score + POINTS_MUR;
}

/* Un bonus vient d'etre ramasse : +20 points */
void score_bonus_ramasse(int *score) {
    *score = *score + POINTS_BONUS;
}

/* ---------- Classements ---------- */

/* Classement vide */
void classement_init(Classement *c) {
    c->nb = 0;
}

/**
- @brief Recopie un nom caractere par caractere (jamais plus de NOM_MAX - 1).
-        Les espaces deviennent '_' pour que fscanf relise le nom en un mot.
-        Un nom vide devient "Joueur".
 */
void copier_nom(char *dest, char *src) {
    char *defaut = "Joueur";
    int i;

    if (src[0] == '\0') {
        src = defaut;
    }
    i = 0;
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

/* Recopie une entree dans une autre, champ par champ */
void copier_entree(Entree *dest, Entree *src) {
    copier_nom(dest->nom, src->nom);
    dest->valeur = src->valeur;
}

/**
- @brief 1 si la valeur a est meilleure ou egale a la valeur b.
-        Scores : plus grand = meilleur. Temps : plus petit = meilleur.
 */
int est_meilleur_ou_egal(int a, int b, int plus_grand_meilleur) {
    int res;

    if (plus_grand_meilleur) {
        res = (a >= b);
    } else {
        res = (a <= b);
    }
    return res;
}

/**
- @brief Insere (nom, valeur) a sa place dans le classement.
-        Si le joueur est deja present, on ne garde que son meilleur score.
- @return le rang (0 = premier) ou -1 si la valeur n'entre pas dans le top.
 */
int classement_inserer(Classement *c, char *nom, int valeur,
                       int plus_grand_meilleur) {
    char nom_propre[NOM_MAX];
    int pos_existante;
    int rang;
    int i;

    copier_nom(nom_propre, nom);

    /* 1. Chercher si le joueur existe deja dans le classement */
    pos_existante = -1;
    for (i = 0; i < c->nb; i++) {
        if (strcmp(c->liste[i].nom, nom_propre) == 0) {
            pos_existante = i;
            break;
        }
    }

    if (pos_existante != -1) {
        /* Ancien score meilleur ou egal : on ne change rien */
        if (est_meilleur_ou_egal(c->liste[pos_existante].valeur, valeur,
                                 plus_grand_meilleur)) {
            return -1;
        }
        /* Nouveau score meilleur : on supprime l'ancienne entree */
        for (i = pos_existante; i < c->nb - 1; i++) {
            copier_entree(&c->liste[i], &c->liste[i + 1]);
        }
        c->nb--;
    }

    /* 2. Insertion triee classique */
    rang = 0;
    while (rang < c->nb
           && est_meilleur_ou_egal(c->liste[rang].valeur, valeur,
                                   plus_grand_meilleur)) {
        rang++;
    }
    if (rang >= NB_MEILLEURS) {
        rang = -1;
    } else {
        if (c->nb < NB_MEILLEURS) {
            c->nb++;
        }
        for (i = c->nb - 1; i > rang; i--) {
            copier_entree(&c->liste[i], &c->liste[i - 1]);
        }
        copier_nom(c->liste[rang].nom, nom_propre);
        c->liste[rang].valeur = valeur;
    }
    return rang;
}

/**
- @brief Ecrit le classement : une ligne "nom valeur" par entree.
- @return 1 si OK, 0 si le fichier n'a pas pu etre ouvert.
 */
int classement_sauver(Classement *c, char *nom_fichier) {
    FILE *fichier;
    int ok;
    int i;

    ok = 0;
    fichier = fopen(nom_fichier, "w");
    if (fichier != NULL) {
        for (i = 0; i < c->nb; i++) {
            fprintf(fichier, "%s %d\n", c->liste[i].nom, c->liste[i].valeur);
        }
        fclose(fichier);
        ok = 1;
    }
    return ok;
}

/**
- @brief Lit le classement. Fichier absent : on le cree (vide), classement
-        vide, pas de plantage. Ligne invalide ou tronquee : on s'arrete
-        et on garde les lignes valides deja lues. Les lignes sont reinserees
-        une par une : le classement est donc toujours trie.
- @return 1 si OK, 0 si le fichier absent n'a pas pu etre cree.
 */
int classement_charger(Classement *c, char *nom_fichier,
                       int plus_grand_meilleur) {
    FILE *fichier;
    char nom[NOM_MAX];   /* "%19s" ci-dessous = NOM_MAX - 1 */
    int valeur;
    int lu;
    int ok;

    classement_init(c);
    ok = 1;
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
    }
    return ok;
}

/* Affiche le classement dans le terminal (outil de debogage) */
void classement_afficher(Classement *c) {
    int i;

    for (i = 0; i < c->nb; i++) {
        printf("%2d. %-19s %d\n", i + 1, c->liste[i].nom, c->liste[i].valeur);
    }
}
