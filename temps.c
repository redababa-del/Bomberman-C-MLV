#include "temps.h"

void temps_capturer(struct timespec *t) {
    clock_gettime(CLOCK_REALTIME, t);
}

double temps_ecoule_sec(struct timespec debut, struct timespec fin) {
    double sec = (double)(fin.tv_sec - debut.tv_sec);
    double nsec = (double)(fin.tv_nsec - debut.tv_nsec) / 1000000000.0;
    return sec + nsec;
}

void temps_attendre_sec(double secondes) {
    struct timespec attente;

    if (secondes <= 0.0) {
        return;
    }

    attente.tv_sec = (time_t)secondes;
    attente.tv_nsec = (long)((secondes - (double)attente.tv_sec) * 1000000000.0);

    if (attente.tv_nsec >= 1000000000L) {
        attente.tv_sec += 1;
        attente.tv_nsec -= 1000000000L;
    } else if (attente.tv_nsec < 0L) {
        attente.tv_nsec = 0L;
    }

    nanosleep(&attente, NULL);
}