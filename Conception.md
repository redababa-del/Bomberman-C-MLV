# Conception du projet Bomberman (C + MLV)

Document de travail : il décrit **ce qu'il faut coder**, module par module, en suivant l'énoncé point par point. Il ne contient volontairement aucun code : les noms de fonctions et de champs sont des propositions, tu les écris et tu les ajustes comme tu veux.

Variante choisie par rapport à l'énoncé de base :

- **Fonctionnalités "pour aller plus loin"** : (1) ajout d'ennemis, (2) murs destructibles contenant des bonus (portée, nombre de bombes, vitesse).
- **Condition de victoire** : le niveau est gagné quand **tous les ennemis sont morts** (et non plus quand tous les murs sont détruits). C'est une fonctionnalité de la liste ("conditions de victoire différentes").

---

## 1. Règles de programmation imposées par la prof

| Règle | Conséquence concrète dans ce projet |
|---|---|
| Pas de `malloc` | Tout est en **tableaux de taille fixe** (nombre max de bombes, d'ennemis, grille de LIGNES x COLONNES). Un élément "supprimé" est juste marqué inactif (un champ `actif` à 0) et son emplacement pourra être réutilisé. |
| Pas de variables globales | Un unique gros ensemble de données, `Jeu`, est déclaré **dans `main`** et passé **par pointeur** à toutes les fonctions. Les constantes sont des `#define` ou des `enum`, jamais des variables. |
| Pas de `return` dans un `if` | Aucun `return` au milieu d'une fonction, ni dans une boucle. |
| Un seul `return` par fonction | Chaque fonction qui renvoie une valeur prépare une variable résultat au début, la modifie au fil de la fonction, et fait son unique `return` à la toute dernière ligne. |

Pour sortir d'une boucle de recherche sans `return` (ni `break`, plus propre pour débuter) : ajouter un indicateur "trouvé" et mettre `!trouve` dans la condition de la boucle. On n'avance l'indice que tant qu'on n'a pas trouvé.

Règles de bon sens à s'imposer en plus : une fonction fait une seule chose, 25 lignes au maximum, un commentaire au-dessus de chaque fonction, `const` sur les pointeurs en lecture seule, retour de `fopen` toujours vérifié, indices de tableau toujours contrôlés avant accès.

---

## 2. Arborescence du projet

```
Makefile
README.md
src/
├── main.c           point d'entrée très court
├── constantes.h     tous les #define d'équilibrage
├── types.h          enums et structs partagés
├── jeu.c / .h       boucle principale + machine à états
├── temps.c / .h     horloge
├── alea.c / .h      nombres aléatoires
├── entrees.c / .h   clavier (appuis prolongés)
├── plateau.c / .h   grille
├── niveau.c / .h    niveau 1 fixe + génération aléatoire
├── joueur.c / .h
├── bombe.c / .h
├── explosion.c / .h
├── ennemi.c / .h
├── bonus.c / .h
├── collisions.c / .h
├── affichage.c / .h
├── menu.c / .h
├── sauvegarde.c / .h
└── score.c / .h
ressources/          images éventuelles (le jeu doit marcher sans)
saves/               slot1.sav ... slot4.sav
data/                scores.txt
```

Règle de dépendance (évite les inclusions circulaires) : `types.h` et `constantes.h` ne dépendent de rien ; les modules bas niveau (`temps`, `alea`, `plateau`) ne connaissent pas les modules haut niveau (`jeu`, `menu`). Seul `jeu.c` connaît tout le monde.

---

## 3. Constantes (`constantes.h`)

Toutes les valeurs d'équilibrage au même endroit : on règle le jeu sans fouiller le code.

| Nom proposé | Valeur | Sens |
|---|---|---|
| LIGNES / COLONNES | 13 / 15 | taille de la grille |
| TAILLE_CASE | 40 | pixels par case |
| HAUTEUR_HUD | 60 | bandeau d'infos en bas |
| LARGEUR_FENETRE | COLONNES x TAILLE_CASE = 600 | |
| HAUTEUR_FENETRE | LIGNES x TAILLE_CASE + HUD = 580 | |
| FPS / DUREE_IMAGE_MS | 60 / 1000 divisé par FPS | cadence |
| DUREE_BOMBE_MS | 2000 | délai avant explosion |
| DUREE_FEU_MS | 500 | durée de visibilité d'une flamme |
| PORTEE_INIT / PORTEE_MAX | 2 / 6 | |
| BOMBES_INIT / BOMBES_MAX | 1 / 5 | |
| DELAI_PAS_JOUEUR_INIT / MIN | 160 / 70 ms | délai entre deux déplacements |
| PAS_VITESSE | 30 ms | gain par bonus de vitesse |
| MAX_ENNEMIS | 10 | |
| DELAI_PAS_ENNEMI_BASE / MIN | 450 / 200 ms | |
| DISTANCE_MIN_SPAWN | 6 | distance minimale ennemi/joueur au départ |
| PROBA_MUR_DEST | 60 % | cases libres transformées en murs destructibles |
| PROBA_BONUS | 30 % | murs destructibles cachant un bonus |
| ZONE_SECURITE | 3 cases | dégagées autour du départ |
| NB_SLOTS / NB_SCORES / TAILLE_NOM | 4 / 10 / 16 | |

---

## 4. Données (`types.h`)

### Énumérations

- **Type de case** : libre, mur indestructible, mur destructible.
- **Type de bonus** : aucun, portée, bombe, vitesse.
- **Direction** : aucune, haut, bas, gauche, droite.
- **État du jeu** : menu principal, en jeu, pause, choix du slot pour sauvegarder, choix du slot pour charger, meilleurs scores, victoire, défaite, saisie du nom, quitter.

### Structures

| Structure | Champs |
|---|---|
| **Plateau** | type de chaque case (tableau LIGNES x COLONNES) ; bonus de chaque case (même taille) ; instant de fin du feu de chaque case (0 = pas de feu) |
| **Joueur** | ligne, colonne ; vivant ; portée ; nombre max de bombes ; délai entre deux pas ; instant du prochain pas autorisé ; score |
| **Bombe** | active ; ligne, colonne ; instant de pose ; portée figée au moment de la pose |
| **Ennemi** | actif ; ligne, colonne ; direction ; délai entre deux pas ; instant du prochain pas |
| **Entrées** | état enfoncé/relâché des 4 directions ; dernière direction pressée ; "bombe demandée" ; "pause demandée" ; dernière touche pressée (pour les menus) ; caractère tapé (saisie du nom) ; "fenêtre fermée" |
| **MeilleurScore** | nom ; score ; niveau atteint |
| **Jeu** (tout est dedans) | état ; plateau ; joueur ; tableau de bombes ; tableau d'ennemis ; entrées ; numéro de niveau ; horloge de jeu (ms) ; instant de début du niveau ; entrée surlignée dans le menu ; message à afficher ; nom en cours de saisie ; tableau des meilleurs scores et leur nombre |

Remarques :

- `Jeu` fait quelques dizaines de Ko au plus, donc aucun risque pour la pile.
- **Bonus** : couche séparée du plateau. Un mur destructible qui a un bonus associé le cache ; quand le mur disparait (case libre), le bonus devient visible et ramassable. Pas besoin d'un type de case en plus.
- **Feu** : couche aussi. Pas de liste d'explosions à gérer : juste un instant de fin par case. Dessiner une flamme ou tester une collision, c'est lire une case.

---

## 5. Détail des modules

Convention de nommage : chaque fonction est préfixée par son module (`plateau_...`, `bombe_...`).

### 5.1 `main.c` (moins de 30 lignes)

Il fait seulement quatre choses : initialiser le hasard, créer la fenêtre MLV, déclarer le `Jeu` et lancer l'initialisation puis la boucle, fermer la fenêtre à la fin. Aucune logique de jeu.

### 5.2 `jeu.c` : le chef d'orchestre

Il possède la boucle de jeu imposée et la machine à états. Il ne calcule rien lui-même : il appelle les autres modules.

| Fonction | Rôle |
|---|---|
| initialiser | État = menu principal, remise à zéro des données, chargement des scores. |
| boucle | La boucle de la section 6. **Seul** endroit qui actualise la fenêtre. |
| traiter les événements | Selon l'état courant, envoie les entrées au bon module (menus ou jeu). |
| mettre à jour | Si l'état est "en jeu" : avance l'horloge de jeu, puis met à jour joueur, bombes, feu, ennemis. |
| résoudre les collisions | Appelle le module collisions, puis vérifie la fin de niveau. |
| nouvelle partie | Niveau 1 fixe, joueur et score remis à zéro. |
| niveau suivant | Numéro +1, génération aléatoire, le joueur garde son score et ses bonus. |
| vérifier la fin | Joueur mort : défaite. Plus aucun ennemi actif : victoire, avec ajout des points de fin de niveau. |

### 5.3 `temps.c`

Cache les fonctions de temps système derrière des fonctions lisibles.

| Fonction | Rôle |
|---|---|
| temps réel en ms | Millisecondes lues sur l'horloge système (conversion secondes + nanosecondes). |
| différence | Durée entre deux relevés de temps. |
| attendre | Attend un nombre de ms, mais seulement s'il est strictement positif. |

**Option de compilation** à savoir expliquer à la soutenance : `clock_gettime` est une fonction POSIX. En C99 strict elle n'est pas déclarée, il faut définir la macro `_POSIX_C_SOURCE` (valeur `199309L`) à la compilation, ou compiler en `gnu99`. La macro demande aux en-têtes système d'exposer les déclarations POSIX.

### 5.4 `alea.c`

| Fonction | Rôle |
|---|---|
| initialiser | Graine du générateur, appelée une seule fois. |
| entier dans [min, max] | Tirage uniforme. |
| pourcentage | Renvoie vrai avec p % de chances. Sert pour la proportion de murs et de bonus. |

### 5.5 `entrees.c` : les appuis prolongés

Transforme les événements MLV en **état des touches**. Principe : on ne déplace pas le joueur "quand un événement arrive", mais "à chaque image où une direction est tenue, si le délai de pas est écoulé".

| Fonction | Rôle |
|---|---|
| initialiser | Tout à zéro. |
| lire | Lit **un seul** événement par image. Remet d'abord à zéro les indicateurs ponctuels (bombe, pause, touche de menu, caractère). Si c'est un appui : active la direction correspondante (et la retient comme "dernière direction"), ou lève l'indicateur bombe (espace) ou pause (Échap / P). Si c'est un relâchement : désactive la direction. |
| direction courante | La dernière direction pressée si elle est toujours tenue, sinon une autre direction tenue, sinon aucune. |

Détails à ne pas rater :

- Touches : flèches **et** Z, Q, S, D.
- Relâcher une touche qui n'est pas la dernière tenue ne doit pas arrêter le joueur.
- Si plusieurs événements arrivent dans la même image, le suivant est lu à l'image suivante.
- À vérifier en salle de TP : les touches ZQSD correspondent bien aux bonnes touches physiques (clavier AZERTY).

### 5.6 `plateau.c`

Tout ce qui concerne la grille, sans connaître joueur ni ennemis.

| Fonction | Rôle |
|---|---|
| vider | Tout en case libre, aucun bonus, aucun feu. |
| dans les limites | Vrai si (ligne, colonne) est dans la grille. À appeler avant tout accès à une case voisine. |
| case libre | Dans les limites et de type libre. |
| est un mur / est un mur destructible | Tests de type (le bord de la grille compte comme mur). |
| détruire un mur | Mur destructible devient libre ; le bonus caché reste, donc devient visible. |
| compter les murs destructibles | Pour les stats et les tests. |
| en feu | Vrai si l'instant de fin du feu de la case est supérieur à l'heure de jeu actuelle. |
| éteindre les feux | Remet à zéro les feux expirés. |

### 5.7 `niveau.c`

Remplit un plateau et place joueur et ennemis au départ.

| Fonction | Rôle |
|---|---|
| charger le niveau fixe | Niveau 1, lu depuis un modèle de 13 chaînes de 15 caractères défini **à l'intérieur de la fonction** (pas de global). |
| générer un niveau aléatoire | Voir §8. |
| nombre d'ennemis | 2 + niveau, plafonné à MAX_ENNEMIS. |
| niveau viable | Parcours en largeur (BFS), voir §8. |
| étapes internes (privées) | Placer les murs, placer les bonus, placer les ennemis : une fonction chacune. |

Légende du modèle : `#` mur indestructible, `+` mur destructible, `.` libre, `P` départ du joueur, `E` ennemi.

Proposition de niveau 1 (15 colonnes x 13 lignes, symétrique, 3 ennemis, zone de départ dégagée) :

```
###############
#P..+.+.+.+..E#
#.#+#.#+#.#+#.#
#.++.+.+.++.+.#
#+#.#+#.#+#.#+#
#+.+.++.+.+.+.#
#.#+#.#+#.#+#.#
#+.+.+.E+.+.+.#
#.#+#.#+#.#+#.#
#+.+.++.+.+.+.#
#+#.#+#.#+#.#+#
#E.+.+.+.++.+.#
###############
```

Les bonus du niveau 1 peuvent être répartis au hasard : la **disposition** des murs et des ennemis reste identique à chaque partie. Si tu veux un niveau 1 strictement identique, ajoute une lettre par bonus dans le modèle.

### 5.8 `joueur.c`

| Fonction | Rôle |
|---|---|
| initialiser | Valeurs de départ (portée, bombes, vitesse, score 0, vivant). Début de **partie**. |
| replacer | Nouvelle position au changement de niveau, **sans** perdre bonus ni score. |
| peut aller | Case libre ET sans bombe dessus, sauf celle sur laquelle le joueur se trouve déjà (sinon il serait bloqué après avoir posé sa bombe). |
| déplacer | Si une direction est tenue ET que l'heure de jeu a atteint l'instant du prochain pas ET que la case d'arrivée est accessible : avance d'une case et fixe l'instant du prochain pas à "maintenant + délai". |
| poser une bombe | Si la touche a été pressée ET que le nombre de bombes actives est inférieur au maximum ET qu'il n'y a pas déjà de bombe ici : délègue à `bombe_poser`. |
| ramasser un bonus | Si la case porte un bonus visible : l'applique, +50 points, retire le bonus du plateau. |
| tuer | Marque le joueur comme mort. |

Choix de conception : déplacement **case par case avec délai** (pas de pixels). C'est le plus simple pour débuter, il respecte la grille et les collisions deviennent évidentes. La vitesse du joueur est simplement le délai entre deux pas.

### 5.9 `bombe.c`

| Fonction | Rôle |
|---|---|
| initialiser le tableau | Toutes inactives. |
| poser | Cherche un emplacement libre (boucle avec indicateur "trouvé"), enregistre position, instant de pose, portée du joueur à cet instant. Renvoie 1 si posée, 0 sinon. |
| compter les actives | |
| présente en (l, c) | Vrai si une bombe active occupe la case. Sert d'obstacle aux ennemis et au joueur. |
| mettre à jour | Pour chaque bombe active : si "heure de jeu − instant de pose" a atteint la durée de la bombe, déclenche l'explosion puis désactive la bombe. |

Option si tu as le temps : **réaction en chaîne** (une flamme qui touche une autre bombe la fait exploser tout de suite).

### 5.10 `explosion.c`

| Fonction | Rôle |
|---|---|
| déclencher | Enflamme la case de la bombe, puis propage dans les 4 directions. |
| propager (privée) | Reçoit une direction sous forme d'un décalage (ligne, colonne) et une portée. Avance case par case. Arrêt quand : hors du plateau ; **mur indestructible** (on s'arrête avant, cette case ne brule pas) ; **mur destructible** (il est détruit, la case brule, on s'arrête après) ; ou portée atteinte. Chaque case traversée reçoit "heure de jeu + durée du feu" comme instant de fin. |
| mettre à jour | Éteint les feux expirés. |

Les 4 directions sont les 4 décalages (−1,0), (1,0), (0,−1), (0,1) : **une seule** fonction de propagation appelée 4 fois, pas 4 fonctions copiées-collées. Un mur détruit donne +10 au score.

### 5.11 `ennemi.c`

| Fonction | Rôle |
|---|---|
| initialiser le tableau | Tous inactifs. |
| ajouter | Active un emplacement libre à (l, c), direction aléatoire, délai selon le niveau (diminue de 20 ms par niveau, plancher à la valeur minimale). Renvoie 1 si ajouté. |
| compter les vivants | Sert à la condition de victoire. |
| mettre à jour | Pour chaque ennemi actif dont le délai de pas est écoulé, le déplace. |
| déplacer (privée) | IA simple : il essaie d'avancer dans sa direction ; s'il est bloqué, ou une fois sur cinq au hasard, il choisit une direction possible au hasard ; s'il n'y en a aucune, il attend. |
| case praticable (privée) | Case libre, sans bombe, sans autre ennemi et sans feu. Un ennemi n'entre jamais volontairement dans le feu. |
| tuer | Marque l'ennemi inactif. |

IA volontairement simple (marche aléatoire qui garde sa direction). Amélioration possible plus tard : poursuite du joueur par BFS.

### 5.12 `bonus.c`

| Fonction | Rôle |
|---|---|
| tirer au hasard | Un type parmi portée / bombe / vitesse. |
| appliquer | Portée : +1 (plafond). Bombe : +1 au maximum posable (plafond). Vitesse : réduit le délai de pas (plancher). |
| placer dans les murs | Pour chaque mur destructible, avec PROBA_BONUS % de chances, y cacher un bonus. Appelée par la génération de niveau. |
| nom | Texte à afficher ("Portée +1"). |

Les bonus restent acquis d'un niveau à l'autre (ils sont dans les données du joueur) et sont perdus à la mort.

### 5.13 `collisions.c`

Regroupe tous les tests "qui touche quoi". Ces fonctions constatent et appliquent des conséquences simples (mort, score) ; elles ne gèrent pas l'état du jeu.

| Fonction | Rôle |
|---|---|
| joueur / feu | Case du joueur en feu : le joueur meurt. |
| ennemis / feu | Chaque ennemi actif sur une case en feu meurt, +100 au joueur. |
| joueur / ennemis | Un ennemi actif sur la case du joueur : le joueur meurt. |
| joueur / bonus | Appelle le ramassage. |
| tout résoudre | Appelle les quatre dans cet ordre. |

Point de l'énoncé ("les collisions doivent être correctes quand un mur est détruit") : le plateau est la **seule source de vérité**. Dès qu'un mur devient libre, tout le monde le voit libre immédiatement. Aucun état dupliqué à resynchroniser.

### 5.14 `affichage.c`

**Dessine uniquement.** Aucune fonction ici ne modifie le jeu (elles reçoivent un pointeur `const`). Une seule fonction actualise la fenêtre.

| Fonction | Rôle |
|---|---|
| dessiner l'image | Efface, puis choisit quoi dessiner selon l'état : jeu, ou menu, ou écran de fin. |
| actualiser | **Le seul appel à `MLV_actualise_window` du programme.** |
| plateau (privée) | Sol, murs, murs destructibles, bonus visibles, feu. |
| bombes (privée) | Option : clignotement dans la dernière seconde. |
| joueur, ennemis (privées) | |
| HUD (privée) | Bandeau du bas : niveau, score, portée, bombes, vitesse, ennemis restants, temps. |
| conversion case → pixels (privée) | x = colonne × TAILLE_CASE, y = ligne × TAILLE_CASE (le HUD est en dessous, donc pas de décalage). |

Commence avec de simples rectangles de couleur. Les images viennent plus tard, avec repli sur les rectangles si le chargement échoue.

### 5.15 `menu.c`

Les menus **ne font pas leur propre boucle** : ce sont des états de la boucle principale. Sinon il y aurait plusieurs actualisations de fenêtre et la règle "un seul appel" serait violée.

| Fonction | Rôle |
|---|---|
| traiter | Selon l'état : haut/bas déplace la sélection, Entrée valide, Échap revient en arrière. Change l'état du jeu. |
| dessiner | Dessine le menu courant avec l'entrée sélectionnée surlignée. |
| valider menu principal (privée) | Nouvelle partie, Charger partie, Meilleurs scores, Quitter. |
| valider menu pause (privée) | Reprendre, Sauvegarder, Menu principal. |
| dessiner les slots (privée) | Les 4 slots avec leur résumé ("Slot 2 : niveau 3, score 1450" ou "Slot 3 : vide"). |
| dessiner l'écran de fin (privée) | Victoire : Niveau suivant / Menu principal. Défaite : Rejouer / Menu principal. |
| saisie du nom | Lettre par lettre, non bloquante, dans l'état "saisie du nom". Longueur bornée, caractères imprimables seulement. |

Menus exigés par l'énoncé :

- **Principal** : Nouvelle partie, Charger partie, Meilleurs scores, Quitter. Pas de "Sauvegarder" ici.
- **Pause** : Reprendre, Sauvegarder (4 slots), Menu principal.
- **Fin de niveau** : Niveau suivant ou Menu principal. **Défaite** : Rejouer ou Menu principal, avec saisie du nom si le score entre dans le top 10.

### 5.16 `sauvegarde.c`

| Fonction | Rôle |
|---|---|
| écrire | Écrit le fichier du slot en texte. Renvoie un code de réussite ou d'erreur d'écriture. |
| lire | Lit dans un **`Jeu` temporaire local**, valide tout, et ne remplace le vrai `Jeu` qu'en cas de succès. Codes de retour : succès, fichier absent, fichier corrompu (format invalide ou valeurs hors bornes). Une sauvegarde cassée ne détruit donc jamais la partie en cours. |
| résumé | Lit seulement ce qu'il faut (niveau, score) pour afficher le menu des slots. |
| valider (privée) | Vérifie positions dans la grille, compteurs dans leurs bornes, etc. |
| nom de fichier (privée) | Construit "saves/slotN.sav" de façon sûre (taille bornée). |

Les codes de retour sont des constantes (enum). Le message affiché au joueur est rangé dans le champ message de `Jeu`.

**Format du fichier** (texte, une information par ligne, lisible et déboguable à la main) :

```
BOMBERMAN 1                         signature + version du format
niveau score horloge_ms
joueur : ligne colonne vivant portee bombes_max delai_pas prochain_pas
nb_bombes                           puis une ligne par bombe active :
    ligne colonne pose_ms portee
nb_ennemis                          puis une ligne par ennemi actif :
    ligne colonne direction delai_pas prochain_pas
TYPES                               13 lignes de 15 chiffres (0 libre, 1 mur, 2 mur destructible)
BONUS                               13 lignes de 15 chiffres (0 aucun, 1 portée, 2 bombe, 3 vitesse)
FEU                                 13 lignes de 15 entiers séparés par des espaces
```

Comme **tous** les chronos sont relatifs à l'horloge de jeu, et que celle-ci est sauvegardée, recharger restaure bombes et feux exactement dans leur état, sans recalcul.

### 5.17 `score.c`

| Fonction | Rôle |
|---|---|
| charger | Lit `data/scores.txt` (une ligne par score : nom, score, niveau). Fichier absent : classement vide, **sans erreur**. Lignes invalides ignorées. |
| enregistrer | Réécrit le fichier (10 lignes max). |
| entre dans le top | Vrai si score > 0 et (classement non plein ou score supérieur au dernier). |
| insérer | Insère à la bonne place (tri par insertion) en décalant ; jamais plus de 10 entrées. |
| gain de fin de niveau | Applique la formule du bonus de rapidité. |

**Formule de score** (à recopier dans le README) :

| Évènement | Points |
|---|---|
| Mur destructible détruit | +10 |
| Bonus ramassé | +50 |
| Ennemi tué | +100 |
| Niveau terminé | +500 |
| Bonus de rapidité | +5 × max(0, 120 − secondes passées dans le niveau) |

Le score est cumulé sur toute la partie et inscrit au classement à la fin.

---

## 6. Boucle de jeu et machine à états

### La boucle (section 6 de l'énoncé), étape par étape

À chaque tour, tant que l'état n'est pas "quitter" :

1. Relever le temps de début d'image.
2. Dessiner l'image courante, puis actualiser la fenêtre (**le** seul appel du programme).
3. Lire au plus un événement clavier.
4. Résoudre les événements selon l'état (menu ou jeu).
5. Mettre à jour le jeu avec le temps réel écoulé depuis l'image précédente.
6. Résoudre les collisions et la fin de niveau.
7. Relever le temps de fin d'image, calculer la durée de l'image.
8. Attendre le temps restant si l'image a été plus rapide que DUREE_IMAGE_MS.

### Horloge de jeu

La mise à jour avance l'horloge de jeu du temps réel écoulé **uniquement si l'état est "en jeu"**. Conséquences :

- la pause gèle tout (bombes, feux, délais de pas) sans aucune astuce ;
- une bombe dure 2 s de jeu quel que soit le nombre d'images affichées (exigence de la section 7 de l'énoncé) ;
- la sauvegarde est cohérente.

