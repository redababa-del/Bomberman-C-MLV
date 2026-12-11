/* -D_POSIX_C_SOURCE=199309L active les fonctions POSIX de gestion du temps (clock_gettime(), nanosleep()) */

CC = gcc
CFLAGS = -W -Wall -std=c89 -pedantic -D_POSIX_C_SOURCE=199309L
CPPFLAGS = -Iincludes
LDLIBS = -lMLV

SRC = src

EXEC = jeu_bomberman

OBJ = main.o jeu.o affichage.o plateau.o niveau.o temps.o joueur.o bombe.o explosion.o bonus.o score.o menu.o sauvegarde.o

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) -o $@ $^ $(LDLIBS)

main.o: $(SRC)/main.c includes/jeu.h includes/menu.h includes/affichage.h includes/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

jeu.o: $(SRC)/jeu.c includes/jeu.h includes/types.h includes/plateau.h includes/niveau.h includes/temps.h includes/joueur.h includes/bombe.h includes/explosion.h includes/bonus.h includes/score.h includes/menu.h includes/sauvegarde.h includes/affichage.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

affichage.o: $(SRC)/affichage.c includes/affichage.h includes/types.h includes/plateau.h includes/joueur.h includes/bombe.h includes/explosion.h includes/bonus.h includes/score.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

plateau.o: $(SRC)/plateau.c includes/plateau.h includes/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

niveau.o: $(SRC)/niveau.c includes/niveau.h includes/plateau.h includes/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

temps.o: $(SRC)/temps.c includes/temps.h includes/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

joueur.o: $(SRC)/joueur.c includes/joueur.h includes/types.h includes/plateau.h includes/bombe.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

bombe.o: $(SRC)/bombe.c includes/bombe.h includes/types.h includes/plateau.h includes/temps.h includes/explosion.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

explosion.o: $(SRC)/explosion.c includes/explosion.h includes/types.h includes/plateau.h includes/temps.h includes/bonus.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

bonus.o: $(SRC)/bonus.c includes/bonus.h includes/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

score.o: $(SRC)/score.c includes/score.h includes/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

menu.o: $(SRC)/menu.c includes/menu.h includes/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

sauvegarde.o: $(SRC)/sauvegarde.c includes/sauvegarde.h includes/types.h includes/plateau.h includes/joueur.h includes/bombe.h includes/bonus.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC) *~

.PHONY: all clean
