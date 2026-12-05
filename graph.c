/*
    # 2D_Maze_Tiles_Red.png:   PNG image data, 320 x 64, 8-bit/color RGBA, non-interlaced
    # 2D_Maze_Tiles_White.png: PNG image data, 320 x 64, 8-bit colormap, non-interlaced
    tileset = Image.open("tiles/2D_Maze_Tiles_White.png")
    tuile4 = tileset.crop((0, 0, 64, 64))
    tuile2BG = tileset.crop((64, 0, 128, 64))
    tuile1B = tileset.crop((128, 0, 192, 64))
    tuile3BGH = tileset.crop((192, 0, 256, 64))
    tuile2HB = tileset.crop((256, 0, 320, 64))

    # # 2D_Path_Tiles.png:       PNG image data, 640 x 128, 8-bit gray+alpha, non-interlaced
    # tileset = Image.open("tiles/2D_Path_Tiles.png")
    # tuile4 = tileset.crop((0, 0, 128, 128))
    # tuile2BG = tileset.crop((128, 0, 256, 128))
    # tuile1B = tileset.crop((256, 0, 384, 128))
    # tuile3BGH = tileset.crop((384, 0, 512, 128))
    # tuile2HB = tileset.crop((512, 0, 640, 128))
*/

// oxipng -o 4 image.png


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>
#include "lodepng.h"

#define NB_SOURCE 6
#define NB_TUILES 16
#define RGBA 4

/*
    Ouvertures :
    Nord  = 1
    Est   = 2
    Sud   = 4
    Ouest = 8

    Masques des tuiles sources, dans leur ordre
    d'apparition dans le tileset.
*/
static const unsigned masks[NB_SOURCE] = {
    15, 13, 12, 5, 4, 0
};

/* Rotation horaire des ouvertures */
static unsigned rotate_mask(unsigned mask)
{
    return ((mask << 1) & 15) | (mask >> 3);
}

/* Extraction d'une tuile du tileset horizontal */
static void extract_tile(
    unsigned char *dst,
    const unsigned char *image,
    unsigned width,
    unsigned size,
    unsigned index
)
{
    unsigned y;

    for (y = 0; y < size; y++) {
        size_t src_offset =
            ((size_t)y * width + (size_t)index * size) * RGBA;

        size_t dst_offset =
            (size_t)y * size * RGBA;

        memcpy(
            dst + dst_offset,
            image + src_offset,
            (size_t)size * RGBA
        );
    }
}

/* Copie une tuile avec 0, 90, 180 ou 270 degrés horaires */
static void copy_tile(
    unsigned char *dst,
    const unsigned char *src,
    unsigned size,
    unsigned rotation
)
{
    unsigned x, y;
    unsigned dx, dy;

    rotation %= 4;

    for (y = 0; y < size; y++) {
        for (x = 0; x < size; x++) {

            switch (rotation) {
                case 0:
                    dx = x;
                    dy = y;
                    break;

                case 1:
                    dx = size - 1 - y;
                    dy = x;
                    break;

                case 2:
                    dx = size - 1 - x;
                    dy = size - 1 - y;
                    break;

                default:
                    dx = y;
                    dy = size - 1 - x;
                    break;
            }

            memcpy(
                dst + ((size_t)dy * size + dx) * RGBA,
                src + ((size_t)y * size + x) * RGBA,
                RGBA
            );
        }
    }
}

