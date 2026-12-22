# Bomberman — C / MLV

Jeu Bomberman développé en **C (C89)** avec **MLV** (projet de programmation impérative, L2 Informatique).

## Compilation

    make clean && make
    ./jeu_bomberman

- `make clean` nettoie les fichiers compilés.
- `Makefile` avec `-D_POSIX_C_SOURCE=199309L` pour `clock_gettime()` et `nanosleep()`.

## Contrôles

- **Flèches / ZQSD** : déplacer le joueur (collisions sur les 4 coins)
- **Espace** : poser une bombe
- **Échap** : pause

## Fonctionnalités

- **Menus** : nouvelle partie, charger, meilleurs scores, pause, écrans de fin, quitter.
- **Niveaux (11×13)** : niveau 1 fixe, suivants aléatoires ; objectif : casser tous les murs destructibles.
- **Bombes** : explosion après 2 s, flammes 0,5 s sur 4 directions (bloquées par les murs solides, pas de réaction en chaîne).
- **Bonus** (1/3 par mur cassé) : bombe (max 8), portée (max 10), vitesse (max 20).
- **Classements** : top 10 dans `scores.txt` (100/niveau, 10/mur, 20/bonus, 5/s sous 120 s) et records dans `meilleurs_temps.txt` (`nom temps_ms`).
- **Sauvegardes** : 4 slots texte vérifiés au chargement (niveau, score, temps, grille, joueur, bombes, bonus).
- **Pause** : fige le chrono, les bombes et les flammes.

## Structure du projet

    .
    ├── assets/               # Sprites, fonds et ressources graphiques
    ├── inc/                  # Fichiers d'en-tête (.h)
    ├── src/
    │   ├── main.c            # Point d'entrée et boucle de jeu
    │   ├── menu.c            # Menus, boutons et gestion des clics
    │   └── affichage.c       # HUD, saisie du nom et écrans des scores
    ├── scores.txt            # Top 10 des scores
    ├── meilleurs_temps.txt   # Meilleurs temps (nom temps_ms)
    ├── Makefile              # Compilation C89 + flags POSIX
    └── README.md

## Sources & références

- Documentation officielle de la bibliothèque **MLV** (Université Gustave Eiffel)
- Spécification POSIX (`clock_gettime`, `nanosleep`, `_POSIX_C_SOURCE`)
