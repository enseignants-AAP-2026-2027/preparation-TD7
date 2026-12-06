#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>
#include "src/lodepng.h"

#ifndef GRAPHICAGE_H
#define GRAPHICAGE_H

unsigned char *build_maze(
    unsigned width,
    unsigned height,
    const int *map,
    const unsigned char *tiles,
    unsigned tile_size
); 

unsigned char *build_tiles(
    const char *filename,
    unsigned size
);

#endif