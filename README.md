# Bomberman

Jeu Bomberman développé en C avec MLV, projet de programmation impérative pour L2 Informatique.


## Compilation et Exécution
Pour compiler le jeu, un `Makefile` est fourni. Il utilise la norme C89 (`-std=c89 -pedantic`) et lie la bibliothèque graphique MLV (`-lMLV`).
- **Compiler :** `make`
- **Exécuter :** `./jeu_bomberman`
- **Nettoyer les fichiers compilés :** `make clean`



## Comment jouer :
### Contrôles
début partie : le joueur est placé à sa position de départ par `joueur_init`. On le contrôle avec (flèches / ZQSD). `touches_maj` retient quelles touches sont cliqués, et `joueur_direction_voulue` les traduit en directions.
Ensuite, c'est `joueur_maj` qui fait avancer le joueur. À chaque image, elle regarde s'il veut aller quelque part, si le petit délai entre deux pas est écoulé, et si la case visée est libre grâce à `joueur_peut_aller` (pas de mur, pas de bombe). Si tout est bon, il avance d'une case. Quand il meurt `joueur_tuer` le déclare.
  
### Déplacement
Le joueur avance case par case, avec un délai minimum de 150 ms entre chaque pas. `joueur_maj` utilise l'horloge réelle pour les déplacements, indépendamment du fps.
En cas de plusieurs touches, `joueur_direction_voulue` applique la priorité : haut > bas > gauche > droite. Si la case visée est bloquée, la direction choisie reste la meme mais le joueur bouge pas.

### Niveaux (`niveau.h`)
- **Dimensions de la carte :** Définit la taille de la grille de jeu à 9 lignes par 11 colonnes (les valeurs sont bloquées sur des nombres impairs comme prévu).
- **Génération des niveaux (`niveau_charger`) :** Prépare la fonction qui chargera le niveau 1 en dur, et générera les niveaux suivants de manière aléatoire en y plaçant le joueur.
- **Contrôle de jouabilité (`niveau_est_viable`) :** Déclare le test qui vérifiera que le niveau généré aléatoirement n'est pas bloqué (pour éviter que le joueur soit enfermé dès le départ).
- **Dépendance :** Le fichier s'appuie logiquement sur `plateau.h` qu'on a déjà validé.

### Explosions
`explosion_declencher` crée une flamme et ses propagations sur la case de la bombe et les quatre directions.
`explosion_propager` fait avancer les flammes jusqu'à leur portée. Elles s'arrêtent devant les murs solides et détruisent les murs destructibles sans les traverser.
Les flammes sont stockées dans un tableau séparé et disparaissent après 0,5 seconde. `explosion_presente` permet de détecter si le joueur se trouve sur une case en feu (Les explosions ne déclenchent pas les autres bombes).

### Bonus
Lorsqu'un mur destructible est détruit, `bonus_tirer` (donne 1/3 chance) de faire apparaître un bonus aléatoire :
- Une bombe supplémentaire.
- Une case de portée supplémentaire.
- Des patins pour accélérer les déplacements.

bonus_a permet de repérer les bonus sur le plateau. En marchant dessus, `bonus_ramasser` applique leur effet et les fait disparaître.
Les bonus ont des limites : 8 bombes maxumum, 10 cases de portée et un délai de déplacement minimum de 60 ms, réduit de 15 ms par bonus de patins.



## Calcul du Score
Le score du joueur est calculé selon la formule suivante :
- **100 points** par niveau terminé.
- **10 points** par mur destructible détruit.
- **5 points** par seconde restante sous la barre des 120 secondes (soit `5 × max(0, 120 - secondes passées sur le niveau)`).
- **20 points** par bonus ramassé.

Le top 10 des meilleurs scores est enregistré dans le fichier `scores.txt`.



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