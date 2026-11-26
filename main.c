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

static void dessiner_sol_3d(const Plateau *p, int l, int c, int x, int y) {
    MLV_Color couleur_sol;

    if ((l + c) % 2 == 0) {
        couleur_sol = MLV_rgba(52, 172, 82, 255);
    } else {
        couleur_sol = MLV_rgba(40, 148, 68, 255);
    }

    MLV_draw_filled_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, couleur_sol);
    MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(0, 0, 0, 25));

    /* Ombre portee projetee par un mur ou une caisse juste au-dessus */
    if (plateau_get(p, l - 1, c) != LIBRE) {
        MLV_draw_filled_rectangle(x, y, TAILLE_CASE, 14, MLV_rgba(0, 0, 0, 75));
        MLV_draw_filled_rectangle(x, y + 14, TAILLE_CASE, 6, MLV_rgba(0, 0, 0, 35));
    }

    /* Legere ombre portee sur la gauche (lumiere venant d'en haut a gauche) */
    if (plateau_get(p, l, c - 1) != LIBRE) {
        MLV_draw_filled_rectangle(x, y, 8, TAILLE_CASE, MLV_rgba(0, 0, 0, 40));
    }
}

static void dessiner_mur_solide_3d(int x, int y) {
    int h_face;
    int h_haut;

    h_face = TAILLE_CASE / 4;
    h_haut = TAILLE_CASE - h_face;

    /* Face superieure (toit du bloc) */
    MLV_draw_filled_rectangle(x, y, TAILLE_CASE, h_haut, MLV_rgba(120, 130, 150, 255));
    MLV_draw_filled_rectangle(x, y, TAILLE_CASE, 4, MLV_rgba(170, 182, 204, 255));
    MLV_draw_filled_rectangle(x, y, 4, h_haut, MLV_rgba(155, 168, 190, 255));
    MLV_draw_filled_rectangle(x + TAILLE_CASE - 4, y, 4, h_haut, MLV_rgba(88, 96, 114, 255));
    MLV_draw_filled_rectangle(x, y + h_haut - 3, TAILLE_CASE, 3, MLV_rgba(82, 90, 108, 255));
    MLV_draw_rectangle(x + 10, y + 10, TAILLE_CASE - 20, h_haut - 20, MLV_rgba(95, 104, 122, 255));

    /* Face avant verticale (donne l'illusion de hauteur) */
    MLV_draw_filled_rectangle(x, y + h_haut, TAILLE_CASE, h_face, MLV_rgba(55, 62, 78, 255));
    MLV_draw_filled_rectangle(x, y + TAILLE_CASE - 4, TAILLE_CASE, 4, MLV_rgba(35, 40, 52, 255));

    /* Contours nets */
    MLV_draw_line(x, y + h_haut, x + TAILLE_CASE - 1, y + h_haut, MLV_rgba(30, 34, 44, 255));
    MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(25, 28, 36, 255));
}

