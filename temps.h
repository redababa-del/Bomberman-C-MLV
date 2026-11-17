#ifndef TEMPS_H
#define TEMPS_H

/* Renvoie le temps courant en ms */
long temps_maintenant_ms();

/* Renvoie le nombre de millisecondes ecoulees depuis l'instant 'debut' */
long temps_ecoule_ms(long debut);

/* Attend 'ms' millisecondes (ne fait rien si 'ms' est negatif ou nul) */
void temps_attendre_ms(long ms);

#endif
