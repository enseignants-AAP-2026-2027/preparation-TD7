all : parser grapher gen_maze 
claude : generer resoudre afficher

CC     = gcc
CFLAGS = -O2 -Wall -I.
LIBS   =
USER   = encodage.o generator.o graphicage.o
THIRD  = src/cJSON.c src/lodepng.c


generer:  generer.o  maze_io.o $(USER) $(THIRD)
	$(CC) -o $@ $^ $(LIBS)
resoudre: resoudre.o maze_io.o $(USER) $(THIRD)
	$(CC) -o $@ $^ $(LIBS)
afficher: afficher.o maze_io.o $(USER) $(THIRD)
	$(CC) -o $@ $^ $(LIBS)

# graphicage.h inclut "src/lodepng.h" : le dossier src/ contient une copie/lien de lodepng.h
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

parser : encodage.c parser.c src/cJSON.c
	gcc -Wall $^ -o $@

grapher : encodage.c graphicage.c graph.c src/lodepng.c
	gcc -Wall $^ -o $@

gen_maze : encodage.c generator.c gen_maze.c
	gcc -Wall $^ -o $@

clean: 
	rm -rf *.o parser parser gen_maze generer resoudre afficher