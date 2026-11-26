CC = gcc
CFLAGS = -Wall -Wextra -g $(shell pkg-config --cflags MLV)
LDFLAGS = $(shell pkg-config --libs MLV)

EXEC = jeu_bomberman
OBJ = main.o jeu.o affichage.o plateau.o niveau.o temps.o joueur.o bombe.o explosion.o bonus.o score.o menu.o sauvegarde.o

.PHONY: all clean

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC)