#ifndef TEMPS_H
#define TEMPS_H

#include <time.h>


void temps_capturer(struct timespec *t);

double temps_ecoule_sec(struct timespec debut, struct timespec fin);

void temps_attendre_sec(double secondes);


#endif