/*
    Construit les 16 configurations.

    La tuile d'indice i correspond au masque i.
    Le tableau retourné contient 16 blocs RGBA.
*/
static unsigned char *build_tiles(
    const char *filename,
    unsigned size
)
{
    unsigned char *image = NULL;
    unsigned char *tiles = NULL;
    unsigned char *source_tile = NULL;

    unsigned width, height;
    unsigned error;
    unsigned source, target, rotation;
    unsigned current_mask;

    size_t tile_bytes;
    int found;

    error = lodepng_decode32_file(
        &image,
        &width,
        &height,
        filename
    );

    if (error) {
        fprintf(stderr, "Erreur PNG : %s\n",
                lodepng_error_text(error));
        return NULL;
    }

    if (size == 0 || size > UINT_MAX / NB_SOURCE ||
        width != NB_SOURCE * size || height != size) {

        fprintf(stderr,
                "Dimensions incorrectes : %u x %u\n",
                width, height);
        free(image);
        return NULL;
    }

    tile_bytes = (size_t)size * size * RGBA;

    if (tile_bytes > SIZE_MAX / NB_TUILES) {
        fprintf(stderr, "Taille trop grande\n");
        free(image);
        return NULL;
    }

    tiles = malloc(NB_TUILES * tile_bytes);
    source_tile = malloc(tile_bytes);

    if (tiles == NULL || source_tile == NULL) {
        fprintf(stderr, "Erreur allocation memoire\n");
        free(image);
        free(tiles);
        free(source_tile);
        return NULL;
    }

    /* Génération des 16 configurations */
    for (target = 0; target < NB_TUILES; target++) {

        found = 0;

        for (source = 0;
             source < NB_SOURCE && !found;
             source++) {

            /* Extraction de la tuile source */
            extract_tile(
                source_tile,
                image,
                width,
                size,
                source
            );

            current_mask = masks[source];

            /* Recherche de la rotation nécessaire */
            for (rotation = 0; rotation < 4; rotation++) {

                if (current_mask == target) {

                    copy_tile(
                        tiles + (size_t)target * tile_bytes,
                        source_tile,
                        size,
                        rotation
                    );

                    /*printf(
                        "Tuile %2u : source %u, rotation %u degres\n",
                        target, source, rotation * 90
                    );*/

                    found = 1;
                    break;
                }

                current_mask = rotate_mask(current_mask);
            }
        }

        if (!found) {
            fprintf(stderr,
                    "Configuration %u introuvable\n",
                    target);

            free(image);
            free(tiles);
            free(source_tile);
            return NULL;
        }
    }

    free(image);
    free(source_tile);

    return tiles;
}

/*
    Construit une image de labyrinthe à partir
    d'un tableau de masques.

    map[y * width + x] = masque de la case.

    tiles contient les 16 tuiles RGBA :
    tiles[0]  = aucune ouverture
    tiles[1]  = Nord
    ...
    tiles[15] = quatre ouvertures

    Retourne un tableau RGBA à libérer avec free().
*/
unsigned char *build_maze(
    unsigned width,
    unsigned height,
    const int *map,
    const unsigned char *tiles,
    unsigned tile_size
)
{
    unsigned char *image;

    unsigned x, y;
    unsigned row;

    size_t tile_bytes;
    size_t image_width;
    size_t image_height;
    size_t image_bytes;

    if (width == 0 || height == 0 ||
        tile_size == 0 || map == NULL || tiles == NULL)
        return NULL;

    /* Dimensions de l'image */
    image_width = (size_t)width * tile_size;
    image_height = (size_t)height * tile_size;

    if (image_width > SIZE_MAX / 4)
        return NULL;

    if (image_height > SIZE_MAX / (image_width * 4))
        return NULL;

    image_bytes = image_width * image_height * 4;
    tile_bytes = (size_t)tile_size * tile_size * 4;

    image = malloc(image_bytes);

    if (image == NULL)
        return NULL;

    /* Construction case par case */
    for (y = 0; y < height; y++) {

        for (x = 0; x < width; x++) {

            int index = map[y * (size_t)width + x];

            /* Vérification du masque */
            if (index < 0 || index > 15) {
                free(image);
                return NULL;
            }

            /*
                Copie chaque ligne de la tuile
                dans la position correspondante
                de l'image finale.
            */
            for (row = 0; row < tile_size; row++) {

                size_t src_offset =
                    (size_t)index * tile_bytes
                    + (size_t)row * tile_size * 4;

                size_t dst_offset =
                    ((size_t)y * tile_size + row)
                    * image_width * 4
                    + (size_t)x * tile_size * 4;

                memcpy(
                    image + dst_offset,
                    tiles + src_offset,
                    (size_t)tile_size * 4
                );
            }
        }
    }

    return image;
}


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