static void dessiner_mur_destructible_3d(int x, int y) {
    int h_face;
    int h_haut;

    h_face = TAILLE_CASE / 4;
    h_haut = TAILLE_CASE - h_face;

    /* Face superieure de la caisse en bois */
    MLV_draw_filled_rectangle(x, y, TAILLE_CASE, h_haut, MLV_rgba(225, 155, 72, 255));
    MLV_draw_filled_rectangle(x, y, TAILLE_CASE, 4, MLV_rgba(248, 198, 125, 255));
    MLV_draw_filled_rectangle(x, y, 4, h_haut, MLV_rgba(240, 182, 105, 255));

    /* Panneau renfonce et croisillon sur le dessus */
    MLV_draw_filled_rectangle(x + 10, y + 9, TAILLE_CASE - 20, h_haut - 18, MLV_rgba(195, 126, 52, 255));
    MLV_draw_rectangle(x + 10, y + 9, TAILLE_CASE - 20, h_haut - 18, MLV_rgba(130, 76, 26, 255));
    MLV_draw_line(x + 12, y + 11, x + TAILLE_CASE - 12, y + h_haut - 11, MLV_rgba(140, 82, 30, 255));
    MLV_draw_line(x + 12, y + h_haut - 11, x + TAILLE_CASE - 12, y + 11, MLV_rgba(140, 82, 30, 255));

    /* Face avant verticale avec planches */
    MLV_draw_filled_rectangle(x, y + h_haut, TAILLE_CASE, h_face, MLV_rgba(150, 88, 32, 255));
    MLV_draw_line(x + TAILLE_CASE / 3, y + h_haut, x + TAILLE_CASE / 3, y + TAILLE_CASE - 1, MLV_rgba(105, 58, 18, 255));
    MLV_draw_line(x + (2 * TAILLE_CASE) / 3, y + h_haut, x + (2 * TAILLE_CASE) / 3, y + TAILLE_CASE - 1, MLV_rgba(105, 58, 18, 255));
    MLV_draw_filled_rectangle(x, y + TAILLE_CASE - 4, TAILLE_CASE, 4, MLV_rgba(95, 52, 16, 255));

    /* Contours */
    MLV_draw_line(x, y + h_haut, x + TAILLE_CASE - 1, y + h_haut, MLV_rgba(95, 52, 16, 255));
    MLV_draw_rectangle(x, y, TAILLE_CASE, TAILLE_CASE, MLV_rgba(65, 35, 10, 255));
}

static void dessiner_bonus_3d(TypeBonus tb, int cx, int cy) {
    int rayon;
    MLV_Color c_haut;
    MLV_Color c_fond;
    MLV_Color c_texte;
    const char *lettre;

    rayon = TAILLE_CASE / 4;
    c_haut = MLV_COLOR_CYAN;
    c_fond = MLV_rgba(0, 125, 155, 255);
    c_texte = MLV_COLOR_BLACK;
    lettre = "B";

    if (tb == BONUS_FLAMME) {
        c_haut = MLV_rgba(235, 55, 55, 255);
        c_fond = MLV_rgba(145, 25, 25, 255);
        c_texte = MLV_COLOR_WHITE;
        lettre = "F";
    } else if (tb == BONUS_PATINS) {
        c_haut = MLV_rgba(245, 215, 45, 255);
        c_fond = MLV_rgba(165, 135, 15, 255);
        c_texte = MLV_COLOR_BLACK;
        lettre = "P";
    }

    /* Ombre au sol + epaisseur du jeton + dessus eclaire */
    MLV_draw_filled_ellipse(cx, cy + 16, rayon - 2, 7, MLV_rgba(0, 0, 0, 90));
    MLV_draw_filled_circle(cx, cy + 2, rayon, c_fond);
    MLV_draw_filled_circle(cx, cy - 3, rayon, c_haut);
    MLV_draw_filled_circle(cx - 6, cy - 10, 4, MLV_rgba(255, 255, 255, 140));
    MLV_draw_circle(cx, cy - 3, rayon, MLV_COLOR_WHITE);
    MLV_draw_text(cx - 4, cy - 9, lettre, c_texte);
}

static void dessiner_bombe_3d(int cx, int cy) {
    int rayon;

    rayon = TAILLE_CASE / 3;

    /* Ombre au sol */
    MLV_draw_filled_ellipse(cx, cy + 20, rayon - 2, 9, MLV_rgba(0, 0, 0, 110));

    /* Culot metallique et corps spherique */
    MLV_draw_filled_rectangle(cx - 6, cy - rayon - 4, 12, 8, MLV_rgba(130, 135, 145, 255));
    MLV_draw_filled_circle(cx, cy - 2, rayon, MLV_rgba(28, 30, 38, 255));
    MLV_draw_filled_circle(cx - 3, cy - 5, rayon - 5, MLV_rgba(52, 56, 68, 255));
    MLV_draw_filled_circle(cx - 9, cy - 11, 6, MLV_rgba(175, 185, 205, 190));

    /* Meche et etincelle */
    MLV_draw_line(cx, cy - rayon - 4, cx + 10, cy - rayon - 12, MLV_rgba(210, 185, 130, 255));
    MLV_draw_filled_circle(cx + 11, cy - rayon - 13, 6, MLV_COLOR_ORANGE);
    MLV_draw_filled_circle(cx + 11, cy - rayon - 13, 3, MLV_COLOR_YELLOW);
}

