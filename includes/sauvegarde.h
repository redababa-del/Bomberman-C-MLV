#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "plateau.h"
#include "types.h"

/*
  Sauvegarde et chargement d'une partie.
  4 emplacements (slots), un fichier texte chacun :
  saves/slot1.txt a saves/slot4.txt.
 */

/* Nombre d'emplacements de sauvegarde */
#define NB_SLOTS 4

/* Chemin d'un fichier de sauvegarde (%d = numero du slot) */
#define FORMAT_FICHIER_SLOT "saves/slot%d.txt"

/*
  Le slot contient-il une sauvegarde ?
  slot : numero de 1 a NB_SLOTS
  Retour : 1 si le fichier existe et s'ouvre, 0 sinon.
 */
int sauvegarde_existe(int slot);

/*
  Ecrit la partie en cours dans un slot.
  slot : numero de 1 a NB_SLOTS
  p, e : plateau et entites (joueur, bombes, bonus) a sauvegarder
  niveau : niveau en cours
  temps_ecoule_ms : temps de jeu ecoule, hors pauses
  Retour : 1 si reussi, 0 en cas d'erreur (slot invalide ou fichier).
 */
int sauvegarde_ecrire(int slot, Plateau *p, Entites *e, int niveau, long temps_ecoule_ms);

/*
  Charge une partie depuis un slot et verifie les donnees lues.
  slot : numero de 1 a NB_SLOTS
  p, e : plateau et entites a remplir
  niveau, temps_ecoule_ms : recoivent le niveau et le temps ecoule
  Retour : 1 si le chargement a reussi, 0 si le slot est vide ou le fichier invalide.
 */
int sauvegarde_charger(int slot, Plateau *p, Entites *e, int *niveau, long *temps_ecoule_ms);

#endif
