# Fiche de conception : Bomberman (C + MLV):

Projet Programmation Impérative II, L2 Informatique.
Ce document suit l'ordre de l'énoncé (section 5). Tout ce qui est marqué **[choix d'équipe]** est une décision qu'on peut changer à trois, le reste vient directement de l'énoncé.

Rendu : dimanche 13 décembre, 23h59, sur Moodle. Soutenance : lundi 14 décembre, présence de tout le groupe obligatoire.

---

## 1. Plateau de jeu

- Grille 2D de cases : `Case plateau[LIGNES][COLONNES]`.
- **[choix d'équipe]** 15 colonnes x 13 lignes. Dimensions impaires, ce qui permet le motif classique de piliers (un pilier toutes les deux cases à l'intérieur).
- Types de cases :
  - `LIBRE` : le joueur et les explosions passent.
  - `MUR_SOLIDE` (indestructible) : bloque le joueur **et** les explosions. Toute la bordure + les piliers.
  - `MUR_DESTRUCTIBLE` : bloque le joueur, est détruit par une explosion qui s'arrête dessus (la case devient `LIBRE`).
- Position initiale du joueur : coin haut gauche, avec la case de départ et ses deux voisines toujours libres (sinon il ne peut pas poser de bombe sans se piéger).
- **[choix d'équipe]** Les bombes ne sont pas un type de case. Une bombe a un timer, une portée, une position : on la range dans une liste à part et on teste "y a-t-il une bombe ici ?" en plus du type de case. L'énoncé autorise les deux, on devra le justifier à l'oral.

## 2. Déplacements et actions du joueur

- Touches directionnelles **et** ZQSD, au choix du joueur, en même temps.
- Barre espace : poser une bombe.
- Touche Échap (ou P) : pause.
- **[choix d'équipe]** Déplacement case par case, avec un délai minimal entre deux pas (mesuré avec l'horloge, pas avec un compteur d'images). Beaucoup plus simple à rendre correct pour les collisions que du déplacement au pixel.
- Appuis prolongés : on garde un tableau d'états des touches (appuyée / relâchée) mis à jour par les événements `pressed` / `released`. À chaque image, si une direction est maintenue et que le délai est écoulé, le joueur avance d'une case. On n'attend pas un événement par pas.
- Le joueur ne traverse ni les murs solides, ni les murs destructibles.
- **[choix d'équipe]** Le joueur ne peut pas entrer dans une case contenant une bombe (sauf celle sur laquelle il vient de la poser, tant qu'il n'en est pas sorti).

## 3. Bombes et explosions

Bombe :
- Position (ligne, colonne), instant de pose (`clock_gettime`), délai avant explosion, portée.
- **[choix d'équipe]** Délai : 2 s. Portée de départ : 2 cases. Une seule bombe à la fois au départ.
- Impossible de poser une bombe sur un mur ou sur une case qui contient déjà une bombe.
- Le délai se mesure en temps réel : une bombe à 2 s explose à environ 2 s, quel que soit le nombre d'images par seconde.

Explosion :
- Case centrale + propagation dans les 4 directions (haut, bas, gauche, droite), case par case, jusqu'à la portée maximale.
- S'arrête sur : un mur solide (bloque, rien n'est détruit), un mur destructible (détruit, puis bloque), le bord du plateau.
- Reste visible **[choix d'équipe]** 0,5 s (instant de début + durée, toujours via l'horloge).
- Si une case en explosion contient le joueur, il perd.

Réaction en chaîne (une explosion qui déclenche une bombe voisine) : pas demandée par l'énoncé. **[choix d'équipe]** à décider, à ne faire qu'en dernier.

## 4. Collisions

À chaque image, après la mise à jour :
- Quand un mur destructible est détruit, la case passe à `LIBRE` tout de suite, donc le joueur peut y marcher dès l'image suivante.
- Joueur dans une case d'explosion active : défaite.
- Joueur sur une case de bonus : bonus ramassé (voir section 11).

## 5. Victoire et défaite

- Défaite : le joueur est touché par une explosion. Pas de système de vies dans la version de base.
- Victoire : plus aucun mur destructible sur le plateau (version minimale).
- Écran de fin clair ("Gagné" / "Perdu") avec deux choix : niveau suivant (seulement si gagné) ou menu principal.

## 6. Niveaux et génération aléatoire

- Niveau 1 : fixe, écrit à la main dans le code (ou un fichier), identique à chaque nouvelle partie.
- Niveau 2 et suivants : généré aléatoirement.

Algorithme de génération **[choix d'équipe]** :
1. Bordure + piliers en `MUR_SOLIDE`.
2. Zone de départ du joueur (case + voisines) forcée à `LIBRE`.
3. Toutes les autres cases libres reçoivent un `MUR_DESTRUCTIBLE` avec une probabilité qui monte avec le niveau (par exemple 40 % au niveau 2, 60 % plafonné).
4. Vérification de viabilité : parcours en largeur depuis le joueur, en traitant les murs destructibles comme franchissables (puisqu'on peut les détruire). Chaque mur destructible doit être atteignable, et le joueur doit pouvoir poser une bombe dès le départ.
5. Si le test échoue, on régénère.

## 7. Pause et sauvegarde

Menu de pause (touche pause) :
- Reprendre.
- Sauvegarder (4 slots).
- Retour au menu principal.

Pendant la pause, le temps ne doit pas "couler" pour les bombes : on décale les instants de pose et d'explosion de la durée de la pause, ou on stocke le temps restant plutôt que l'instant absolu.

Sauvegarde **[choix d'équipe]** : un fichier texte par slot (`saves/slot1.txt` à `slot4.txt`). Texte plutôt que binaire : lisible pour déboguer, et le README doit en décrire la structure.

```
niveau score temps_ecoule_ms
lignes colonnes
joueur_ligne joueur_colonne portee_max bombes_max
<LIGNES lignes de COLONNES caractères : '.' libre, '#' solide, '+' destructible>
nb_bombes
ligne colonne temps_restant_ms portee      (x nb_bombes)
nb_bonus
ligne colonne type                         (x nb_bonus)
```

Chargement robuste : slot vide, fichier absent, fichier tronqué ou valeurs absurdes (position hors plateau, dimensions fausses) → message à l'écran, retour au menu, jamais de plantage.

## 8. Scores

- Top 10 conservé dans `scores.txt` (une ligne : nom score).
- Affiché depuis "Meilleurs scores" du menu principal.
- Formule **[choix d'équipe]**, à expliquer dans le README :

```
score = 100 x niveaux terminés
      + 10  x murs détruits
      + 5   x max(0, 120 - secondes passées sur le niveau)  (cumulé par niveau)
      + 20  x bonus ramassés
```

Elle récompense à la fois la progression et la rapidité, sans qu'on puisse monter en score en restant des heures sur un niveau.

- Fichier absent au premier lancement → on le crée, on ne plante pas.

## 9. Menu principal

Quatre options exactement :
1. Nouvelle partie
2. Charger partie
3. Meilleurs scores
4. Quitter

"Sauvegarder partie" n'apparaît **que** dans le menu de pause.

## 10. Organisation du code

| Module | Rôle |
|---|---|
| `main.c` | Boucle de jeu (celle imposée par la section 6 de l'énoncé), quelques lignes |
| `plateau.c/h` | Structure du plateau, accès aux cases |
| `niveau.c/h` | Niveau 1 fixe, génération aléatoire, test de viabilité |
| `joueur.c/h` | Position, déplacements, état des touches |
| `bombe.c/h` | Liste des bombes, pose, timers |
| `explosion.c/h` | Propagation, durée d'affichage, destruction des murs |
| `bonus.c/h` | Bonus cachés dans les murs, ramassage, effets |
| `temps.c/h` | Lecture de `clock_gettime`, calcul de durées, gestion de la pause |
| `affichage.c/h` | Tout ce qui parle à MLV pour dessiner (un seul `MLV_actualise_window()` par image, dans la boucle) |
| `menu.c/h` | Menu principal, menu de pause, écran de fin |
| `sauvegarde.c/h` | Lecture / écriture des slots |
| `score.c/h` | Calcul du score, top 10 |

Règles : fonctions courtes avec un seul rôle, commentaires sur chaque fonction.

## 11. Fonctionnalités "pour aller plus loin"

L'énoncé en demande **au moins 2**.

**[choix d'équipe]** proposition :

**a) Murs destructibles contenant des bonus** (inspiré des bonus de la série)
- À la destruction d'un mur, une chance sur 3 environ qu'il laisse un bonus au sol.
- Bonus retenus (les plus simples de la série) :
  - **Bomb Up** : +1 bombe posable en même temps.
  - **Fire Up** : +1 de portée d'explosion.
  - **Patins (Speed Up)** : le délai entre deux pas diminue.
- Bonus négatifs possibles plus tard : Bomb Down, Fire Down, Sabots (Speed Down), avec une portée minimale de 1 et un minimum d'une bombe.
- Le bonus reste visible tant qu'on ne l'a pas ramassé. Attention : une explosion qui passe dessus pourrait le détruire (à décider).

**b) Chronomètre et classement des meilleurs temps**
- Chrono affiché pendant la partie, basé sur l'horloge, mis en pause avec le jeu.
- Classement des meilleurs temps séparé du top 10 des scores.
- Presque gratuit si `temps.c` est bien fait, et réutilisable dans la formule de score.

**c) Doxygen** (optionnel, presque gratuit)
- Si les commentaires sont écrits au format Doxygen dès le début, c'est un troisième bonus quasiment sans coût.

Idées de la série qu'on écarte pour la version de base : mine, bombe télécommandée, Penetrator, Bomb Kick, gants. Chacune est faisable mais demande une logique de bombe en plus. Si on a du temps, "différents types de bombes" pourrait venir ensuite.

## 12. Contraintes techniques (rappel de l'énoncé)

- Compilation silencieuse avec `make` à la racine, testée sur une machine de TP.
- MLV obligatoire. `clock_gettime` est POSIX : ajouter `-D_POSIX_C_SOURCE=199309L` (ou utiliser `-std=gnu99`) dans le Makefile.
- Un seul `MLV_actualise_window()` par image, dans la boucle principale.
- Boucle de jeu imposée : temps de début, affichage, un événement clavier au plus, résolution des événements, mise à jour, collisions, temps de fin, attente si l'image est trop rapide.
- Robustesse : saisie erronée ou fichier absent ne doit jamais faire planter le jeu.
- Archive finale `NOM1_NOM2_NOM3.tar.gz` contenant uniquement : `.c`, `.h`, Makefile, README, dossier `ressources/`. **Pas de `.git/`.**
- README : compilation, exécution, slots de sauvegarde, structure des fichiers de sauvegarde, formule du score.
- Chacun doit pouvoir expliquer et modifier tout le code à la soutenance, y compris les modules des autres.

## 13. Répartition (à compléter à trois)

| Personne | Modules |
|---|---|
| A | plateau, niveau, génération, viabilité |
| B | main (boucle), joueur, bombe, explosion, temps, bonus |
| C | affichage, menu, sauvegarde, score |

Dates à ne pas rater : communication du groupe sur Moodle avant le **2 novembre**.
