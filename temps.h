#ifndef TEMPS_H
#define TEMPS_H

<<<<<<< HEAD
/**
 * @file temps.h
 * @brief Horloge systeme et temps de jeu (fige pendant la pause).
 */

/* Horloge de jeu : mesure le temps ecoule HORS pauses */
typedef struct {
    long origine_ms;        /* instant (reel) de creation de l'horloge */
    long pause_cumulee_ms;  /* duree totale des pauses terminees */
    long debut_pause_ms;    /* instant (reel) du debut de la pause en cours */
    int  en_pause;          /* 1 si le jeu est actuellement en pause */
} Horloge;

#define TEMPS_TEXTE_TAILLE 8   /* taille minimale du texte "MM:SS" + '\0' */

long temps_reel_ms(void);
void temps_formater(long ms, char *texte);

void horloge_init(Horloge *h);
void horloge_mettre_en_pause(Horloge *h);
void horloge_reprendre(Horloge *h);
long horloge_temps_jeu_ms(Horloge *h);
=======
#include "types.h"
#include "plateau.h"

/* temps courant en ms */
void temps_maintenant_ms();

/* duree(ms) ecoulees depuis instant debut */
long temps_ecoule_ms(long debut);

/* attend 'ms' ms et fait rien si ms est negatif */
void temps_attendre_ms(long ms);
>>>>>>> e25c69e70db39de1a4684db8c8036af306534f3d

#endif