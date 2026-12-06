// oxipng -o 4 image.png


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "graphicage.h"



int main(int argc, char **argv)
{
    unsigned char *tiles;
    unsigned long parsed_size;
    char *end;

    unsigned size;

    if (argc != 3) {
        fprintf(stderr,
                "Usage : %s tileset.png taille\n",
                argv[0]);
        return 1;
    }

    parsed_size = strtoul(argv[2], &end, 10);

    if (*argv[2] == '\0' || *end != '\0' ||
        parsed_size == 0 || parsed_size > UINT_MAX) {
        fprintf(stderr, "Taille invalide\n");
        return 1;
    }

    size = (unsigned)parsed_size;

    /* Construction des 16 tuiles */
    tiles = build_tiles(argv[1], size);

    if (tiles == NULL)
        return 1;

    /* Exemple : les masques des 12 cases */
    int map[12] = {
        6,  14,  10,  12,
        7,  15,   14,  13,
        3,  11,   9,   1
    };

    /* tiles est le tableau RGBA des 16 tuiles */
    unsigned char *image = build_maze(
        4,          /* largeur en cases */
        3,          /* hauteur en cases */
        map,
        tiles,
        size         /* taille en pixels */
    );

    if (image != NULL) {

        lodepng_encode32_file(
            "labyrinthe.png",
            image,
            4*size,
            3*size
        );

        free(image);
    }

    free(tiles);


}


#ifdef COMMENT

unsigned char *tiles;
unsigned size;
size = 100;

/* Construction des 16 tuiles */
tiles = build_tiles("../tiles/GPT_tileset_white.png", size);

if (tiles == NULL)
    return 1;

/* tiles est le tableau RGBA des 16 tuiles */
unsigned char *image = build_maze(
    l.largeur,          /* largeur en cases */
    l.hauteur,          /* hauteur en cases */
    map,
    tiles,
    size         /* taille en pixels */
);

if (image != NULL) {

    lodepng_encode32_file(
        "labyrinthe.png",
        image,
        l.largeur*size,
        l.hauteur*size
    );

    free(image);
}

free(tiles);

#endif