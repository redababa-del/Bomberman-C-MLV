CC = gcc
CFLAGS = -W -Wall -std=c89 -pedantic -O2 -D_POSIX_C_SOURCE=199309L
CPPFLAGS = -Iinc
LDLIBS = -lMLV

SRC = src

EXEC = jeu_bomberman

OBJ = main.o jeu.o affichage.o plateau.o niveau.o temps.o joueur.o bombe.o explosion.o bonus.o score.o menu.o sauvegarde.o

all: saves $(EXEC)

saves:
	mkdir -p saves

$(EXEC): $(OBJ)
	$(CC) -o $@ $^ $(LDLIBS)

main.o: $(SRC)/main.c inc/jeu.h inc/menu.h inc/affichage.h inc/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

jeu.o: $(SRC)/jeu.c inc/jeu.h inc/types.h inc/plateau.h inc/niveau.h inc/temps.h inc/joueur.h inc/bombe.h inc/explosion.h inc/bonus.h inc/score.h inc/menu.h inc/sauvegarde.h inc/affichage.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

affichage.o: $(SRC)/affichage.c inc/affichage.h inc/types.h inc/plateau.h inc/joueur.h inc/bombe.h inc/explosion.h inc/bonus.h inc/score.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

plateau.o: $(SRC)/plateau.c inc/plateau.h inc/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

niveau.o: $(SRC)/niveau.c inc/niveau.h inc/plateau.h inc/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

temps.o: $(SRC)/temps.c inc/temps.h inc/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

joueur.o: $(SRC)/joueur.c inc/joueur.h inc/types.h inc/plateau.h inc/bombe.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

bombe.o: $(SRC)/bombe.c inc/bombe.h inc/types.h inc/plateau.h inc/temps.h inc/explosion.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

explosion.o: $(SRC)/explosion.c inc/explosion.h inc/types.h inc/plateau.h inc/temps.h inc/bonus.h inc/score.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

bonus.o: $(SRC)/bonus.c inc/bonus.h inc/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

score.o: $(SRC)/score.c inc/score.h inc/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

menu.o: $(SRC)/menu.c inc/menu.h inc/types.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

sauvegarde.o: $(SRC)/sauvegarde.c inc/sauvegarde.h inc/types.h inc/plateau.h inc/joueur.h inc/bombe.h inc/bonus.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC) *~

.PHONY: all clean saves