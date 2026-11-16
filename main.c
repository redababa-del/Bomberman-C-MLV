#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <MLV/MLV_all.h>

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

#define TAILLE_CASE 80

static void initialiser_entites(Entites *e, Position depart, int score_precedent) {
    joueur_init(&e->joueur, depart.ligne, depart.colonne);
    e->joueur.score = score_precedent;
    touches_init(&e->touches);
    bombes_init(e->bombes);
    explosions_init(e->explosions);
    bonus_init(e->bonus);
}

static void enregistrer_resultats(int largeur, int hauteur, int score, long temps_ms, int a_gagne) {
    char *saisie;
    char nom[NOM_MAX];
    char fichier_scores[] = FICHIER_SCORES;
    char fichier_temps[] = FICHIER_TEMPS;
    Classement cl;
    int i, j;

    saisie = NULL;
    MLV_clear_window(MLV_rgba(20, 35, 65, 255));
    MLV_wait_input_box(
        largeur / 2 - 200, hauteur / 2 - 40,
        largeur / 2 + 200, hauteur / 2 + 40,
        MLV_COLOR_GOLD, MLV_COLOR_WHITE, MLV_rgba(10, 20, 40, 255),
        "Votre nom (sans espace) : ",
        &saisie
    );

    j = 0;
    if (saisie != NULL) {
        for (i = 0; saisie[i] != '\0' && j < NOM_MAX - 1; i++) {
            if (saisie[i] == ' ' || saisie[i] == '\t') {
                nom[j] = '_';
            } else {
                nom[j] = saisie[i];
            }
            j++;
        }
        free(saisie);
    }
    nom[j] = '\0';

    if (j == 0) {
        sprintf(nom, "Anonyme");
    }

    /* Enregistrement du score (plus grand = meilleur) */
    classement_init(&cl);
    classement_charger(&cl, fichier_scores, 1);
    classement_inserer(&cl, nom, score, 1);
    classement_sauver(&cl, fichier_scores);

    /* Enregistrement du meilleur temps uniquement si un niveau a ete gagne */
    if (a_gagne) {
        classement_init(&cl);
        classement_charger(&cl, fichier_temps, 0);
        classement_inserer(&cl, nom, (int)temps_ms, 0);
        classement_sauver(&cl, fichier_temps);
    }
}

static void afficher_jeu(const Plateau *p, const Entites *e, int niveau, long temps_ms) {
    int l, c, x, y, cx, cy;
    int total_s, min, sec;
    TypeCase t;
    TypeBonus tb;
    char hud[160];

    MLV_clear_window(MLV_COLOR_BLACK);

    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            x = c * TAILLE_CASE;
            y = l * TAILLE_CASE;
            cx = x + TAILLE_CASE / 2;
            cy = y + TAILLE_CASE / 2;
            t = plateau_get(p, l, c);

            if (t == MUR_SOLIDE) {
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(65, 65, 75, 255));
            } else if (t == MUR_DESTRUCTIBLE) {
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(210, 145, 70, 255));
            } else {
                MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(45, 160, 55, 255));
            }
            MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_COLOR_BLACK);

            tb = bonus_a(e->bonus, l, c);
            if (tb != BONUS_AUCUN) {
                if (tb == BONUS_BOMBE) {
                    MLV_draw_filled_circle(cx, cy, TAILLE_CASE / 4, MLV_COLOR_CYAN);
                    MLV_draw_text(cx - 4, cy - 6, "B", MLV_COLOR_BLACK);
                } else if (tb == BONUS_FLAMME) {
                    MLV_draw_filled_circle(cx, cy, TAILLE_CASE / 4, MLV_COLOR_RED);
                    MLV_draw_text(cx - 4, cy - 6, "F", MLV_COLOR_WHITE);
                } else if (tb == BONUS_PATINS) {
                    MLV_draw_filled_circle(cx, cy, TAILLE_CASE / 4, MLV_COLOR_YELLOW);
                    MLV_draw_text(cx - 4, cy - 6, "P", MLV_COLOR_BLACK);
                }
            }

            if (bombe_presente(e->bombes, l, c)) {
                MLV_draw_filled_circle(cx, cy, TAILLE_CASE / 3, MLV_COLOR_BLACK);
                MLV_draw_filled_circle(cx + 6, cy - 10, 5, MLV_COLOR_RED);
            }

            if (explosion_presente(e->explosions, l, c)) {
                MLV_draw_filled_rectangle(x + 4, y + 4, TAILLE_CASE - 8, TAILLE_CASE - 8, MLV_COLOR_ORANGE);
                MLV_draw_filled_rectangle(x + 14, y + 14, TAILLE_CASE - 28, TAILLE_CASE - 28, MLV_COLOR_YELLOW);
            }
        }
    }

    if (e->joueur.vivant) {
        cx = e->joueur.colonne * TAILLE_CASE + TAILLE_CASE / 2;
        cy = e->joueur.ligne * TAILLE_CASE + TAILLE_CASE / 2;
        MLV_draw_filled_circle(cx, cy, TAILLE_CASE / 3, MLV_rgba(30, 110, 240, 255));
        MLV_draw_circle(cx, cy, TAILLE_CASE / 3, MLV_COLOR_WHITE);
    }

    total_s = (int)(temps_ms / 1000);
    if (total_s < 0) {
        total_s = 0;
    }
    min = total_s / 60;
    sec = total_s % 60;

    sprintf(hud, "Niveau %d | Temps: %02d:%02d | Score: %d | Bombes: %d | Portee: %d | [ECHAP] Pause",
            niveau, min, sec, e->joueur.score, e->joueur.bombes_max, e->joueur.portee);
    MLV_draw_filled_rectangle(0, 0, p->colonnes * TAILLE_CASE, 24, MLV_rgba(0, 0, 0, 180));
    MLV_draw_text(10, 5, hud, MLV_COLOR_GOLD);

    MLV_actualise_window();
}

