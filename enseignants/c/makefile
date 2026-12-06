all : parser grapher gen_maze

parser : encodage.c parser_json.c src/cJSON.c
	gcc -Wall $^ -o $@

grapher : encodage.c graphicage.c graph.c src/lodepng.c
	gcc -Wall $^ -o $@

gen_maze : encodage.c generator.c gen_maze.c
	gcc -Wall $^ -o $@

clean: 
	rm -rf parser parser gen_maze