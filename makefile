CC = gcc
CFLAGS = -W -Wall -std=c89 -pedantic -D_POSIX_C_SOURCE=199309L
LDLIBS = -lMLV

.SILENT:

# Cible principale pour générer le jeu complet
jeu_bomberman: main.o plateau.o niveau.o temps.o bonus.o score.o menu.o joueur.o bombe.o explosion.o sauvegarde.o
	$(CC) -o $@ $^ $(LDLIBS)

# Règle générique pour compiler chaque .c en .o
%.o: %.c
	$(CC) $(CFLAGS) -c $<

# Nettoyage des fichiers compilés
clean:
	rm -f *.o jeu_bomberman test_a