Si le temps écoulé est énorme (fenêtre déplacée, machine figée), le plafonner à 100 ms pour éviter des téléportations. Test à faire : baisser temporairement FPS à 10, la bombe doit toujours exploser après 2 s.

### Machine à états

| État actuel | Évènement | État suivant |
|---|---|---|
| Menu principal | Nouvelle partie | En jeu |
| Menu principal | Charger partie | Choix du slot (charger) |
| Menu principal | Meilleurs scores | Scores |
| Menu principal | Quitter | Quitter |
| Choix du slot (charger) | Slot valide choisi | En jeu |
| Choix du slot (charger) | Slot vide ou corrompu | reste ici, message affiché |
| Choix du slot (charger) / Scores | Échap | Menu principal |
| En jeu | Échap ou P | Pause |
| En jeu | Joueur mort | Défaite |
| En jeu | Plus aucun ennemi | Victoire |
| Pause | Reprendre | En jeu |
| Pause | Sauvegarder | Choix du slot (sauvegarder) |
| Pause | Menu principal | Menu principal |
| Choix du slot (sauvegarder) | Slot choisi / Échap | Pause |
| Victoire | Niveau suivant | En jeu (niveau +1) |
| Victoire | Menu principal | Menu principal |
| Défaite | Score dans le top 10 | Saisie du nom |
| Défaite | Rejouer | En jeu (nouvelle partie) |
| Défaite / Saisie du nom | Menu principal / nom validé | Menu principal |

Le déplacement du joueur est dans la mise à jour (il dépend du temps), pas dans le traitement des événements. La pose de bombe et la pause sont, elles, des événements ponctuels.

### Ordre de mise à jour dans une image de jeu

L'ordre compte pour que tout soit cohérent :

1. avancer l'horloge de jeu ;
2. joueur : déplacement, pose de bombe ;
3. bombes : explosions éventuelles (créent du feu, détruisent des murs) ;
4. extinction des feux expirés ;
5. ennemis : déplacement ;
6. collisions : feu/joueur, feu/ennemis, ennemi/joueur, bonus ;
7. fin de niveau : défaite si joueur mort, victoire si plus d'ennemi vivant.

---

## 7. Règles de jeu détaillées

**Plateau**
- Grille 15 x 13, bords indestructibles, piliers indestructibles aux positions (ligne paire, colonne paire), le reste libre ou destructible.
- Départ du joueur en (1, 1), zone de sécurité dégagée.

**Joueur**
- Flèches **ou** ZQSD, une case à la fois, cadence limitée par son délai de pas ; appui prolongé = il continue d'avancer.
- Bombe : espace. Impossible sur un mur, sur une case déjà occupée par une bombe, ou au-delà du maximum autorisé.
- Meurt s'il est touché par une flamme **ou** par un ennemi.
- Pause : Échap (et P).

