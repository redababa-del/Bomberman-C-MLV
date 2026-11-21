/* test_b.c : test de la partie B (joueur, bombes, explosions, bonus)
   sur le plateau de A. Fichier jetable : ne pas le mettre dans l'archive. */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <MLV/MLV_all.h>

#include "types.h"
#include "plateau.h"
#include "temps.h"
#include "joueur.h"
#include "bombe.h"
#include "explosion.h"
#include "bonus.h"

#define TAILLE_CASE 60

/* Dessine un carré plein dans la case (ligne, colonne), avec une marge. */
static void dessiner_carre(int ligne, int colonne, int marge, MLV_Color couleur)
{
    MLV_draw_filled_rectangle(colonne * TAILLE_CASE + marge,
                              ligne * TAILLE_CASE + marge,
                              TAILLE_CASE - 2 * marge,
                              TAILLE_CASE - 2 * marge, couleur);
}

/* Dessine le plateau : sol et murs. */
/* Dessine le plateau : sol, murs et bordure noire de chaque case. */
static void afficher_plateau(const Plateau *p)
{
    int l, c;
    TypeCase t;

    for (l = 0; l < p->lignes; l++) {
        for (c = 0; c < p->colonnes; c++) {
            t = plateau_get(p, l, c);
            if (t == MUR_SOLIDE)
                dessiner_carre(l, c, 0, MLV_COLOR_DARK_GREY);
            else if (t == MUR_DESTRUCTIBLE)
                dessiner_carre(l, c, 0, MLV_COLOR_BROWN);
            else
                dessiner_carre(l, c, 0, MLV_COLOR_DARK_GREEN);

            /* Bordure noire */
            MLV_draw_rectangle(c * TAILLE_CASE, l * TAILLE_CASE,
                               TAILLE_CASE, TAILLE_CASE, MLV_COLOR_BLACK);
        }
    }
}

/* Dessine les bonus, les bombes, les flammes puis le joueur. */
static void afficher_entites(const Entites *e)
{
    int i;
    MLV_Color couleur;

    for (i = 0; i < MAX_BONUS; i++) {
        if (e->bonus[i].actif) {
            if (e->bonus[i].type == BONUS_BOMBE)
                couleur = MLV_rgba(60, 120, 255, 255);
            else if (e->bonus[i].type == BONUS_FLAMME)
                couleur = MLV_rgba(255, 60, 60, 255);
            else
                couleur = MLV_rgba(255, 230, 60, 255);
            dessiner_carre(e->bonus[i].ligne, e->bonus[i].colonne, 20, couleur);
        }
    }
    for (i = 0; i < MAX_BOMBES; i++) {
        if (e->bombes[i].actif)
            MLV_draw_filled_circle(e->bombes[i].colonne * TAILLE_CASE + TAILLE_CASE / 2,
                                   e->bombes[i].ligne * TAILLE_CASE + TAILLE_CASE / 2,
                                   TAILLE_CASE / 3, MLV_COLOR_BLACK);
    }
    for (i = 0; i < MAX_EXPLOSIONS; i++) {
        if (e->explosions[i].actif)
            dessiner_carre(e->explosions[i].ligne, e->explosions[i].colonne, 6,
                           MLV_rgba(255, 140, 0, 255));
    }
    if (e->joueur.vivant)
        dessiner_carre(e->joueur.ligne, e->joueur.colonne, 12, MLV_COLOR_BLUE);
}

int main(void)
{
    static Entites e;
    Plateau p;
    MLV_Keyboard_button touche;
    MLV_Button_state etat;
    MLV_Event evenement;
    long debut;
    int quitter = 0;

    srand((unsigned int)time(NULL));
    if (!plateau_init(&p, 11, 13)) {
        printf("Erreur d'allocation memoire.\n");
        return 1;
    }
    plateau_poser_bordure_et_piliers(&p);
    plateau_set(&p, 1, 3, MUR_DESTRUCTIBLE);
    plateau_set(&p, 3, 1, MUR_DESTRUCTIBLE);
    plateau_set(&p, 1, 5, MUR_DESTRUCTIBLE);
    plateau_set(&p, 3, 3, MUR_DESTRUCTIBLE);
    plateau_set(&p, 3, 5, MUR_DESTRUCTIBLE);
    plateau_set(&p, 5, 3, MUR_DESTRUCTIBLE);

    joueur_init(&e.joueur, 1, 1);
    touches_init(&e.touches);
    bombes_init(e.bombes);
    explosions_init(e.explosions);
    bonus_init(e.bonus);

    MLV_create_window("Test B", "Test B",
                      p.colonnes * TAILLE_CASE, p.lignes * TAILLE_CASE);

    while (!quitter) {
        /* Récupération du temps au début de l'image */
        debut = temps_maintenant_ms();

        /* Affichage de l'image courante */
        afficher_plateau(&p);
        afficher_entites(&e);
        MLV_actualise_window();

        /* Au plus un événement clavier par image */
        evenement = MLV_get_event(&touche, NULL, NULL, NULL, NULL,
                                  NULL, NULL, NULL, &etat);

        /* Résolution des événements */
        if (evenement == MLV_KEY) {
            touches_maj(&e.touches, touche, etat);
            if (etat == MLV_PRESSED && touche == MLV_KEYBOARD_SPACE)
                bombe_poser(&e, &p);
            if (etat == MLV_PRESSED && touche == MLV_KEYBOARD_ESCAPE)
                quitter = 1;
        }

        /* Mise à jour du jeu */
        joueur_maj(&e, &p);
        bombes_maj(&e, &p);
        explosions_maj(e.explosions);

        /* Résolution des collisions */
        if (explosion_presente(e.explosions, e.joueur.ligne, e.joueur.colonne)) {
            joueur_tuer(&e.joueur);
            printf("Perdu : le joueur est touche par une explosion.\n");
            quitter = 1;
        }
        if (bonus_ramasser(&e))
            printf("Bonus ramasse : bombes max = %d, portee = %d, delai de pas = %ld ms\n",
                   e.joueur.bombes_max, e.joueur.portee, e.joueur.delai_pas_ms);

        /* Attente si l'image a été trop rapide */
        temps_attendre_ms(DUREE_IMAGE_MS - temps_ecoule_ms(debut));
    }

    /* Dernière image, pour voir comment ça s'est fini */
    afficher_plateau(&p);
    afficher_entites(&e);
    MLV_actualise_window();
    MLV_wait_seconds(2);

    MLV_free_window();
    return 0;
}