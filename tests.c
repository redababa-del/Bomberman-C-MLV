/* Petit programme de test des modules de la personne A (sans MLV) */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "plateau.h"
#include "niveau.h"
#include "temps.h"
#include "bonus.h"
#include "score.h"

/* Attente active de `ms` millisecondes (suffisant pour ce test) */
void attendre_ms(long ms) {
    long debut;

    debut = temps_reel_ms();
    while (temps_reel_ms() - debut < ms) {
    }
}

/* Charge et affiche les niveaux 1 a 4 */
void test_niveaux(void) {
    Plateau p;
    Position dep;
    int n;

    for (n = 1; n <= 4; n++) {
        if (niveau_charger(&p, n, &dep)) {
            printf("Niveau %d : depart (%d,%d), viable=%d, murs=%d\n",
                   n, dep.ligne, dep.colonne, niveau_est_viable(&p, dep),
                   plateau_compter_destructibles(&p));
            plateau_afficher_ascii(&p);
        } else {
            printf("Niveau %d : echec\n", n);
        }
    }
}

/* Un plateau ou un mur est emmure doit etre declare non viable */
void test_viabilite_negative(void) {
    Plateau p;
    Position dep;

    dep.ligne = 1;
    dep.colonne = 1;
    plateau_init(&p, 5, 5);
    plateau_poser_bordure_et_piliers(&p);
    plateau_set(&p, 1, 2, MUR_SOLIDE);
    plateau_set(&p, 2, 3, MUR_SOLIDE);
    plateau_set(&p, 1, 3, MUR_DESTRUCTIBLE);
    printf("Plateau emmure : viable=%d (attendu 0)\n",
           niveau_est_viable(&p, dep));
}

/* Dimensions invalides : doivent etre refusees sans planter */
void test_dimensions(void) {
    Plateau p;

    printf("Dimensions 4x5 : %d, 99x99 : %d, 9x11 : %d (attendu 0 0 1)\n",
           plateau_init(&p, 4, 5), plateau_init(&p, 99, 99),
           plateau_init(&p, 9, 11));
}

/* Le temps de jeu ne doit pas compter la pause */
void test_horloge(void) {
    Horloge h;

    horloge_init(&h);
    attendre_ms(200);
    printf("Apres 200 ms : %ld ms de jeu\n", horloge_temps_jeu_ms(&h));
    horloge_mettre_en_pause(&h);
    attendre_ms(300);
    horloge_reprendre(&h);
    printf("Apres 300 ms de pause : %ld ms de jeu (attendu ~200)\n",
           horloge_temps_jeu_ms(&h));
}

/* Apparition, ramassage et effet des bonus */
void test_bonus(void) {
    ListeBonus b;
    TypeBonus t;
    int bombes;
    int portee;
    int delai;
    int i;

    bombes = 1;
    portee = 2;
    delai = 200;
    bonus_init(&b);
    for (i = 0; i < 30; i++) {
        bonus_tenter_apparition(&b, 3, 3 + (i % 5));
    }
    printf("Bonus apparus sur 30 murs detruits : %d (attendu ~10)\n", b.nb);
    while (bonus_ramasser(&b, 3, 3, &t)) {
        bonus_appliquer(t, &bombes, &portee, &delai);
    }
    printf("Apres ramassage en (3,3) : bombes=%d portee=%d delai=%d\n",
           bombes, portee, delai);
}

/* Formule du score : 1 niveau en 30 s, 2 murs, 1 bonus */
void test_score(void) {
    int score;

    score = 0;
    score_niveau_termine(&score, 30000L);
    score_mur_detruit(&score);
    score_mur_detruit(&score);
    score_bonus_ramasse(&score);
    printf("Score : %d (attendu 100 + 450 + 20 + 20 = 590)\n", score);
    printf("Rapidite a 200 s : %d (attendu 0)\n",
           score_points_rapidite(200000L));
}

/* Classement : tri, limite a 10, noms avec espaces, sauvegarde, relecture */
void test_classement(void) {
    Classement c;
    Classement relu;
    FILE *fichier;
    int i;

    classement_init(&c);
    for (i = 0; i < 12; i++) {
        classement_inserer(&c, "Joueur", i * 10, 1);
    }
    classement_inserer(&c, "Abdoulaye", 55, 1);
    printf("Apres 13 insertions : %d lignes (attendu 10), premier %d (110)\n",
           c.nb, c.liste[0].valeur);
    classement_afficher(&c);
    classement_sauver(&c, "test_scores.txt");
    classement_charger(&relu, "test_scores.txt", 1);
    printf("Relecture : %d lignes, premier %d, nom '%s'\n", relu.nb,
           relu.liste[0].valeur, relu.liste[0].nom);

    classement_charger(&relu, "test_absent.txt", 1);
    printf("Fichier absent : %d lignes (attendu 0), fichier cree\n", relu.nb);
    remove("test_absent.txt");

    fichier = fopen("test_scores.txt", "w");
    fprintf(fichier, "alice 300\nbob\nxyz abc\n");
    fclose(fichier);
    classement_charger(&relu, "test_scores.txt", 1);
    printf("Fichier abime : %d ligne lue (attendu 1)\n", relu.nb);
    remove("test_scores.txt");
}

/* Chrono au format MM:SS et classement de temps (plus petit = meilleur) */
void test_chrono_temps(void) {
    char texte[TEMPS_TEXTE_TAILLE];
    Classement c;

    temps_formater(125000L, texte);
    printf("125000 ms -> %s (attendu 02:05)\n", texte);
    classement_init(&c);
    classement_inserer(&c, "lent", 90000, 0);
    classement_inserer(&c, "rapide", 45000, 0);
    printf("Meilleur temps : %s (attendu rapide)\n", c.liste[0].nom);
}

int main(void) {
    srand(time(NULL));   /* UNE seule fois, au lancement du jeu */
    test_niveaux();
    test_viabilite_negative();
    test_dimensions();
    test_horloge();
    test_bonus();
    test_score();
    test_classement();
    test_chrono_temps();
    exit(EXIT_SUCCESS);
}
