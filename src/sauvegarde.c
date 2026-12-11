#include <stdio.h>
#include <string.h>
#include "sauvegarde.h"
#include "temps.h"

/*
  copie le chemin du fichier correspondant au slot.
  Retour : 1 si le numero de slot est valide (1 a 4), 0 sinon.
 */
static int construire_chemin_slot(int slot, char *chemin) {
    int valide;

    valide = 1;
    if (slot == 1) {
        strcpy(chemin, "saves/slot1.txt");
    } else if (slot == 2) {
        strcpy(chemin, "saves/slot2.txt");
    } else if (slot == 3) {
        strcpy(chemin, "saves/slot3.txt");
    } else if (slot == 4) {
        strcpy(chemin, "saves/slot4.txt");
    } else {
        valide = 0;
    }
    return valide;
}

/*
  Verifie si une sauvegarde existe deja dans l'emplacement demande.
  Retour : 1 si le fichier existe et s'ouvre en lecture, 0 sinon.
 */
int sauvegarde_existe(int slot) {
    char chemin[32];
    FILE *fichier;
    int existe;

    existe = 0;
    if (construire_chemin_slot(slot, chemin) == 1) {
        fichier = fopen(chemin, "r");
        if (fichier != NULL) {
            fclose(fichier);
            existe = 1;
        }
    }
    return existe;
}

/* Remet a zero les tableaux de bombes, explosions et bonus */
static void reinitialiser_entites(Entites *e) {
    int i;

    /* Desactive toutes les bombes */
    for (i = 0; i < MAX_BOMBES; i++) {
        e->bombes[i].actif = 0;
    }

    /* Desactive toutes les explosions */
    for (i = 0; i < MAX_EXPLOSIONS; i++) {
        e->explosions[i].actif = 0;
    }

    /* Desactive tous les bonus */
    for (i = 0; i < MAX_BONUS; i++) {
        e->bonus[i].actif = 0;
    }
}

/* Ecrit l'etat complet de la partie dans le fichier du slot choisi */
int sauvegarde_ecrire(int slot, Plateau *p, Entites *e, int niveau, long temps_ecoule_ms) {
    int ok, l, c, i, nb_bombes, nb_bonus;
    long maintenant, temps_restant;
    TypeCase x;
    char chemin[32];
    FILE *fichier;

    ok = 0;

    /* Verifie que le slot et les pointeurs sont valides avant d'ouvrir le fichier */
    if (construire_chemin_slot(slot, chemin) == 1 && p != NULL && e != NULL) {
        /* Ouvre le fichier en ecriture ("w" remplace l'ancien contenu s'il existe) */
        fichier = fopen(chemin, "w");
        if (fichier != NULL) {
            /* 1. En-tete : niveau, score, temps ecoule, taille du plateau et stats joueur */
            fprintf(fichier, "%d %d %ld\n", niveau, e->joueur.score, temps_ecoule_ms);
            fprintf(fichier, "%d %d\n", p->lignes, p->colonnes);
            fprintf(fichier, "%d %d %d %d\n", e->joueur.ligne, e->joueur.colonne,
                    e->joueur.portee, e->joueur.bombes_max);

            /* 2. Grille du plateau : '#' = solide, '+' = destructible, '.' = libre */
            for (l = 0; l < p->lignes; l++) {
                for (c = 0; c < p->colonnes; c++) {
                    x = plateau_get(p, l, c);
                    if (x == MUR_SOLIDE) {
                        fputc('#', fichier);
                    } else if (x == MUR_DESTRUCTIBLE) {
                        fputc('+', fichier);
                    } else {
                        fputc('.', fichier);
                    }
                }
                /* Retour a la ligne a la fin de chaque ligne de la grille */
                fputc('\n', fichier);
            }

            /* 3. Compte les bombes actives puis ecrit chacune d'elles */
            nb_bombes = 0;
            for (i = 0; i < MAX_BOMBES; i++) {
                if (e->bombes[i].actif != 0) {
                    nb_bombes++;
                }
            }
            fprintf(fichier, "%d\n", nb_bombes);

            maintenant = temps_maintenant_ms();
            for (i = 0; i < MAX_BOMBES; i++) {
                if (e->bombes[i].actif != 0) {
                    /* Calcule combien de millisecondes il reste avant l'explosion */
                    temps_restant = DELAI_BOMBE_MS - (maintenant - e->bombes[i].instant_pose_ms);
                    if (temps_restant < 0) {
                        temps_restant = 0;
                    }
                    fprintf(fichier, "%d %d %ld %d\n", e->bombes[i].ligne, e->bombes[i].colonne,
                            temps_restant, e->bombes[i].portee);
                }
            }

            /* 4. Compte les bonus actifs puis ecrit chacun d'eux */
            nb_bonus = 0;
            for (i = 0; i < MAX_BONUS; i++) {
                if (e->bonus[i].actif != 0) {
                    nb_bonus++;
                }
            }
            fprintf(fichier, "%d\n", nb_bonus);

            for (i = 0; i < MAX_BONUS; i++) {
                if (e->bonus[i].actif != 0) {
                    fprintf(fichier, "%d %d %d\n", e->bonus[i].ligne, e->bonus[i].colonne,
                            e->bonus[i].type);
                }
            }

            /* Ferme le fichier et indique que l'ecriture a reussi */
            fclose(fichier);
            ok = 1;
        }
    }

    return ok;
}

