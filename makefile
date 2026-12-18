
CC = gcc
CFLAGS = -W -Wall -std=c89 -pedantic -D_POSIX_C_SOURCE=199309L
CPPFLAGS =
LDLIBS = -lMLV

EXEC = jeu_bomberman

OBJ = main.o jeu.o affichage.o plateau.o niveau.o temps.o joueur.o bombe.o explosion.o bonus.o score.o menu.o sauvegarde.o

all: saves $(EXEC)

saves:
	mkdir -p saves

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC) *~

.PHONY: all clean saves
