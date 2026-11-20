# Bomberman

Jeu Bomberman développé en C avec MLV, projet de programmation impérative pour L2 Informatique.


## Compilation et Exécution
Pour compiler le jeu, un `Makefile` est fourni. Il utilise la norme C89 (`-std=c89 -pedantic`) et lie la bibliothèque graphique MLV (`-lMLV`).
- **Compiler :** `make`
- **Exécuter :** `./jeu_bomberman`
- **Nettoyer les fichiers compilés :** `make clean`

## Calcul du Score
Le score du joueur est calculé selon la formule suivante :
- **100 points** par niveau terminé.
- **10 points** par mur destructible détruit.
- **5 points** par seconde restante sous la barre des 120 secondes (soit `5 × max(0, 120 - secondes passées sur le niveau)`).
- **20 points** par bonus ramassé.

Le top 10 des meilleurs scores est enregistré dans le fichier `scores.txt`.

## Comment jouer :
### Contrôles
### Déplacement
### Bombes
### Explosions
### Bonus

## Sauvegardes
Le jeu propose 4 slots de sauvegarde (fichiers texte indépendants). 
Si le dossier de sauvegarde n'existe pas, il est créé à la volée. En cas de fichier corrompu ou de données aberrantes (comme des dimensions hors limites), le jeu refuse le chargement et retourne au menu principal sans planter.

### Structure d'un fichier de sauvegarde
Chaque fichier de sauvegarde est structuré de la manière suivante (format texte) :
1. Numéro du niveau
2. Score actuel
3. Temps écoulé (en millisecondes)
4. Dimensions de la grille (lignes colonnes)
5. Position du joueur (ligne colonne)
6. Grille du plateau (caractères `#` pour les murs solides, `+` pour les murs destructibles, ` ` pour le vide)
7. Bombes actives (position et temps restant)
8. Bonus présents sur le plateau