/* Charge une partie depuis le fichier du slot choisi */
int sauvegarde_charger(int slot, Plateau *p, Entites *e, int *niveau, long *temps_ecoule_ms) {
    int valide, i, l, c, ch, lignes, colonnes, nb, val1, val2, val3;
    long temps_lu, b_temps, maintenant;
    char chemin[32];
    FILE *fichier;

    valide = 0;

    /* Verifie les pointeurs et ouvre le fichier en lecture */
    if (p != NULL && e != NULL && niveau != NULL && temps_ecoule_ms != NULL
        && construire_chemin_slot(slot, chemin) == 1) {
        fichier = fopen(chemin, "r");
        if (fichier != NULL) {
            valide = 1;

            /* 1. Lit le niveau, le score et le temps ecoule */
            if (fscanf(fichier, "%d %d %ld", niveau, &e->joueur.score, &temps_lu) != 3) {
                valide = 0;
            }
            if (valide && (*niveau < 1 || e->joueur.score < 0 || temps_lu < 0)) {
                valide = 0;
            }
            if (valide) {
                *temps_ecoule_ms = temps_lu;
            }

            /* 2. Lit les dimensions du plateau et l'initialise */
            if (valide && fscanf(fichier, "%d %d", &lignes, &colonnes) != 2) {
                valide = 0;
            }
            if (valide && (lignes < 1 || lignes > LIGNES_MAX || colonnes < 1 || colonnes > COLONNES_MAX)) {
                valide = 0;
            }
            if (valide) {
                plateau_init(p, lignes, colonnes);
            }

            /* 3. Lit les informations du joueur et prepare les entites */
            if (valide && fscanf(fichier, "%d %d %d %d", &e->joueur.ligne, &e->joueur.colonne,
                               &e->joueur.portee, &e->joueur.bombes_max) != 4) {
                valide = 0;
            }
            if (valide && (!plateau_dans_limites(p, e->joueur.ligne, e->joueur.colonne)
                || e->joueur.portee < 1 || e->joueur.bombes_max < 1 || e->joueur.bombes_max > MAX_BOMBES)) {
                valide = 0;
            }
            if (valide) {
                /* Convertit la case du joueur en coordonnees pixels centrees */
                e->joueur.x = e->joueur.colonne * TAILLE_CASE + TAILLE_CASE / 2.0;
                e->joueur.y = e->joueur.ligne * TAILLE_CASE + TAILLE_CASE / 2.0;
                e->joueur.vitesse = VITESSE_DEPART;
                e->joueur.vivant = 1;
                e->joueur.direction = DIR_AUCUNE;
                e->joueur.ligne_bombe = -1;
                e->joueur.colonne_bombe = -1;
                reinitialiser_entites(e);
            }

            /* 4. Lit la grille caractere par caractere */
            if (valide && fgetc(fichier) != '\n') {
                valide = 0;
            }
            for (l = 0; l < lignes && valide; l++) {
                for (c = 0; c < colonnes && valide; c++) {
                    ch = fgetc(fichier);
                    if (ch == '#') {
                        plateau_set(p, l, c, MUR_SOLIDE);
                    } else if (ch == '+') {
                        plateau_set(p, l, c, MUR_DESTRUCTIBLE);
                    } else if (ch == '.') {
                        plateau_set(p, l, c, LIBRE);
                    } else {
                        valide = 0;
                    }
                }
                /* Verifie la fin de chaque ligne de la grille */
                if (valide && fgetc(fichier) != '\n') {
                    valide = 0;
                }
            }

            /* 5. Lit le nombre de bombes puis chaque bombe active */
            if (valide && fscanf(fichier, "%d", &nb) != 1) {
                valide = 0;
            }
            if (valide && (nb < 0 || nb > MAX_BOMBES)) {
                valide = 0;
            }
            maintenant = temps_maintenant_ms();
            for (i = 0; i < nb && valide; i++) {
                if (fscanf(fichier, "%d %d %ld %d", &val1, &val2, &b_temps, &val3) != 4) {
                    valide = 0;
                }
                if (valide && (!plateau_dans_limites(p, val1, val2) || b_temps < 0 || val3 < 1)) {
                    valide = 0;
                }
                if (valide) {
                    e->bombes[i].actif = 1;
                    e->bombes[i].ligne = val1;
                    e->bombes[i].colonne = val2;
                    e->bombes[i].portee = val3;
                    /* Retrouve l'instant de pose a partir du temps restant sauvegarde */
                    e->bombes[i].instant_pose_ms = maintenant - (DELAI_BOMBE_MS - b_temps);
                }
            }

            /* 6. Lit le nombre de bonus puis chaque bonus actif */
            if (valide && fscanf(fichier, "%d", &nb) != 1) {
                valide = 0;
            }
            if (valide && (nb < 0 || nb > MAX_BONUS)) {
                valide = 0;
            }
            for (i = 0; i < nb && valide; i++) {
                if (fscanf(fichier, "%d %d %d", &val1, &val2, &val3) != 3) {
                    valide = 0;
                }
                if (valide && (!plateau_dans_limites(p, val1, val2) || val3 < 0)) {
                    valide = 0;
                }
                if (valide) {
                    e->bonus[i].actif = 1;
                    e->bonus[i].ligne = val1;
                    e->bonus[i].colonne = val2;
                    /* Affecte le type de bonus sans utiliser de cast */
                    if (val3 == BONUS_BOMBE) {
                        e->bonus[i].type = BONUS_BOMBE;
                    } else if (val3 == BONUS_PATINS) {
                        e->bonus[i].type = BONUS_PATINS;
                    } else {
                        e->bonus[i].type = BONUS_FLAMME;
                    }
                }
            }

            /* Ferme le fichier avant de retourner le resultat */
            fclose(fichier);
        }
    }

    return valide;
}
