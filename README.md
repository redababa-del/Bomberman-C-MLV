# Bomberman

Jeu Bomberman développé en C avec la bibliothèque graphique MLV, dans le cadre du projet de programmation impérative en L2 Informatique.

## Compilation et exécution

Le projet utilise un Makefile et respecte la norme C89.

- Compiler : `make`
- Lancer le jeu : `./jeu_bomberman`
- Nettoyer les fichiers compilés : `make clean`
- PS : Le Makefile utilise `-D_POSIX_C_SOURCE=199309L` pour déclarer les fonctions POSIX nécessaires à la gestion du temps, notamment `clock_gettime()` et `nanosleep()`, avec les options de compilation C89.

## Menus

Le menu principal propose :
- Nouvelle partie.
- Charger une sauvegarde.
- Consulter les meilleurs scores.
- Quitter le jeu.

Pendant une partie, le joueur peut mettre le jeu en pause et reprendre ou quitter la partie.

## Comment jouer

### Contrôles et déplacements

- Flèches directionnelles ou ZQSD : déplacer le joueur.
- Espace : poser une bombe.
- Échap : ouvrir le menu pause.

Le déplacement est continu. La vitesse dépend des bonus récupérés.

Les murs et les bombes bloquent les déplacements. Les collisions sont vérifiées aux quatre coins du joueur.

## Niveaux

Les niveaux sont construits sur une grille de 11 lignes et 13 colonnes.

- Le premier niveau est prédéfini.
- Les niveaux suivants sont générés aléatoirement.
- Le joueur doit détruire tous les murs destructibles pour terminer un niveau.

## Bombes et explosions

Les bombes explosent après 2 secondes et se propagent dans les quatre directions selon leur portée.

- Les murs solides arrêtent les explosions.
- Les murs destructibles sont détruits.
- Les flammes disparaissent après 0,5 seconde.
- Le joueur perd la partie s'il touche une explosion.
- Les explosions ne déclenchent pas les autres bombes.

## Bonus

La destruction d'un mur destructible donne une chance sur trois de faire apparaître un bonus aléatoire.

Trois types de bonus sont disponibles :

- Bombe supplémentaire : augmente le nombre de bombes posables.
- Portée supplémentaire : augmente la portée des explosions.
- Patins : augmentent la vitesse du joueur.

Les limites sont de 8 bombes, 10 cases de portée et une vitesse maximale de 20.

## Fin de partie

Un niveau est terminé lorsque tous les murs destructibles ont été détruits.

Le joueur passe alors au niveau suivant. La partie se termine lorsque le joueur est touché par une explosion.

## Calcul du score

Le score est calculé selon les actions du joueur :

- 100 points par niveau terminé.
- 10 points par mur destructible détruit.
- 20 points par bonus ramassé.
- 5 points par seconde gagnée sous la référence de 120 secondes.

Les 10 meilleurs scores sont enregistrés dans le fichier `scores.txt`.

## Meilleurs temps

Le jeu conserve le temps du niveau le plus rapide terminé pendant une partie.

Les résultats sont enregistrés dans `meilleurs_temps.txt`.

Chaque ligne contient le nom du joueur suivi du temps en millisecondes : `nom temps_ms`

## Gestion du temps

Le temps sert à gérer les explosions, les déplacements, le score et les meilleurs temps.

Lors d'une pause, le temps de jeu et les délais des bombes et des explosions sont suspendus.

## Sauvegardes

Le jeu propose 4 emplacements de sauvegarde. Chaque sauvegarde est enregistrée dans un fichier texte indépendant.

Les données sont enregistrées dans l'ordre suivant :
`niveau | score | temps` `dim plateau` `pos J | portee | nb_bombes` `cont plateau` `bombes_actives | l, c | temps_exp | portee` `nb_bonus_pres | l, c | type`

1. Numéro du niveau, score et temps de jeu écoulé.
2. Dimensions du plateau.
3. Position du joueur, portée et nombre maximal de bombes.
4. Contenu du plateau, une ligne par rangée (`#` : mur solide, `+` : mur destructible, `.` : case libre).
5. Nombre de bombes actives.
6. Pour chaque bombe : ligne, colonne, temps restant avant explosion et portée.
7. Nombre de bonus présents.
8. Pour chaque bonus : ligne, colonne et type.

Le jeu vérifie les données au chargement afin de refuser les sauvegardes invalides.