static void afficher_meilleurs_scores(int largeur, int hauteur) {
    Classement cl_scores, cl_temps;
    char fichier_scores[] = FICHIER_SCORES;
    char fichier_temps[] = FICHIER_TEMPS;
    char ligne[80];
    int i, cx, cy, col_gauche, col_droite, larg_carte, haut_carte;
    int sec, dix;
    MLV_Image *fond;

    classement_init(&cl_scores);
    classement_charger(&cl_scores, fichier_scores, 1);

    classement_init(&cl_temps);
    classement_charger(&cl_temps, fichier_temps, 0);

    fond = MLV_load_image("assets/image_scores.jpg");
    if (fond != NULL) {
        MLV_resize_image(fond, largeur, hauteur);
        MLV_draw_image(fond, 0, 0);
        MLV_free_image(fond);
    } else {
        MLV_clear_window(MLV_rgba(20, 35, 65, 255));
    }

    /* Deux cartes sombres centrees sous le titre SCORES */
    larg_carte = largeur / 3;
    if (larg_carte < 220) {
        larg_carte = 220;
    }
    haut_carte = hauteur - 250;
    if (haut_carte < 180) {
        haut_carte = 180;
    }

    col_gauche = largeur / 2 - larg_carte - 20;
    col_droite = largeur / 2 + 20;

    MLV_draw_filled_rectangle(col_gauche, 145, larg_carte, haut_carte, MLV_rgba(12, 22, 42, 210));
    MLV_draw_rectangle(col_gauche, 145, larg_carte, haut_carte, MLV_COLOR_GOLD);

    MLV_draw_filled_rectangle(col_droite, 145, larg_carte, haut_carte, MLV_rgba(12, 22, 42, 210));
    MLV_draw_rectangle(col_droite, 145, larg_carte, haut_carte, MLV_COLOR_GOLD);

    MLV_draw_text(col_gauche + 16, 160, "TOP 10 SCORES", MLV_COLOR_GOLD);
    if (cl_scores.nb == 0) {
        MLV_draw_text(col_gauche + 16, 195, "Aucun score enregistre.", MLV_COLOR_WHITE);
    } else {
        for (i = 0; i < cl_scores.nb; i++) {
            sprintf(ligne, "%2d. %-12s %d pts", i + 1, cl_scores.liste[i].nom, cl_scores.liste[i].valeur);
            MLV_draw_text(col_gauche + 16, 195 + i * 28, ligne, MLV_COLOR_WHITE);
        }
    }

    MLV_draw_text(col_droite + 16, 160, "TOP 10 MEILLEURS TEMPS", MLV_COLOR_GOLD);
    if (cl_temps.nb == 0) {
        MLV_draw_text(col_droite + 16, 195, "Aucun temps enregistre.", MLV_COLOR_WHITE);
    } else {
        for (i = 0; i < cl_temps.nb; i++) {
            sec = cl_temps.liste[i].valeur / 1000;
            dix = (cl_temps.liste[i].valeur % 1000) / 100;
            sprintf(ligne, "%2d. %-12s %d.%ds", i + 1, cl_temps.liste[i].nom, sec, dix);
            MLV_draw_text(col_droite + 16, 195 + i * 28, ligne, MLV_COLOR_WHITE);
        }
    }

    /* Petit bandeau sombre en bas pour le message de retour */
    MLV_draw_filled_rectangle(largeur / 2 - 135, hauteur - 52, 270, 28, MLV_rgba(12, 22, 42, 220));
    MLV_draw_text(largeur / 2 - 115, hauteur - 45, "Cliquez pour revenir au menu", MLV_COLOR_GOLD);

    MLV_actualise_window();
    MLV_wait_mouse(&cx, &cy);
}


