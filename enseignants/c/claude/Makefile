CC     = gcc
CFLAGS = -O2 -Wall -I.
LIBS   =
USER   = encodage.o generator.o graphicage.o
THIRD  = cJSON.o lodepng.o

all: generer resoudre afficher

generer:  generer.o  maze_io.o $(USER) $(THIRD)
	$(CC) -o $@ $^ $(LIBS)
resoudre: resoudre.o maze_io.o $(USER) $(THIRD)
	$(CC) -o $@ $^ $(LIBS)
afficher: afficher.o maze_io.o $(USER) $(THIRD)
	$(CC) -o $@ $^ $(LIBS)

# graphicage.h inclut "src/lodepng.h" : le dossier src/ contient une copie/lien de lodepng.h
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o generer resoudre afficher
