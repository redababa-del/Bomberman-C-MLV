# Bomberman

Jeu Bomberman développé en C avec la bibliothèque graphique MLV, dans le cadre du projet de programmation impérative en L2 Informatique.

## Compilation et exécution

Le projet utilise un Makefile et respecte la norme C89.

- Compiler : `make`
- Lancer le jeu : `./jeu_bomberman`
- Nettoyer les fichiers compilés : `make clean`

## Comment jouer

### Contrôles

Le joueur se déplace avec les flèches directionnelles ou les touches ZQSD.

Le déplacement est continu. Le joueur se déplace en fonction de sa vitesse et des touches maintenues.

Les déplacements sont bloqués par les murs et les bombes. Le jeu vérifie les collisions avec les quatre coins de la zone du joueur.

### Niveaux

Les niveaux sont construits sur une grille de cases.

- Le plateau contient des murs solides, des murs destructibles et des cases libres.
- Les murs solides ne peuvent pas être détruits.
- Les murs destructibles peuvent être détruits avec les bombes.
- Le joueur doit détruire tous les murs destructibles pour terminer le niveau.

## Bombes et explosions

Le joueur pose des bombes. Elles explosent après 2 secondes.

Les explosions se propagent dans les quatre directions selon la portée de la bombe.

- Les murs solides arrêtent les explosions.
- Les murs destructibles sont détruits par les explosions.
- Les flammes disparaissent après 0,5 seconde.
- Le joueur perd la partie s'il touche une explosion.
- Les explosions ne déclenchent pas les autres bombes.

## Bonus

La destruction d'un mur destructible donne une chance sur trois de faire apparaître un bonus aléatoire.

Trois types de bonus sont disponibles :

- Bombe supplémentaire : augmente le nombre de bombes posables.
- Portée supplémentaire : augmente la portée des explosions.
- Patins : augmentent la vitesse du joueur.

Les bonus sont ramassés lorsque le joueur passe dessus.

Les limites sont de 8 bombes et de 10 cases de portée. La vitesse du joueur est limitée à 20.

## Calcul du score

Le score est calculé selon les actions du joueur :

- 100 points par niveau terminé.
- 10 points par mur destructible détruit.
- 20 points par bonus ramassé.
- 5 points par seconde gagnée sous la référence de 120 secondes.

Le jeu conserve les 10 meilleurs scores dans le fichier `scores.txt`.

## Sauvegardes

Le jeu propose 4 emplacements de sauvegarde.

Chaque sauvegarde est enregistrée dans un fichier texte indépendant.

Les sauvegardes conservent notamment :
- Le niveau actuel.
- Le score.
- Le temps écoulé dans la partie.
- Les dimensions et le contenu du plateau.
- La position et les caractéristiques du joueur.
- Les bombes actives et leur temps restant avant explosion.
- Les bonus présents sur le plateau.

Le jeu vérifie les données lors du chargement afin de refuser les sauvegardes invalides.
