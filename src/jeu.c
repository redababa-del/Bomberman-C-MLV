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

/* Initialise toutes les entites du niveau. */
static void initialiser_entites(Entites *e, Position depart, int score_precedent) {
    joueur_init(&e->joueur, depart.ligne, depart.colonne);
    e->joueur.score = score_precedent;

    touches_init(&e->touches);
    bombes_init(e->bombes);
    explosions_init(e->explosions);
    bonus_init(e->bonus);
}

/* Enregistre le score et le meilleur temps du joueur. */
static void enregistrer_resultats(int largeur, int hauteur, int score, long meilleur_temps_ms) {
    char nom[NOM_MAX];
    char fichier_scores[] = FICHIER_SCORES;
    char fichier_temps[] = FICHIER_TEMPS;
    Classement cl;

    affichage_saisir_nom(largeur, hauteur, nom, NOM_MAX);

    classement_charger(&cl, fichier_scores, 1);
    classement_inserer(&cl, nom, score, 1);
    classement_sauver(&cl, fichier_scores);

    if (meilleur_temps_ms >= 0) {
        classement_charger(&cl, fichier_temps, 0);
        classement_inserer(&cl, nom, (int)meilleur_temps_ms, 0);
        classement_sauver(&cl, fichier_temps);
    }
}

/* Gere les touches et les actions du menu pause. */
static void gerer_evenements(Entites *e, Plateau *p, int largeur, int hauteur,
                             int niveau, long temps_actuel_ms, long *debut_niveau, int *en_jeu) {
    MLV_Event ev;
    MLV_Keyboard_button touche;
    MLV_Button_state etat;
    int choix_p, slot;
    long debut_pause, duree_pause;

    ev = MLV_get_event(&touche, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &etat);

    if (ev == MLV_KEY) {
        if (etat == MLV_PRESSED && touche == MLV_KEYBOARD_SPACE) {
            bombe_poser(e, p);
        } else if (etat == MLV_PRESSED && touche == MLV_KEYBOARD_ESCAPE) {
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

            /* Compense le temps passe dans le menu pause. */
            duree_pause = temps_ecoule_ms(debut_pause);
            bombes_decaler(e->bombes, duree_pause);
            explosions_decaler(e->explosions, duree_pause);
            *debut_niveau += duree_pause;
        } else {
            touches_maj(&e->touches, touche, etat);
        }
    }
}

/* Lance une nouvelle partie ou charge une sauvegarde. */
void jeu_lancer_partie(int largeur, int hauteur, int charger_sauvegarde) {
    Plateau p;
    Entites e;
    Position depart;
    int en_jeu, niveau, slot, choix_f;
    int chrono_valide;
    long debut_frame, debut_niveau;
    long temps_cumule_ms, temps_actuel_ms, reste;
    long meilleur_temps_ms, duree_niveau;

    en_jeu = 0;
    niveau = 1;
    temps_cumule_ms = 0;
    meilleur_temps_ms = -1;
    chrono_valide = !charger_sauvegarde;

    /* Initialise le niveau ou charge une sauvegarde. */
    if (!charger_sauvegarde) {
        if (niveau_charger(&p, niveau, &depart)) {
            initialiser_entites(&e, depart, 0);
            en_jeu = 1;
        }
    } else {
        slot = choix_slot(largeur, hauteur);

        if (slot != MENU_ANNULER &&
            sauvegarde_charger(slot, &p, &e, &niveau, &temps_cumule_ms)) {
            touches_init(&e.touches);
            explosions_init(e.explosions);
            en_jeu = 1;
        }
    }

    debut_niveau = temps_maintenant_ms();

    /* Boucle principale du jeu. */
    while (en_jeu) {
        debut_frame = temps_maintenant_ms();
        temps_actuel_ms = temps_cumule_ms + temps_ecoule_ms(debut_niveau);

        gerer_evenements(&e, &p, largeur, hauteur, niveau,
                         temps_actuel_ms, &debut_niveau, &en_jeu);

        if (en_jeu) {
            /* Met a jour les entites du jeu. */
            joueur_maj(&e, &p);
            bonus_ramasser(&e);
            bombes_maj(&e, &p);
            explosions_maj(e.explosions);

            /* Tue le joueur s'il touche une explosion. */
            if (explosion_presente(e.explosions, e.joueur.ligne, e.joueur.colonne)) {
                joueur_tuer(&e.joueur);
            }

            affichage_jeu(&p, &e, niveau, temps_actuel_ms);

            /* Termine la partie si le joueur perd. */
            if (!e.joueur.vivant) {
                enregistrer_resultats(largeur, hauteur, e.joueur.score, meilleur_temps_ms);
                ecran_fin(largeur, hauteur, 0);
                en_jeu = 0;

            /* Passe au niveau suivant si tous les murs sont detruits. */
            } else if (plateau_compter_destructibles(&p) == 0) {
                duree_niveau = temps_ecoule_ms(debut_niveau);

                score_niveau_termine(&e.joueur.score, duree_niveau);

                if (chrono_valide &&
                    (meilleur_temps_ms < 0 || duree_niveau < meilleur_temps_ms)) {
                    meilleur_temps_ms = duree_niveau;
                }

                choix_f = ecran_fin(largeur, hauteur, 1);

                if (choix_f == MENU_FIN_NIVEAU_SUIVANT) {
                    temps_cumule_ms += duree_niveau;
                    niveau++;

                    if (niveau_charger(&p, niveau, &depart)) {
                        initialiser_entites(&e, depart, e.joueur.score);
                        debut_niveau = temps_maintenant_ms();
                        chrono_valide = 1;
                    } else {
                        /* Enregistre le score apres le dernier niveau. */
                        enregistrer_resultats(largeur, hauteur, e.joueur.score, meilleur_temps_ms);
                        en_jeu = 0;
                    }
                } else {
                    enregistrer_resultats(largeur, hauteur, e.joueur.score, meilleur_temps_ms);
                    en_jeu = 0;
                }
            }

            /* Maintient la frequence d'affichage. */
            if (en_jeu) {
                reste = DUREE_IMAGE_MS - temps_ecoule_ms(debut_frame);
                temps_attendre_ms(reste);
            }
        }
    }
}
