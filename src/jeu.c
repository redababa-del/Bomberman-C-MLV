#include <stdio.h>
#include <MLV/MLV_all.h>

#include "jeu.h"
#include "types.h"
#include "plateau.h"
#include "niveau.h"
#include "temps.h"
#include "joueur.h"
#include "bombe.h"
#include "explosion.h"
#include "bonus.h"
#include "score.h"
#include "menu.h"
#include "sauvegarde.h"
#include "affichage.h"

/*
 * Initialise ou reinitialise toutes les entites d'un niveau
 * (joueur, touches, bombes, explosions et bonus) en conservant le score.
 */
static void initialiser_entites(Entites *e, Position depart, int score_precedent) {
    joueur_init(&e->joueur, depart.ligne, depart.colonne);
    e->joueur.score = score_precedent;

    touches_init(&e->touches);
    bombes_init(e->bombes);
    explosions_init(e->explosions);
    bonus_init(e->bonus);
}

/*
 * Demande le nom du joueur puis met a jour le classement des scores,
 * ainsi que le classement des temps si la partie est gagnee.
 */
static void enregistrer_resultats(int largeur, int hauteur, int score, long temps_ms, int a_gagne) {
    char nom[NOM_MAX];
    char fichier_scores[] = FICHIER_SCORES;
    char fichier_temps[] = FICHIER_TEMPS;
    Classement cl;

    affichage_saisir_nom(largeur, hauteur, nom, NOM_MAX);

    /* Mise a jour du classement des scores (tri decroissant: mode 1) */
    classement_init(&cl);
    classement_charger(&cl, fichier_scores, 1);
    classement_inserer(&cl, nom, score, 1);
    classement_sauver(&cl, fichier_scores);

    /* Mise a jour du classement des temps uniquement en cas de victoire (mode 0) */
    if (a_gagne) {
        classement_init(&cl);
        classement_charger(&cl, fichier_temps, 0);
        classement_inserer(&cl, nom, (int)temps_ms, 0);
        classement_sauver(&cl, fichier_temps);
    }
}

/*
 * Traite un evenement clavier (pose de bombe, menu pause ou deplacement)
 * et compense la duree de pause sur les timers actifs.
 */
static void gerer_evenements(Entites *e, Plateau *p, int largeur, int hauteur,
                             int niveau, long temps_actuel_ms,
                             long *debut_niveau, int *en_jeu) {
    MLV_Event ev;
    MLV_Keyboard_button touche;
    MLV_Button_state etat;
    int choix_p;
    int slot;
    long debut_pause;
    long duree_pause;

    ev = MLV_get_event(&touche, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &etat);
    if (ev == MLV_KEY) {
        if (etat == MLV_PRESSED && touche == MLV_KEYBOARD_SPACE) {
            bombe_poser(e, p);
        } else if (etat == MLV_PRESSED && touche == MLV_KEYBOARD_ESCAPE) {
            /* Fige les timers pendant l'affichage du menu pause */
            debut_pause = temps_maintenant_ms();
            choix_p = menu_pause(largeur, hauteur);
            touches_init(&e->touches);

            if (choix_p == MENU_PAUSE_SAUVEGARDER) {
                slot = choix_slot(largeur, hauteur);
                if (slot != MENU_ANNULER) {
                    if (sauvegarde_existe(slot)) {
                        if (confirmer_ecrasement(largeur, hauteur) == 1) {
                            sauvegarde_ecrire(slot, p, e, niveau, temps_actuel_ms);
                        }
                    } else {
                        sauvegarde_ecrire(slot, p, e, niveau, temps_actuel_ms);
                    }
                }
            } else if (choix_p == MENU_PAUSE_REVENIR_MENU_PRINCIPAL) {
                *en_jeu = 0;
            }

            /* Decale les chronometres du temps passe en pause */
            duree_pause = temps_ecoule_ms(debut_pause);
            bombes_decaler(e->bombes, duree_pause);
            explosions_decaler(e->explosions, duree_pause);
            *debut_niveau += duree_pause;
        } else {
            touches_maj(&e->touches, touche, etat);
        }
    }
}

/*
 * Lance et execute la boucle principale d'une partie
 * (nouvelle partie ou chargement d'une sauvegarde).
 */
void jeu_lancer_partie(int largeur, int hauteur, int charger_sauvegarde) {
    Plateau p;
    Entites e;
    Position depart;
    int en_jeu;
    int niveau;
    int slot;
    int choix_f;
    long debut_frame;
    long debut_niveau;
    long temps_cumule_ms;
    long temps_actuel_ms;
    long reste;

    en_jeu = 0;
    niveau = 1;
    temps_cumule_ms = 0;

    /* Chargement initial : nouveau niveau 1 ou sauvegarde existante */
    if (!charger_sauvegarde) {
        if (niveau_charger(&p, niveau, &depart)) {
            initialiser_entites(&e, depart, 0);
            en_jeu = 1;
        }
    } else {
        slot = choix_slot(largeur, hauteur);
        if (slot != MENU_ANNULER && sauvegarde_charger(slot, &p, &e, &niveau, &temps_cumule_ms)) {
            touches_init(&e.touches);
            explosions_init(e.explosions);
            en_jeu = 1;
        }
    }

    debut_niveau = temps_maintenant_ms();

    /* Boucle principale du jeu */
    while (en_jeu) {
        debut_frame = temps_maintenant_ms();
        temps_actuel_ms = temps_cumule_ms + temps_ecoule_ms(debut_niveau);

        gerer_evenements(&e, &p, largeur, hauteur, niveau, temps_actuel_ms, &debut_niveau, &en_jeu);

        if (en_jeu) {
            /* Mise a jour de la physique et des entites */
            joueur_maj(&e, &p);
            bonus_ramasser(&e);
            bombes_maj(&e, &p);
            explosions_maj(e.explosions);

            /* Verification si le joueur est touche par une explosion */
            if (explosion_presente(e.explosions, e.joueur.ligne, e.joueur.colonne)) {
                joueur_tuer(&e.joueur);
            }

            /* Rendu graphique de la frame courante */
            affichage_jeu(&p, &e, niveau, temps_actuel_ms);

            /* Conditions de fin : defaite ou niveau nettoye */
            if (!e.joueur.vivant) {
                enregistrer_resultats(largeur, hauteur, e.joueur.score, temps_actuel_ms, 0);
                ecran_fin(largeur, hauteur, 0);
                en_jeu = 0;
            } else if (plateau_compter_destructibles(&p) == 0) {
                score_niveau_termine(&e.joueur.score, temps_ecoule_ms(debut_niveau));
                choix_f = ecran_fin(largeur, hauteur, 1);

                if (choix_f == MENU_FIN_NIVEAU_SUIVANT) {
                    temps_cumule_ms += temps_ecoule_ms(debut_niveau);
                    niveau++;
                    if (niveau_charger(&p, niveau, &depart)) {
                        initialiser_entites(&e, depart, e.joueur.score);
                        debut_niveau = temps_maintenant_ms();
                    } else {
                        /* Plus de niveau suivant : victoire finale */
                        enregistrer_resultats(largeur, hauteur, e.joueur.score, temps_cumule_ms, 1);
                        en_jeu = 0;
                    }
                } else {
                    enregistrer_resultats(largeur, hauteur, e.joueur.score, temps_actuel_ms, 1);
                    en_jeu = 0;
                }
            }

            /* Regulation du debit d'images (FPS) */
            if (en_jeu) {
                reste = DUREE_IMAGE_MS - temps_ecoule_ms(debut_frame);
                temps_attendre_ms(reste);
            }
        }
    }
}