**Bombes / explosions**
- Délai 2 s, flamme visible 0,5 s, mesurés sur l'horloge système.
- Croix de longueur maximale égale à la portée.
- Mur indestructible : bloque. Mur destructible : détruit, et bloque la suite. Bord : bloque.
- Une flamme qui atteint le joueur : défaite. Une flamme qui atteint un ennemi : l'ennemi meurt.
- Le joueur peut toujours poser une bombe (zone de sécurité, jamais entouré de murs).

**Ennemis**
- 2 + niveau ennemis, 10 au maximum. Jamais à moins de 6 cases du départ du joueur.
- Un peu plus rapides à chaque niveau.
- Marchent sur les cases libres sans bombe, sans autre ennemi, sans feu.
- Le contact tue le joueur (pas de points de vie).

**Bonus**
- 30 % des murs destructibles en cachent un. Visible une fois le mur détruit, ramassé en marchant dessus (+50).
- Plafonds : portée 6, bombes 5, délai de pas minimum 70 ms.
- Conservés d'un niveau à l'autre.

**Victoire / défaite**
- Victoire : plus aucun ennemi vivant. Écran "Niveau terminé" avec niveau suivant ou menu principal.
- Défaite : écran "Perdu", saisie du nom si top 10, retour au menu.

---

## 8. Génération des niveaux

