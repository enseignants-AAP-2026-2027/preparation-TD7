
#include <stdio.h>
#include <stdlib.h>
#include "cJSON.h"


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>
#include "lodepng.h"



#define TRUE 1
#define FALSE 0 
#define OUVERT 1
#define FERME 0

#define NB_SOURCE 6
#define NB_TUILES 16
#define RGBA 4


typedef struct {
    int largeur, hauteur;
    int depart, arrivee;
    int **labyrinthe;
    int *solution;
} Labyrinthe;

typedef struct {
    unsigned char n; 
    unsigned char e; 
    unsigned char s; 
    unsigned char o; 
    unsigned char visitee; 
    long pred; 
} T_cellule; 

typedef struct {
    long w; 
    long h; 
    T_cellule * cellules; 
} T_lab; 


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


void matrice_vers_labyrinthe(Labyrinthe *source, T_lab *lab) {
    lab->w = source->largeur;
    lab->h = source->hauteur;
    int i; 

    long n = lab->w * lab->h;

    lab->cellules = calloc(n, sizeof(T_cellule));
    if (lab->cellules == NULL) {
        fprintf(stderr,"erreur calloc");
        return;
    }

    for (long i = 0; i < n; i++) {
        long x = i % lab->w;
        long y = i / lab->w;

        lab->cellules[i].n = (y > 0) &&
            source->labyrinthe[i][i - lab->w];

        lab->cellules[i].e = (x < lab->w - 1) &&
            source->labyrinthe[i][i + 1];

        lab->cellules[i].s = (y < lab->h - 1) &&
            source->labyrinthe[i][i + lab->w];

        lab->cellules[i].o = (x > 0) &&
            source->labyrinthe[i][i - 1];

        lab->cellules[i].visitee = 0;
        lab->cellules[i].pred = -1;
    }

    for(i=0;i<lab->w * lab->h;i++) {
        lab->cellules[i].visitee = 0;
        lab->cellules[i].pred = i;  
    }
}

void lab_vers_map(T_lab *lab, int *map) {
    long n = lab->w * lab->h;

    for (long i = 0; i < n; i++) {
        map[i] = lab->cellules[i].n
               + 2 * lab->cellules[i].e
               + 4 * lab->cellules[i].s
               + 8 * lab->cellules[i].o;
    }
}

void afficher_lab(T_lab * lab, char show_pred) {
    int l,c; 

    #ifdef DEBUG
    for(l=0;l<lab->h; l++) for(c=0;c<lab->w;c++) {
        printf("%d",lab->cellules[l*lab->w+c].n);
        printf("%d",lab->cellules[l*lab->w+c].e);
        printf("%d",lab->cellules[l*lab->w+c].s);
        printf("%d",lab->cellules[l*lab->w+c].o);
        printf("%d",lab->cellules[l*lab->w+c].visitee);
    }
    printf("\n");
    #endif 

    for(l=0;l<lab->h; l++) {
        for(c=0;c<lab->w;c++) { //murs du haut
            if (lab->cellules[l*lab->w+c].n == FERME) printf("+---"); 
            else printf("+   "); 
        }
        printf("+\n"); 
    
        for(c=0;c<lab->w;c++) { //murs de gauche (et donc de droite de la cellule de gauche)
            if (lab->cellules[l*lab->w+c].o == FERME) printf("|"); 
            else printf(" "); 
            
            if (show_pred) {
                printf("%3ld", lab->cellules[l*lab->w+c].pred);
            } else {
                if (lab->cellules[l*lab->w+c].visitee) printf(" v ");
                else printf("   ");
            }
        }
        printf("|\n"); 
    }
    for(c=0;c<lab->w;c++) printf("+---"); 
    printf("+\n"); 
}

int lire_labyrinthe(const char *fichier, Labyrinthe *l) {
    FILE *f = fopen(fichier, "r");
    if (!f) return 0;

    fseek(f, 0, SEEK_END);
    long taille = ftell(f);
    rewind(f);

    char *texte = malloc(taille + 1);
    fread(texte, 1, taille, f);
    texte[taille] = '\0';
    fclose(f);

    cJSON *json = cJSON_Parse(texte);
    free(texte);
    if (!json) return 0;

    l->largeur = cJSON_GetObjectItem(json, "largeur")->valueint;
    l->hauteur = cJSON_GetObjectItem(json, "hauteur")->valueint;
    l->depart = cJSON_GetObjectItem(json, "depart")->valueint;
    l->arrivee = cJSON_GetObjectItem(json, "arrivee")->valueint;

    int n = l->largeur * l->hauteur;

    cJSON *matrice = cJSON_GetObjectItem(json, "labyrinthe");
    l->labyrinthe = malloc(n * sizeof(int *));

    for (int i = 0; i < n; i++) {
        l->labyrinthe[i] = malloc(n * sizeof(int));
        cJSON *ligne = cJSON_GetArrayItem(matrice, i);

        for (int j = 0; j < n; j++)
            l->labyrinthe[i][j] =
                cJSON_GetArrayItem(ligne, j)->valueint;
    }

    cJSON *solution = cJSON_GetObjectItem(json, "solution");
    int longueur = cJSON_GetArraySize(solution);
    l->solution = malloc(longueur * sizeof(int));

    for (int i = 0; i < longueur; i++)
        l->solution[i] =
            cJSON_GetArrayItem(solution, i)->valueint;

    cJSON_Delete(json);
    return 1;
}

int main(int argc, char **argv) {
    if (argc != 2) return 1;

    Labyrinthe l;

    if (!lire_labyrinthe(argv[1], &l)) {
        printf("Erreur de lecture.\n");
        return 1;
    }

    printf("Labyrinthe : %d x %d\n", l.largeur, l.hauteur);
    printf("Depart : %d\nArrivee : %d\n", l.depart, l.arrivee);

    printf("Solution : ");
    for (int i = 0; i < l.largeur * l.hauteur; i++)
        printf("%d ", l.solution[i]);

    printf("\n");

    T_lab lab;
    matrice_vers_labyrinthe(&l, &lab);
    afficher_lab(&lab, TRUE);

    int map[20];
    lab_vers_map(&lab, map);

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


    return 0;
}
