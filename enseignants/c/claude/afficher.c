/* afficher : dessine un labyrinthe (et sa solution en rouge) dans une image PNG.

   Usage : afficher [-i ENTREE.json] [-o IMAGE.png] [-w TILESET_BLANC.png] [-r TILESET_ROUGE.png] [-t TAILLE]

   Deux tilesets de même taille sont utilisés (6*T de large, T de haut) :
     - la version blanche dessine le labyrinthe ;
     - la version rouge sert à tracer le chemin solution : pour chaque cellule du chemin, on prend la
       tuile rouge correspondant aux seuls passages empruntés (cellule précédente / suivante) et on
       reporte ses pixels rouges sur la tuile blanche de la cellule. */
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "graphicage.h"
#include "maze_io.h"

#define BLANC_DEFAUT "2d_maze_tiles_white.png"
#define ROUGE_DEFAUT "2d_maze_tiles_red.png"

/* Pixel "rouge" d'une tuile rouge : opaque et dominé par le rouge */
static int est_rouge(const unsigned char *p) {
    return p[3] > 128 && p[0] > 180 && p[1] < 100 && p[2] < 100;
}

/* Bit d'ouverture (N=1,E=2,S=4,O=8) pour aller de la cellule a vers la cellule b */
static int bit_vers(long a, long b, long w) {
    if (b == a - w) return 1;
    if (b == a + 1) return 2;
    if (b == a + w) return 4;
    if (b == a - 1) return 8;
    return 0;
}

/* Taille de tuile déduite de la hauteur du tileset (largeur attendue : 6 * hauteur) */
static unsigned taille_tileset(const char *fichier) {
    unsigned char *im = NULL; unsigned w, h;
    if (lodepng_decode32_file(&im, &w, &h, fichier)) {
        fprintf(stderr, "Impossible de lire le tileset \"%s\"\n", fichier);
        return 0;
    }
    free(im);
    return h;
}

static void usage(const char *p) {
    fprintf(stderr,
        "Usage : %s [-i ENTREE.json] [-o IMAGE.png] [-w TILESET_BLANC.png] [-r TILESET_ROUGE.png] [-t TAILLE]\n"
        "  -w : tileset blanc, dessine le labyrinthe (défaut : %s)\n"
        "  -r : tileset rouge, trace la solution     (défaut : %s)\n"
        "  -t : taille d'une tuile en pixels (hauteur du tileset ; déduite du tileset blanc si absent)\n"
        "  DEBUG=1 : mode débogage (stderr)\n", p, BLANC_DEFAUT, ROUGE_DEFAUT);
}

int main(int argc, char **argv) {
    const char *entree = NULL, *sortie = "labyrinthe.png";
    const char *blanc = BLANC_DEFAUT, *rouge = ROUGE_DEFAUT;
    unsigned T = 0;
    int opt;

    while ((opt = getopt(argc, argv, "i:o:w:r:t:")) != -1) {
        switch (opt) {
            case 'i': entree = optarg; break;
            case 'o': sortie = optarg; break;
            case 'w': blanc = optarg; break;
            case 'r': rouge = optarg; break;
            case 't': T = (unsigned)atoi(optarg); break;
            default: usage(argv[0]); return 1;
        }
    }

    if (T == 0) T = taille_tileset(blanc);
    if (T == 0) return 1;
    DBG("tilesets : blanc=%s rouge=%s, tuile=%u px", blanc, rouge, T);

    char *json = lire_tout(entree);
    if (json == NULL) return 1;
    Labyrinthe src; T_lab lab; int sol_len;
    if (json_vers_lab(json, &src, &lab, &sol_len)) { free(json); return 1; }
    free(json);

    long W = lab.w, H = lab.h;
    int *map = malloc(W * H * sizeof(int));
    lab_vers_map(&lab, map);

    unsigned char *tuiles_b = build_tiles(blanc, T);
    unsigned char *tuiles_r = (sol_len > 0) ? build_tiles(rouge, T) : NULL;
    if (tuiles_b == NULL || (sol_len > 0 && tuiles_r == NULL)) {
        free(tuiles_b); free(tuiles_r); free(map); liberer_labyrinthe(&src, &lab);
        return 1;
    }
    unsigned char *img = build_maze((unsigned)W, (unsigned)H, map, tuiles_b, T);
    if (img == NULL) { fprintf(stderr, "Echec de construction de l'image\n"); return 1; }

    size_t Lpx = (size_t)W * T, octets_tuile = (size_t)T * T * 4;

    if (sol_len > 0) {
        for (int i = 0; i < sol_len; i++) {
            long c = src.solution[i];
            if (c < 0 || c >= W * H) { DBG("solution[%d]=%ld hors labyrinthe, ignoré", i, c); continue; }
            int pm = 0;   /* passages empruntés dans cette cellule */
            if (i > 0)           pm |= bit_vers(c, src.solution[i-1], W);
            if (i + 1 < sol_len) pm |= bit_vers(c, src.solution[i+1], W);
            const unsigned char *tr = tuiles_r + (size_t)pm * octets_tuile;
            long x0 = (c % W) * T, y0 = (c / W) * T;
            for (unsigned y = 0; y < T; y++)
                for (unsigned x = 0; x < T; x++) {
                    const unsigned char *p = tr + ((size_t)y * T + x) * 4;
                    if (est_rouge(p))
                        memcpy(img + (((size_t)(y0 + y)) * Lpx + (x0 + x)) * 4, p, 4);
                }
        }
        DBG("solution tracée en rouge (%d cellules)", sol_len);
    }

    unsigned err = lodepng_encode32_file(sortie, img, (unsigned)Lpx, (unsigned)(H * T));
    if (err) fprintf(stderr, "Erreur PNG : %s\n", lodepng_error_text(err));
    else DBG("image %zux%ld écrite dans %s", Lpx, H * T, sortie);

    free(img); free(tuiles_b); free(tuiles_r); free(map);
    liberer_labyrinthe(&src, &lab);
    return err ? 1 : 0;
}
