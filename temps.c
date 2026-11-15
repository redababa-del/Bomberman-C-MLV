#include <stdio.h>
#include <time.h>
#include "temps.h"

/* Horloge utilisee, comme dans la boucle de jeu de l'enonce */
#define CLOCK_JEU CLOCK_REALTIME

/* Temps reel en millisecondes */
long temps_reel_ms(void) {
    struct timespec ts;

    clock_gettime(CLOCK_JEU, &ts);
    return (long)ts.tv_sec * 1000L + ts.tv_nsec / 1000000L;
}

/**
 * @brief Ecrit une duree au format "MM:SS" (99:59 au maximum) dans texte,
 *        pour le chronometre. texte doit avoir TEMPS_TEXTE_TAILLE cases.
 */
void temps_formater(long ms, char *texte) {
    long secondes;
    long minutes;

    secondes = ms / 1000;
    if (secondes < 0) {
        secondes = 0;
    }
    minutes = secondes / 60;
    if (minutes > 99) {
        minutes = 99;
    }
    sprintf(texte, "%02ld:%02ld", minutes, secondes % 60);
}

/* Demarre l'horloge : le temps de jeu vaut 0 a cet instant, hors pause */
void horloge_init(Horloge *h) {
    h->origine_ms = temps_reel_ms();
    h->pause_cumulee_ms = 0;
    h->debut_pause_ms = 0;
    h->en_pause = 0;
}

/* Debut de pause : on note l'instant. Sans effet si deja en pause. */
void horloge_mettre_en_pause(Horloge *h) {
    if (!h->en_pause) {
        h->en_pause = 1;
        h->debut_pause_ms = temps_reel_ms();
    }
}

/* Fin de pause : on ajoute la duree de la pause au cumul */
void horloge_reprendre(Horloge *h) {
    if (h->en_pause) {
        h->pause_cumulee_ms += temps_reel_ms() - h->debut_pause_ms;
        h->en_pause = 0;
    }
}

/**
 * @brief Temps de jeu = temps reel - pauses. En pause, la valeur est figee.
 *        Bombes, explosions et chrono utilisent CE temps : aucun decalage
 *        a gerer apres une pause.
 */
long horloge_temps_jeu_ms(Horloge *h) {
    long reference;

    if (h->en_pause) {
        reference = h->debut_pause_ms;
    } else {
        reference = temps_reel_ms();
    }
    return reference - h->origine_ms - h->pause_cumulee_ms;
}