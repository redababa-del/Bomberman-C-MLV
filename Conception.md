# Fiche de conception : Bomberman (C + MLV):

## Plateau de jeu

- Grille 2D de cases:
Matrice 2D <dimension>
- Types de cases:
LIBRE : le joueur et les explosions passeent.
MUR INDESTRUCTIBLE : bloque le joueur et les explosions.
MUR_DESTRUCTIBLE : bloque le joueur, est détruit par une explosion qui s'arrête dessus (la case devient LIBRE).
-Position initial du joueur:
à décider + au moins 2 cases vides à coté pour poser une bombe.
-[choix d'équipe] Les bombes ne sont pas un type de case. Une bombe a un timer, une portée, une position : on la range dans une liste à part et on teste "y a-t-il une bombe ici ?" en plus du type de case. L'énoncé autorise les deux, on devra le justifier à l'oral.

## Déplacement et actions du joueur:

-Touches directionnelles et ZQSD, au choix du joueur, en même temps.
-Barre espace : poser une bombe.
-Touche Échap (ou P) : pause.
-[choix d'équipe] Déplacement case par case, avec un délai minimal entre deux pas (mesuré avec l'horloge, pas avec un compteur d'images). Beaucoup plus simple à rendre correct pour les collisions que du déplacement au pixel.
-Appuis prolongés : on garde un tableau d'états des touches (appuyée / relâchée) mis à jour par les événements pressed / released. À chaque image, si une direction est maintenue et que le délai est écoulé, le joueur avance d'une case. On n'attend pas un événement par pas.
-Le joueur ne traverse ni les murs solides, ni les murs destructibles.
-[choix d'équipe] Le joueur ne peut pas entrer dans une case contenant une bombe (sauf celle sur laquelle il vient de la poser, tant qu'il n'en est pas sorti).

## Bombe et explosions:

### Bombe:
-Position (ligne, colonne), instant de pose (clock_gettime), délai avant explosion, portée.
-[choix d'équipe] Délai : 2 s. Portée de départ : 2 cases. Une seule bombe à la fois au départ.
-Impossible de poser une bombe sur un mur ou sur une case qui contient déjà une bombe.
-Le délai se mesure en temps réel : une bombe à 2 s explose à environ 2 s, quel que soit le nombre d'images par seconde.

### Explosion:

-Case centrale + propagation dans les 4 directions (haut, bas, gauche, droite), case par case, jusqu'à la portée maximale.
-S'arrête sur : un mur solide (bloque, rien n'est détruit), un mur destructible (détruit, puis bloque), le bord du plateau.
-Reste visible [choix d'équipe] 0,5 s (instant de début + durée, toujours via l'horloge).
-Si une case en explosion contient le joueur, il perd.

-Réaction en chaîne (une explosion qui déclenche une bombe voisine) : pas demandée par l'énoncé. [choix d'équipe] à décider, à ne faire qu'en dernier.


