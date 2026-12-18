CC=gcc
CFLAGS=-W -Wall -pedantic -std=c89 -O2 -D_POSIX_C_SOURCE=199309L
LDFLAGS=-lMLV
EXEC=bomberman

OBJ=main.o temps.o

$(EXEC): $(OBJ)
	$(CC) -o $(EXEC) $(OBJ) $(LDFLAGS)

main.o: main.c types.h temps.h jeu.h evenements.h affichage.h sauvegarde.h
	$(CC) -o main.o $(CFLAGS) -c main.c

temps.o: temps.c temps.h
	$(CC) -o temps.o $(CFLAGS) -c temps.c

niveau.o: niveau.c niveau.h types.h
	$(CC) -o niveau.o $(CFLAGS) -c niveau.c

joueur.o: joueur.c joueur.h types.h niveau.h
	$(CC) -o joueur.o $(CFLAGS) -c joueur.c

bombe.o: bombe.c bombe.h types.h niveau.h
	$(CC) -o bombe.o $(CFLAGS) -c bombe.c

ennemi.o: ennemi.c ennemi.h types.h niveau.h
	$(CC) -o ennemi.o $(CFLAGS) -c ennemi.c

jeu.o: jeu.c jeu.h types.h niveau.h joueur.h bombe.h ennemi.h
	$(CC) -o jeu.o $(CFLAGS) -c jeu.c

evenements.o: evenements.c evenements.h types.h
	$(CC) -o evenements.o $(CFLAGS) -c evenements.c

affichage.o: affichage.c affichage.h types.h
	$(CC) -o affichage.o $(CFLAGS) -c affichage.c

sauvegarde.o: sauvegarde.c sauvegarde.h types.h
	$(CC) -o sauvegarde.o $(CFLAGS) -c sauvegarde.c

clean:
	rm -rf *.o *~ $(EXEC)