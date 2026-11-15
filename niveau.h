#ifndef NIVEAU_H
#define NIVEAU_H

#include "plateau.h"

#define NIVEAU_LIGNES 9  /*dimensions de niveaux : impaires */
#define NIVEAU_COLONNES 11 /* et inferieures aux tailles maximales */

int niveau_charger(Plateau *p, int numero, Position *depart);
int niveau_est_viable(Plateau *p, Position depart);

#endif

/* -> Dimensions de la carte : Définit la taille de la grille de jeu à 9 lignes par 11 colonnes (les valeurs sont bloquées sur des nombres impairs comme prévu).

   -> Génération des niveaux (niveau_charger) : Prépare la fonction qui chargera le niveau 1 en dur, et générera les niveaux suivants de manière aléatoire en y plaçant le joueur.

   -> Contrôle de jouabilité (niveau_est_viable) : Déclare le test qui vérifiera que le niveau généré aléatoirement n'est pas bloqué (pour éviter que le joueur soit enfermé dès le départ).

   -> Dépendance : Le fichier s'appuie logiquement sur plateau.h qu'on a déjà validé. */