int main(void) {
    Plateau p;
    Entites e;
    Position depart;
    int largeur, hauteur;
    int quitter_app, en_jeu;
    int niveau, choix_m, choix_p, choix_f, slot;
    long debut_frame, debut_niveau, temps_cumule_ms, temps_actuel_ms;
    long debut_pause, duree_pause, reste;
    MLV_Event ev;
    MLV_Keyboard_button touche;
    MLV_Button_state etat;

    srand((unsigned int)time(NULL));
    largeur = NIVEAU_COLONNES * TAILLE_CASE;
    hauteur = NIVEAU_LIGNES * TAILLE_CASE;

    MLV_create_window("Bomberman", "Bomberman", largeur, hauteur);

    quitter_app = 0;
    while (!quitter_app) {
        choix_m = menu_principal(largeur, hauteur);

        if (choix_m == MENU_QUITTER) {
            quitter_app = 1;
        } else if (choix_m == MENU_MEILLEURS_SCORES) {
            afficher_meilleurs_scores(largeur, hauteur);
        } else {
            en_jeu = 0;
            temps_cumule_ms = 0;

            if (choix_m == MENU_NOUVELLE_PARTIE) {
                niveau = 1;
                if (niveau_charger(&p, niveau, &depart)) {
                    initialiser_entites(&e, depart, 0);
                    en_jeu = 1;
                }
            } else if (choix_m == MENU_CHARGER_PARTIE) {
                slot = choix_slot(largeur, hauteur);
                if (slot != MENU_ANNULER && sauvegarde_charger(slot, &p, &e, &niveau, &temps_cumule_ms)) {
                    touches_init(&e.touches);
                    explosions_init(e.explosions);
                    en_jeu = 1;
                }
            }

            debut_niveau = temps_maintenant_ms();

            /* Boucle de jeu conforme a la Section 6 */
            while (en_jeu) {
                /* 1. Temps au debut de l'image */
                debut_frame = temps_maintenant_ms();
                temps_actuel_ms = temps_cumule_ms + temps_ecoule_ms(debut_niveau);

                /* 2. Au plus un evenement clavier par image */
                ev = MLV_get_event(&touche, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &etat);
                if (ev == MLV_KEY) {
                    if (etat == MLV_PRESSED && touche == MLV_KEYBOARD_SPACE) {
                        bombe_poser(&e, &p);
                    } else if (etat == MLV_PRESSED && touche == MLV_KEYBOARD_ESCAPE) {
                        debut_pause = temps_maintenant_ms();
                        choix_p = menu_pause(largeur, hauteur);
                        touches_init(&e.touches);

                        if (choix_p == MENU_PAUSE_SAUVEGARDER) {
                            slot = choix_slot(largeur, hauteur);
                            if (slot != MENU_ANNULER) {
                                sauvegarde_ecrire(slot, &p, &e, niveau, temps_actuel_ms);
                            }
                        } else if (choix_p == MENU_PAUSE_REVENIR_MENU_PRINCIPAL) {
                            en_jeu = 0;
                        }

                        duree_pause = temps_ecoule_ms(debut_pause);
                        bombes_decaler(e.bombes, duree_pause);
                        explosions_decaler(e.explosions, duree_pause);
                        debut_niveau += duree_pause;
                    } else {
                        touches_maj(&e.touches, touche, etat);
                    }
                }

                if (!en_jeu) {
                    break;
                }

                /* 3. Mise a jour des entites et resolution des collisions */
                joueur_maj(&e, &p);
                bonus_ramasser(&e);
                bombes_maj(&e, &p);
                explosions_maj(e.explosions);

                if (explosion_presente(e.explosions, e.joueur.ligne, e.joueur.colonne)) {
                    joueur_tuer(&e.joueur);
                }

                /* 4. Un seul affichage (MLV_actualise_window) par image */
                afficher_jeu(&p, &e, niveau, temps_actuel_ms);

                /* 5. Verification de fin de niveau / partie */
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
                            enregistrer_resultats(largeur, hauteur, e.joueur.score, temps_cumule_ms, 1);
                            en_jeu = 0;
                        }
                    } else {
                        enregistrer_resultats(largeur, hauteur, e.joueur.score, temps_actuel_ms, 1);
                        en_jeu = 0;
                    }
                }

                /* 6. Limitation du tempo (FPS) */
                reste = DUREE_IMAGE_MS - temps_ecoule_ms(debut_frame);
                temps_attendre_ms(reste);
            }
        }
    }

    MLV_free_window();
    return 0;
}
