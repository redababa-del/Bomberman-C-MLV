#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

/*
  Module de sauvegarde et de chargement de partie.
  Gere les 4 emplacements de sauvegarde au format texte
  dans le dossier "saves/" (slot1.txt a slot4.txt).
 */

/* Inclusions necessaires pour connaitre les structures Plateau et Entites */
#include "plateau.h"
#include "types.h"

/* Nombre total d'emplacements de sauvegarde disponibles (1 a 4) */
#define NB_SLOTS 4

/* Modele du chemin des fichiers de sauvegarde (%d sera remplace par le slot) */
#define FORMAT_FICHIER_SLOT "saves/slot%d.txt"

/*
  Verifie si une sauvegarde valide existe deja dans l'emplacement demande.
  Parametre :
    - slot : numero de l'emplacement (entre 1 et NB_SLOTS)
  Retour : 1 si le fichier existe et peut etre ouvert, 0 sinon.
 */
int sauvegarde_existe (int slot);

/*
  Enregistre l'etat complet de la partie en cours dans un fichier texte.
  Parametres :
    - slot : numero de l'emplacement choisi (entre 1 et NB_SLOTS)
    - p : pointeur vers le plateau actuel (dimensions et grille)
   - e : pointeur vers les entites (joueur, score, bombes, bonus)
    - niveau : numero du niveau en cours
    - temps_ecoule_ms : temps de jeu ecoule hors pauses en millisecondes
  Retour : 1 si la sauvegarde a reussi, 0 en cas d'erreur (slot invalide ou fichier).
 */
int sauvegarde_ecrire (int slot, Plateau *p, Entites *e, int niveau, long temps_ecoule_ms);

/*
  Charge une partie sauvegardee depuis un emplacement et verifie ses donnees.
  Parametres :
    - slot : numero de l'emplacement a charger (entre 1 et NB_SLOTS)
    - p : pointeur vers le plateau a remplir
    - e : pointeur vers les entites a remplir
    - niveau : adresse de la variable qui recevra le numero du niveau
    - temps_ecoule_ms : adresse de la variable qui recevra le temps ecoule
  Retour : 1 si le chargement est valide, 0 si le slot est vide.
 */
int sauvegarde_charger(int slot, Plateau *p, Entites *e, int *niveau, long *temps_ecoule_ms);




#endif
