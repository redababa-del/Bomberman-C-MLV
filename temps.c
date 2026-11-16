#include <time.h>
#include "temps.h"

/* Renvoie le temps courant en millisecondes (horloge systeme). */
long temps_maintenant_ms(void)
{
    struct timespec t;

    clock_gettime(CLOCK_REALTIME, &t);
    return t.tv_sec * 1000L + t.tv_nsec / 1000000L;
}

/* Renvoie le nombre de millisecondes coules depuis l'instant 'debut'. */
long temps_ecoule_ms(long debut)
{
    return temps_maintenant_ms() - debut;
}

/* Attend 'ms' millisecondes (ne fait rien si 'ms' est negatif ou nul). */
void temps_attendre_ms(long ms)
{
    struct timespec t;

    if (ms <= 0)
        return;
    t.tv_sec = ms / 1000;
    t.tv_nsec = (ms % 1000) * 1000000L;
    nanosleep(&t, NULL);
}