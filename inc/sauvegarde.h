#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "plateau.h"
#include "types.h"

#define NB_SLOTS 4    /* slots de sauvegarde */

/* Chemin d'un fichier sauvegarde (%d = numero du slot) */
#define FORMAT_FICHIER_SLOT "saves/slot%d.txt"

/* 1 si file existe et s'ouvre 0 sinon*/
int sauvegarde_existe(int slot);

/* sauvegarde tt les infos d'une partie : 1 si fait 0 sinon */
int sauvegarde_ecrire(int slot, Plateau *p, Entites *e, int niveau, long temps_ecoule_ms);

/* Charge une partie depuis un slot : 1 si fait 0 sinon */
int sauvegarde_charger(int slot, Plateau *p, Entites *e, int *niveau, long *temps_ecoule_ms);

#endif
