/* resoudre : plus court chemin entre depart et arrivee (BFS).
   Usage : resoudre [-i ENTREE.json] [-o SORTIE.json] */
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "generator.h"
#include "maze_io.h"

int main(int argc, char **argv) {
    const char *entree = NULL, *sortie = NULL;
    int opt;
    while ((opt = getopt(argc, argv, "i:o:")) != -1) {
        switch (opt) {
            case 'i': entree = optarg; break;
            case 'o': sortie = optarg; break;
            default:
                fprintf(stderr, "Usage : %s [-i ENTREE.json] [-o SORTIE.json]\n(DEBUG=1 : mode débogage)\n", argv[0]);
                return 1;
        }
    }

    char *json = lire_tout(entree);
    if (json == NULL) return 1;

    Labyrinthe src; T_lab lab; int sol_len;
    if (json_vers_lab(json, &src, &lab, &sol_len)) { free(json); return 1; }
    free(json);

    long w = lab.w, n = lab.w * lab.h;
    stdout_masquer();
    bfs(&lab, src.depart, src.arrivee);
    stdout_restaurer();

    /* après bfs : visitee[arrivee]==1 ssi un chemin existe ; pred donne le chemin */
    if (!lab.cellules[src.arrivee].visitee) {
        fprintf(stderr, "Aucun chemin entre %d et %d\n", src.depart, src.arrivee);
        liberer_labyrinthe(&src, &lab);
        return 2;
    }

    int *chemin = malloc(n * sizeof(int));
    long len = 0;
    for (long c = src.arrivee; ; c = lab.cellules[c].pred) {
        chemin[len++] = (int)c;
        if (c == src.depart || len >= n) break;
    }
    for (long i = 0; i < len / 2; i++) { int t = chemin[i]; chemin[i] = chemin[len-1-i]; chemin[len-1-i] = t; }
    DBG("chemin de %ld cellules", len);
    if (debug_actif()) {
        fprintf(stderr, "[DEBUG] solution :");
        for (long i = 0; i < len; i++) fprintf(stderr, " %d", chemin[i]);
        fputc('\n', stderr);
    }
    (void)w;

    char *out = lab_vers_json(&lab, src.depart, src.arrivee, chemin, (int)len);
    int r = ecrire_texte(sortie, out);
    free(out); free(chemin);
    liberer_labyrinthe(&src, &lab);
    return r;
}