static void dessiner_joueur_3d(int cx, int cy) {
    int rayon;

    rayon = TAILLE_CASE / 3;

    /* Ombre au sol */
    MLV_draw_filled_ellipse(cx, cy + 22, rayon - 2, 9, MLV_rgba(0, 0, 0, 115));

    /* Volume spherique du personnage */
    MLV_draw_filled_circle(cx, cy - 2, rayon, MLV_rgba(20, 75, 185, 255));
    MLV_draw_filled_circle(cx - 2, cy - 6, rayon - 4, MLV_rgba(45, 130, 250, 255));
    MLV_draw_filled_circle(cx - 9, cy - 14, 6, MLV_rgba(175, 215, 255, 180));

    /* Visiere et yeux */
    MLV_draw_filled_rectangle(cx - 14, cy - 10, 28, 12, MLV_rgba(245, 235, 215, 255));
    MLV_draw_filled_rectangle(cx - 8, cy - 8, 4, 8, MLV_COLOR_BLACK);
    MLV_draw_filled_rectangle(cx + 4, cy - 8, 4, 8, MLV_COLOR_BLACK);
    MLV_draw_circle(cx, cy - 2, rayon, MLV_COLOR_WHITE);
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
                dessiner_mur_solide_3d(x, y);
            } else if (t == MUR_DESTRUCTIBLE) {
                dessiner_mur_destructible_3d(x, y);
            } else {
                dessiner_sol_3d(p, l, c, x, y);
            }

            tb = bonus_a(e->bonus, l, c);
            if (tb != BONUS_AUCUN) {
                dessiner_bonus_3d(tb, cx, cy);
            }

            if (bombe_presente(e->bombes, l, c)) {
                dessiner_bombe_3d(cx, cy);
            }

            if (explosion_presente(e->explosions, l, c)) {
                MLV_draw_filled_rectangle(x + 2, y + 2, TAILLE_CASE - 4, TAILLE_CASE - 4, MLV_rgba(230, 70, 20, 220));
                MLV_draw_filled_rectangle(x + 8, y + 8, TAILLE_CASE - 16, TAILLE_CASE - 16, MLV_COLOR_ORANGE);
                MLV_draw_filled_rectangle(x + 18, y + 18, TAILLE_CASE - 36, TAILLE_CASE - 36, MLV_COLOR_YELLOW);
            }
        }
    }

    if (e->joueur.vivant) {
        cx = e->joueur.colonne * TAILLE_CASE + TAILLE_CASE / 2;
        cy = e->joueur.ligne * TAILLE_CASE + TAILLE_CASE / 2;
        dessiner_joueur_3d(cx, cy);
    }

    total_s = (int)(temps_ms / 1000);
    if (total_s < 0) {
        total_s = 0;
    }
    min = total_s / 60;
    sec = total_s % 60;

    sprintf(hud, "Niveau %d | Temps: %02d:%02d | Score: %d | Bombes: %d | Portee: %d | [ECHAP] Pause",
            niveau, min, sec, e->joueur.score, e->joueur.bombes_max, e->joueur.portee);
    MLV_draw_filled_rectangle(0, 0, p->colonnes * TAILLE_CASE, 26, MLV_rgba(12, 18, 32, 215));
    MLV_draw_line(0, 26, p->colonnes * TAILLE_CASE, 26, MLV_COLOR_GOLD);
    MLV_draw_text(10, 6, hud, MLV_COLOR_GOLD);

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