**Niveau 1** : fixe, identique à chaque partie.

**Niveaux 2 et suivants** :

1. Vider le plateau, poser les murs indestructibles : bords + piliers en (ligne paire, colonne paire).
2. Pour chaque case libre hors zone de sécurité, la transformer en mur destructible avec PROBA_MUR_DEST % de chances. Option : +2 % par niveau, plafonné à 75 %.
3. Zone de sécurité : (1,1), (1,2), (2,1) au minimum restent libres, pour que le joueur puisse poser une bombe **et** s'échapper.
4. Cacher les bonus dans les murs destructibles.
5. Vérifier la viabilité par un BFS depuis le départ, en considérant les murs **destructibles comme franchissables** (on peut les détruire). On vérifie que toutes les cases qui ne sont pas des murs indestructibles sont atteignables. Avec la grille à piliers, c'est vrai en général, mais le test est une garantie, et un bon exercice : file implémentée dans un tableau de taille LIGNES x COLONNES, tableau "visité" de la même taille.
6. Si le test échoue : régénérer, avec **un nombre d'essais borné** (50) puis repli sur le niveau fixe, pour ne jamais boucler à l'infini.
7. Placer les ennemis sur des cases libres atteignables, à distance d'au moins DISTANCE_MIN_SPAWN du joueur (la distance se récupère dans le BFS).

