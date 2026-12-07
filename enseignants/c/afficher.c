/* afficher : dessine un labyrinthe (et sa solution en rouge) dans une image PNG.
   Usage : afficher [-i ENTREE.json] [-o IMAGE.png] [-s TILESET.png] [-z TAILLE_TUILE] */
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "graphicage.h"
#include "maze_io.h"

#define TUILES_PAR_DEFAUT "tileset.png"

/* Colore en rouge le centre de la cellule c et le trait vers la cellule suivante */
static void rouge(unsigned char *img, long largeur_px, long x0, long y0, long x1, long y1) {
    long xa = x0 < x1 ? x0 : x1, xb = x0 < x1 ? x1 : x0;
    long ya = y0 < y1 ? y0 : y1, yb = y0 < y1 ? y1 : y0;
    for (long y = ya; y <= yb; y++)
        for (long x = xa; x <= xb; x++) {
            unsigned char *p = img + ((size_t)y * largeur_px + x) * 4;
            p[0] = 255; p[1] = 0; p[2] = 0; p[3] = 255;
        }
}

int main(int argc, char **argv) {
    const char *entree = NULL, *sortie = "labyrinthe.png", *tileset = TUILES_PAR_DEFAUT;
    unsigned taille = 0;
    int opt;
    while ((opt = getopt(argc, argv, "i:o:s:t:")) != -1) {
        switch (opt) {
            case 'i': entree = optarg; break;
            case 'o': sortie = optarg; break;
            case 's': tileset = optarg; break;
            case 't': taille = (unsigned)atoi(optarg); break;
            default:
                fprintf(stderr, "Usage : %s [-i ENTREE.json] [-o IMAGE.png] [-s TILESET.png] [-t TAILLE_TUILE]\n"
                                "  Le tileset fait 6*TAILLE de large pour TAILLE de haut (TAILLE déduite si -t absent)\n"
                                "  DEBUG=1 : mode débogage\n", argv[0]);
                return 1;
        }
    }

    /* Taille de tuile : déduite de la hauteur du tileset si non fournie */
    if (taille == 0) {
        unsigned char *im = NULL; unsigned w, h;
        if (lodepng_decode32_file(&im, &w, &h, tileset)) {
            fprintf(stderr, "Impossible de lire le tileset \"%s\" (option -s)\n", tileset);
            return 1;
        }
        free(im);
        taille = h;
    }

    char *json = lire_tout(entree);
    if (json == NULL) return 1;
    Labyrinthe src; T_lab lab; int sol_len;
    if (json_vers_lab(json, &src, &lab, &sol_len)) { free(json); return 1; }
    free(json);

    long W = lab.w, H = lab.h;
    int *map = malloc(W * H * sizeof(int));
    lab_vers_map(&lab, map);

    unsigned char *tiles = build_tiles(tileset, taille);
    if (tiles == NULL) { free(map); liberer_labyrinthe(&src, &lab); return 1; }
    unsigned char *img = build_maze((unsigned)W, (unsigned)H, map, tiles, taille);
    if (img == NULL) { fprintf(stderr, "Echec de construction de l'image\n"); return 1; }

    long Lpx = W * taille;
    if (sol_len > 0) {
        long m = taille / 2, ep = taille >= 12 ? taille / 6 : 0;
        for (int i = 0; i < sol_len; i++) {
            int c = src.solution[i];
            if (c < 0 || c >= W * H) continue;
            long cx = (c % W) * taille + m, cy = (c / W) * taille + m;
            if (i + 1 < sol_len && src.solution[i+1] >= 0 && src.solution[i+1] < W * H) {
                int d = src.solution[i+1];
                long dx = (d % W) * taille + m, dy = (d / W) * taille + m;
                rouge(img, Lpx, (cx < dx ? cx : dx) - ep, (cy < dy ? cy : dy) - ep,
                           (cx < dx ? dx : cx) + ep, (cy < dy ? dy : cy) + ep);
            } else {
                rouge(img, Lpx, cx - ep, cy - ep, cx + ep, cy + ep);
            }
        }
        DBG("solution tracée en rouge (%d cellules)", sol_len);
    }

    unsigned err = lodepng_encode32_file(sortie, img, (unsigned)Lpx, (unsigned)(H * taille));
    if (err) fprintf(stderr, "Erreur PNG : %s\n", lodepng_error_text(err));
    else DBG("image %ldx%ld écrite dans %s", Lpx, H * taille, sortie);

    free(img); free(tiles); free(map);
    liberer_labyrinthe(&src, &lab);
    return err ? 1 : 0;
}
