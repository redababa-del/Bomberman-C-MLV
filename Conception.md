# Fiche de conception : Bomberman (C + MLV)

## 1. Plateau de jeu

- Grille de 11 lignes × 13 colonnes.
- Dimensions impaires pour respecter la disposition des piliers.
- Trois types de cases :
  - `LIBRE` : accessible au joueur.
  - `MUR_SOLIDE` : bloque le joueur et les explosions.
  - `MUR_DESTRUCTIBLE` : bloque le joueur et peut être détruit par une explosion.
- Position initiale du joueur : `[1][1]`.
- Les bombes sont stockées dans un tableau séparé du plateau.

## 2. Déplacements du joueur

- Déplacement continu avec des coordonnées réelles `x` et `y`.
- Contrôles : flèches directionnelles et ZQSD.
- Espace pour poser une bombe.
- Échap ou P pour mettre en pause.
- Les touches maintenues permettent de continuer le déplacement.
- La vitesse dépend des bonus récupérés.
- Les collisions sont vérifiées aux quatre coins du joueur.
- Le joueur ne traverse ni les murs ni les bombes.

## 3. Bombes et explosions

- Une bombe explose après 2 secondes.
- Portée initiale de 2 cases.
- Une bombe possède une position, une portée et un instant de pose.
- Les explosions se propagent dans les quatre directions.
- Les murs solides arrêtent les explosions.
- Les murs destructibles sont détruits et arrêtent la propagation.
- Les flammes restent visibles pendant 0,5 seconde.
- Une explosion touchant le joueur entraîne sa défaite.

## 4. Collisions et fin de partie

Les collisions sont vérifiées pendant la mise à jour du jeu.

- Le joueur ne peut pas traverser les obstacles.
- Les explosions détruisent les murs destructibles.
- Le joueur ramasse automatiquement les bonus en passant dessus.
- Victoire : tous les murs destructibles sont détruits.
- Défaite : le joueur est touché par une explosion.

## 5. Génération des niveaux

- Le premier niveau est prédéfini.
- Les niveaux suivants sont générés aléatoirement.
- Les bordures et les piliers sont toujours solides.
- La zone de départ du joueur reste libre.
- Une vérification permet de contrôler que le niveau généré est jouable.

## 6. Pause et sauvegardes

- Le menu pause propose de reprendre, sauvegarder ou retourner au menu principal.
- Le jeu propose 4 emplacements de sauvegarde.
- Les sauvegardes utilisent des fichiers texte.
- Le chargement vérifie les données avant de reprendre la partie.
- Le temps des bombes et des explosions est suspendu pendant la pause.
- Les sauvegardes conservent les caractéristiques du joueur, notamment sa vitesse.

## 7. Scores et meilleurs temps

- Classement des 10 meilleurs scores dans `scores.txt`.
- Le score dépend des niveaux terminés, des murs détruits, du temps et des bonus ramassés.
- Un classement des meilleurs temps est conservé dans `meilleurs_temps.txt`.
- Ce classement enregistre le temps du niveau le plus rapide terminé pendant une partie.
- Chaque entrée contient le nom du joueur et le temps en millisecondes, au format `nom temps_ms`.

## 8. Organisation du code

| Module | Rôle |
|---|---|
| `main.c` | Initialisation et menu principal |
| `jeu.c/h` | Boucle principale et gestion d'une partie |
| `plateau.c/h` | Gestion de la grille |
| `niveau.c/h` | Création et génération des niveaux |
| `joueur.c/h` | Déplacements et gestion des touches |
| `bombe.c/h` | Pose et gestion des bombes |
| `explosion.c/h` | Propagation et durée des explosions |
| `bonus.c/h` | Apparition et ramassage des bonus |
| `temps.c/h` | Gestion du temps et des durées |
| `affichage.c/h` | Affichage graphique avec MLV |
| `menu.c/h` | Menus et écran de fin |
| `sauvegarde.c/h` | Chargement et enregistrement des parties |
| `score.c/h` | Calcul et classement des scores et des temps |
| `types.h` | Constantes, structures et énumérations |

Les fonctions sont séparées selon leur rôle et les fichiers d'en-tête permettent de partager les déclarations.

## 9. Fonctionnalités supplémentaires

Deux fonctionnalités supplémentaires principales :

- Bonus cachés dans les murs destructibles : bombes supplémentaires, portée supplémentaire et patins.
- Chrono avec classement des meilleurs temps : enregistrement du temps du niveau le plus rapide de la partie.

## 10. Contraintes techniques

- Langage C89.
- Bibliothèque graphique MLV.
- Compilation avec `make`.
- Utilisation de `clock_gettime()` pour la gestion du temps.
- Un seul `MLV_actualise_window()` par image.
- Gestion des erreurs de saisie et des fichiers de sauvegarde.
- Archive finale contenant les fichiers `.c`, `.h`, le Makefile, le README et le dossier `ressources/`, sans `.git/`.
- Boucle de jeu à 24 images par seconde (FPS).
- Le temps est mesuré indépendamment du nombre d'images par seconde.

## 11. Répartition du travail

| Personne | Modules |
|---|---|
| Abdoulaye | main, plateau, niveau, Makefile |
| Reda | joueur, bombe, explosion, temps, bonus, types |
| Daryl | affichage, menu, sauvegarde, score |