Objectif réalisable : on gagne en tuant des ennemis, placés sur des cases atteignables, et tous les murs peuvent être détruits. Un ennemi momentanément emmuré n'est pas un problème : le joueur ouvre le chemin à la bombe.

---

## 9. Robustesse

- `fopen` renvoie NULL (sauvegarde ou scores) : message à l'écran, le jeu continue.
- Sauvegarde corrompue, tronquée ou modifiée à la main : refus du chargement, partie en cours intacte.
- Charger un slot vide : message "Slot vide", on reste dans le menu.
- Nom du joueur : borné à TAILLE_NOM − 1 caractères, caractères imprimables seulement.
- Lectures de fichier : toujours vérifier que le nombre de valeurs lues est celui attendu.
- Case voisine : toujours tester "dans les limites" avant d'accéder au tableau.
- Tableaux pleins : poser une bombe ou ajouter un ennemi quand il n'y a plus de place renvoie un échec propre.
- Fermeture de la fenêtre (croix) : passage à l'état "quitter", fin propre.
- Images manquantes : repli sur des rectangles de couleur.

---

## 10. Makefile (à écrire toi-même)

Ce qu'il doit faire :

- compiler tous les `.c` de `src/` en `.o`, puis lier avec MLV pour produire l'exécutable ;
- options : tous les avertissements (`-Wall -Wextra`), norme C99, la macro POSIX (voir §5.3), dossier `src` dans le chemin des en-têtes ;
- masquer l'affichage des commandes (préfixe `@`) pour être **silencieux**. Le vrai sens de "compiler silencieusement" : aucun warning ;
- créer les dossiers `saves/` et `data/` ;
- une cible `clean` qui supprime les `.o` et l'exécutable (à lancer avant de faire l'archive) ;
- déclarer `all` et `clean` comme cibles factices (`.PHONY`).

