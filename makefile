CC = gcc
CFLAGS = -W -Wall -std=c89 -pedantic -D_POSIX_C_SOURCE=199309L
LDLIBS = -lMLV

EXEC = jeu_bomberman
OBJ = main.o jeu.o affichage.o plateau.o niveau.o temps.o joueur.o bombe.o explosion.o bonus.o score.o menu.o sauvegarde.o

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) -o $@ $^ $(LDLIBS)

main.o: main.c jeu.h menu.h affichage.h types.h
	$(CC) $(CFLAGS) -c main.c -o main.o

jeu.o: jeu.c jeu.h types.h plateau.h niveau.h temps.h joueur.h bombe.h explosion.h bonus.h score.h menu.h sauvegarde.h affichage.h
	$(CC) $(CFLAGS) -c jeu.c -o jeu.o

affichage.o: affichage.c affichage.h types.h plateau.h joueur.h bombe.h explosion.h bonus.h score.h
	$(CC) $(CFLAGS) -c affichage.c -o affichage.o

plateau.o: plateau.c plateau.h types.h
	$(CC) $(CFLAGS) -c plateau.c -o plateau.o

niveau.o: niveau.c niveau.h plateau.h types.h
	$(CC) $(CFLAGS) -c niveau.c -o niveau.o

temps.o: temps.c temps.h types.h
	$(CC) $(CFLAGS) -c temps.c -o temps.o

joueur.o: joueur.c joueur.h types.h plateau.h bombe.h
	$(CC) $(CFLAGS) -c joueur.c -o joueur.o

bombe.o: bombe.c bombe.h types.h plateau.h temps.h explosion.h
	$(CC) $(CFLAGS) -c bombe.c -o bombe.o

explosion.o: explosion.c explosion.h types.h plateau.h temps.h bonus.h
	$(CC) $(CFLAGS) -c explosion.c -o explosion.o

bonus.o: bonus.c bonus.h types.h
	$(CC) $(CFLAGS) -c bonus.c -o bonus.o

score.o: score.c score.h types.h
	$(CC) $(CFLAGS) -c score.c -o score.o

menu.o: menu.c menu.h types.h
	$(CC) $(CFLAGS) -c menu.c -o menu.o

sauvegarde.o: sauvegarde.c sauvegarde.h types.h plateau.h joueur.h bombe.h bonus.h
	$(CC) $(CFLAGS) -c sauvegarde.c -o sauvegarde.o

clean:
	rm -f $(OBJ) $(EXEC) *~
