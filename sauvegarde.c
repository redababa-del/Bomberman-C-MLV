#include <stdio.h>
#include <string.h>
#include "sauvegarde.h"
#include "temps.h"

/*
  Fonction interne (static) : copie le chemin du fichier correspondant au slot.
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

int sauvegarde_ecrire(int slot, Plateau *p, Entites *e, int niveau, long temps_ecoule_ms) {
    int ok, l, c, i;
    int nb_bombes, nb_bonus;
    long maintenant, temps_restant;
    TypeCase x;
    char chemin[32];
    FILE *fichier;

    ok = 0;
    /* Verifie si le numero du slot et les pointeurs sont valides */
    if (construire_chemin_slot(slot, chemin) == 1 && p != NULL && e != NULL) {
        fichier = fopen(chemin, "w");
        if (fichier != NULL) {
            /* 1. En-tete : niveau, score, temps ecoule, dimensions et joueur */
            fprintf(fichier, "%d %d %ld\n", niveau, e->joueur.score, temps_ecoule_ms);
            fprintf(fichier, "%d %d\n", p->lignes, p->colonnes);
            fprintf(fichier, "%d %d %d %d\n", e->joueur.ligne, e->joueur.colonne, e->joueur.portee, e->joueur.bombes_max);

            /* 2. Grille du plateau */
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
                fputc('\n', fichier);
            }

            /* 3. Comptage puis ecriture des bombes actives */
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
                    temps_restant = DELAI_BOMBE_MS - (maintenant - e->bombes[i].instant_pose_ms);
                    if (temps_restant < 0) {
                        temps_restant = 0;
                    }
                    fprintf(fichier, "%d %d %ld %d\n", e->bombes[i].ligne, e->bombes[i].colonne, temps_restant, e->bombes[i].portee);
                }
            }

            /* 4. Comptage puis ecriture des bonus actifs */
            nb_bonus = 0;
            for (i = 0; i < MAX_BONUS; i++) {
                if (e->bonus[i].actif != 0) {
                    nb_bonus++;
                }
            }
            fprintf(fichier, "%d\n", nb_bonus);

            for (i = 0; i < MAX_BONUS; i++) {
                if (e->bonus[i].actif != 0) {
                    fprintf(fichier, "%d %d %d\n", e->bonus[i].ligne, e->bonus[i].colonne, e->bonus[i].type);
                }
            }

            fclose(fichier);
            ok = 1;
        }
    }
    return ok;
}

int sauvegarde_charger(int slot, Plateau *p, Entites *e, int *niveau, long *temps_ecoule_ms) {
    int valide, i, l, c, ch;
    int niv_lu, score_lu, lignes, colonnes;
    int j_ligne, j_colonne, j_portee, j_bombes_max;
    int nb_bombes, b_ligne, b_colonne, b_portee;
    int nb_bonus, bon_ligne, bon_colonne, bon_type;
    long temps_lu, b_temps_restant, maintenant;
    char chemin[32];
    FILE *fichier;

    valide = 0;

    /* 1. Verification des arguments et ouverture du fichier */
    if (p != NULL && e != NULL && niveau != NULL && temps_ecoule_ms != NULL
        && construire_chemin_slot(slot, chemin) == 1) {
        fichier = fopen(chemin, "r");
        if (fichier != NULL) {
            valide = 1;

            /* 2. Lecture et validation des trois lignes d'en-tete */
            if (fscanf(fichier, "%d %d %ld", &niv_lu, &score_lu, &temps_lu) != 3
                || niv_lu < 1 || score_lu < 0 || temps_lu < 0) {
                valide = 0;
            }

            if (valide && (fscanf(fichier, "%d %d", &lignes, &colonnes) != 2
                || lignes < 1 || lignes > LIGNES_MAX
                || colonnes < 1 || colonnes > COLONNES_MAX)) {
                valide = 0;
            }

            if (valide && fscanf(fichier, "%d %d %d %d", &j_ligne, &j_colonne, &j_portee, &j_bombes_max) != 4) {
                valide = 0;
            }

            if (valide) {
                plateau_init(p, lignes, colonnes);

                if (!plateau_dans_limites(p, j_ligne, j_colonne)
                    || j_portee < 1 || j_bombes_max < 1 || j_bombes_max > MAX_BOMBES) {
                    valide = 0;
                } else {
                    *niveau = niv_lu;
                    *temps_ecoule_ms = temps_lu;

                    e->joueur.score = score_lu;
                    e->joueur.ligne = j_ligne;
                    e->joueur.colonne = j_colonne;
                    e->joueur.x = j_colonne * TAILLE_CASE + TAILLE_CASE / 2.0;
                    e->joueur.y = j_ligne * TAILLE_CASE + TAILLE_CASE / 2.0;
                    e->joueur.vitesse = VITESSE_DEPART;
                    e->joueur.portee = j_portee;
                    e->joueur.bombes_max = j_bombes_max;
                    e->joueur.vivant = 1;
                    e->joueur.direction = DIR_AUCUNE;
                    e->joueur.ligne_bombe = -1;
                    e->joueur.colonne_bombe = -1;

                    for (i = 0; i < MAX_BOMBES; i++) {
                        e->bombes[i].actif = 0;
                    }
                    for (i = 0; i < MAX_EXPLOSIONS; i++) {
                        e->explosions[i].actif = 0;
                    }
                    for (i = 0; i < MAX_BONUS; i++) {
                        e->bonus[i].actif = 0;
                    }
                }
            }

            /* 3. Lecture et validation de la grille */
            if (valide) {
                ch = fgetc(fichier);
                if (ch != '\n') {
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
                    if (valide) {
                        ch = fgetc(fichier);
                        if (ch != '\n') {
                            valide = 0;
                        }
                    }
                }
            }

            /* 4. Lecture et validation des bombes et bonus actifs */
            if (valide && (fscanf(fichier, "%d", &nb_bombes) != 1
                || nb_bombes < 0 || nb_bombes > MAX_BOMBES)) {
                valide = 0;
            }

            if (valide) {
                maintenant = temps_maintenant_ms();
                for (i = 0; i < nb_bombes && valide; i++) {
                    if (fscanf(fichier, "%d %d %ld %d", &b_ligne, &b_colonne, &b_temps_restant, &b_portee) != 4
                        || !plateau_dans_limites(p, b_ligne, b_colonne)
                        || b_temps_restant < 0 || b_portee < 1) {
                        valide = 0;
                    } else {
                        e->bombes[i].actif = 1;
                        e->bombes[i].ligne = b_ligne;
                        e->bombes[i].colonne = b_colonne;
                        e->bombes[i].portee = b_portee;
                        e->bombes[i].instant_pose_ms = maintenant - (DELAI_BOMBE_MS - b_temps_restant);
                    }
                }
            }

            if (valide && (fscanf(fichier, "%d", &nb_bonus) != 1
                || nb_bonus < 0 || nb_bonus > MAX_BONUS)) {
                valide = 0;
            }

            if (valide) {
                for (i = 0; i < nb_bonus && valide; i++) {
                    if (fscanf(fichier, "%d %d %d", &bon_ligne, &bon_colonne, &bon_type) != 3
                        || !plateau_dans_limites(p, bon_ligne, bon_colonne)
                        || bon_type < 0) {
                        valide = 0;
                    } else {
                        e->bonus[i].actif = 1;
                        e->bonus[i].ligne = bon_ligne;
                        e->bonus[i].colonne = bon_colonne;
                        e->bonus[i].type = (TypeBonus)bon_type;
                    }
                }
            }

            fclose(fichier);
        }
    }

    return valide;
}