Piège : si tu modifies un `.h`, les `.o` ne sont pas recompilés tout seuls. Fais `make clean && make`, ou étudie les dépendances automatiques plus tard.

---

## 11. Ordre de développement conseillé

Chaque étape doit **compiler et tourner** avant de passer à la suivante.

| # | Étape | Modules touchés | Test |
|---|---|---|---|
| 1 | Fenêtre + boucle imposée à 60 FPS | main, jeu, temps | Fenêtre stable, CPU bas. |
| 2 | Plateau fixe affiché | plateau, niveau, affichage | Le niveau 1 s'affiche. |
| 3 | Entrées + joueur | entrees, joueur | Flèches et ZQSD, appui prolongé, murs bloquants. |
| 4 | Bombes | bombe | Pose sur espace, explose après 2 s, **même avec FPS à 10**. |
| 5 | Explosions | explosion | Croix, arrêt aux murs, destruction des murs destructibles. |
| 6 | Mort du joueur + état de fin | collisions, jeu | Défaite sur flamme. |
| 7 | Ennemis | ennemi | Marche, mort sur flamme, tue au contact. |
| 8 | Victoire (plus d'ennemis) + niveau suivant | jeu | Enchainement 1 puis 2. |
| 9 | Génération aléatoire | niveau | 100 niveaux d'affilée sans souci ; BFS validé. |
| 10 | Bonus | bonus | Cachés, visibles, appliqués, plafonnés. |
| 11 | Menus + pause | menu | Tous les états et retours. |
| 12 | Sauvegardes | sauvegarde | Sauver, quitter, recharger ; fichier cassé à la main. |
| 13 | Scores | score | Top 10 trié, persistant. |
| 14 | Finitions | tout | README, commentaires, zéro warning, test en salle de TP. |

Astuce : une fonction de debug qui affiche la grille dans la console (déclenchée par une touche) fait gagner beaucoup de temps aux étapes 5 et 9.

---

## 12. Correspondance énoncé → projet

| Exigence de l'énoncé | Où c'est traité |
|---|---|
| Code `.c/.h`, Makefile silencieux, README | §2, §10, README.md |
| MLV obligatoire | affichage, entrées, menu |
| Gestion robuste (saisie, fichier absent) | §9 |
| FPS propre, un seul actualise-fenêtre | §5.14, §6 |
| Plateau : libres, départ, murs dest., murs indest. | §5.6, §5.7, §7 |
| Déplacements flèches ou ZQSD, bombe, collisions murs | §5.5, §5.8 |
| Appuis prolongés | §5.5 |
| Bombe : position, délai, rayon max, 4 directions | §5.9, §5.10 |
| Explosion arrêtée par mur, destruction des destructibles | §5.10 |
| Joueur touché : il perd | §5.13 |
| Toujours pouvoir poser une bombe | §5.9, §8 |
| Collisions à jour quand un mur tombe | §5.13 |
| Victoire / défaite + écran + suite ou menu | §5.15, §6 |
| Niveau 1 fixe, suivants aléatoires viables | §5.7, §8 |
| Pause : reprendre / sauvegarder (4 slots) / menu | §5.15, §5.16 |
| Chargement d'un slot inexistant géré | §5.16 |
| Top 10 + formule dans le README | §5.17, README.md |
| Menu principal (4 options) | §5.15 |
| Modules, fonctions courtes, commentaires | §1, §2 |
| 2 fonctionnalités "plus loin" | Ennemis (§5.11) + Bonus dans les murs (§5.12) |
| Boucle de jeu courte | §6 |
| Temps basé sur l'horloge, pas sur les images | §5.3, §6 |
| Option POSIX pour `clock_gettime` | §5.3, §10 |

---

## 13. Questions à savoir expliquer (entrainement soutenance)

- Pourquoi `clock_gettime` demande-t-il une option de compilation ?
- Pourquoi l'horloge de jeu s'arrête-t-elle pendant la pause, et qu'est-ce que ça simplifie ?
- Pourquoi un seul appel d'actualisation de fenêtre, et comment les menus le respectent-ils ?
- Que se passe-t-il si une explosion et un déplacement ont lieu dans la même image ? (l'ordre du §6)
- Comment sais-tu qu'un niveau généré est viable ?
- Pourquoi la lecture d'une sauvegarde passe-t-elle par un `Jeu` temporaire ?
- Comment évites-tu `malloc` ? (tableaux fixes + champ actif) Les variables globales ? (`Jeu` dans `main`, passé par pointeur)
