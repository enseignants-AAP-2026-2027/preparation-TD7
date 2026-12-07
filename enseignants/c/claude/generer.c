/* generer : génère un labyrinthe au format JSON "FN".
   Usage : generer -l LARGEUR -h HAUTEUR [-t parfait|imparfait] [-d DEPART] [-a ARRIVEE] [-o FICHIER.json] */
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "generator.h"
#include "maze_io.h"

static void usage(const char *p) {
    fprintf(stderr,
        "Usage : %s -l LARGEUR -h HAUTEUR [-t parfait|imparfait] [-d DEPART] [-a ARRIVEE] [-o SORTIE.json]\n"
        "  -t parfait   : labyrinthe parfait (sans cycle, connexe)\n"
        "  -t imparfait : contient des cycles et n'est pas connexe (un chemin depart->arrivee existe)\n"
        "  sans -t      : labyrinthe quelconque (parfait)\n"
        "  DEBUG=1 dans l'environnement active le mode débogage (stderr)\n", p);
}

/* Nombre de cycles indépendants = passages - cellules + composantes */
static long nb_cycles(T_lab *lab, long *nb_comp) {
    long ouverts = 0, n = lab->w * lab->h;
    for (long i = 0; i < n; i++) {
        const T_cellule *c = &lab->cellules[i];
        ouverts += c->n + c->e + c->s + c->o;
    }
    ouverts /= 2;
    *nb_comp = composantes(lab);
    return ouverts - n + *nb_comp;
}

static int parse_int(const char *s, long *out) {
    char *fin;
    long v = strtol(s, &fin, 10);
    if (*s == '\0' || *fin != '\0') return 1;
    *out = v;
    return 0;
}

int main(int argc, char **argv) {
    long largeur = -1, hauteur = -1, depart = -1, arrivee = -1;
    const char *type = NULL, *sortie = NULL;
    int opt;

    while ((opt = getopt(argc, argv, "l:h:t:d:a:o:")) != -1) {
        switch (opt) {
            case 'l': if (parse_int(optarg, &largeur)) { usage(argv[0]); return 1; } break;
            case 'h': if (parse_int(optarg, &hauteur)) { usage(argv[0]); return 1; } break;
            case 'd': if (parse_int(optarg, &depart))  { usage(argv[0]); return 1; } break;
            case 'a': if (parse_int(optarg, &arrivee)) { usage(argv[0]); return 1; } break;
            case 't': type = optarg; break;
            case 'o': sortie = optarg; break;
            default: usage(argv[0]); return 1;
        }
    }
    if (largeur <= 0 || hauteur <= 0) {
        fprintf(stderr, "Erreur : -l et -h sont obligatoires et doivent être > 0\n");
        usage(argv[0]); return 1;
    }
    int imparfait = 0;
    if (type != NULL) {
        if (strcmp(type, "imparfait") == 0) imparfait = 1;
        else if (strcmp(type, "parfait") != 0) {
            fprintf(stderr, "Erreur : -t doit valoir parfait ou imparfait\n"); return 1;
        }
    }
    long n = largeur * hauteur;
    if (depart < 0) depart = 0;
    if (arrivee < 0) arrivee = n - 1;
    if (depart >= n || arrivee >= n) {
        fprintf(stderr, "Erreur : départ/arrivée hors du labyrinthe (0..%ld)\n", n - 1); return 1;
    }
    if (imparfait && (largeur < 2 || hauteur < 2 || n < 6)) {
        fprintf(stderr, "Erreur : un labyrinthe imparfait (cycles + non connexe) demande au moins 6 cellules (2x3)\n");
        return 1;
    }
    if (imparfait && depart == arrivee) {
        fprintf(stderr, "Erreur : départ et arrivée doivent différer pour un labyrinthe imparfait\n"); return 1;
    }

    srand((unsigned)time(NULL) ^ (unsigned)getpid());
    DBG("génération %ldx%ld type=%s depart=%ld arrivee=%ld", largeur, hauteur,
        imparfait ? "imparfait" : "parfait", depart, arrivee);

    T_lab *lab = NULL;
    int essais = 0, ok = 0;
    do {
        essais++;
        if (lab) { free(lab->cellules); free(lab); }
        lab = creer_lab_vide(largeur, hauteur);
        stdout_masquer();
        recursive_backtracking(lab, depart);
        stdout_restaurer();
        if (!imparfait) { ok = 1; break; }

        stdout_masquer();
        braided_maze(lab, 60, 0);          /* ajoute des cycles */
        bfs(lab, depart, arrivee);         /* marque le chemin à protéger */
        deconnexifier(lab, 15);            /* ferme des murs hors du chemin */
        stdout_restaurer();

        long comp;
        long cycles = nb_cycles(lab, &comp);
        DBG("essai %d : %ld composante(s), %ld cycle(s)", essais, comp, cycles);
        if (comp > 1 && cycles > 0) {
            /* vérifie que départ et arrivée restent reliés */
            bfs(lab, depart, arrivee);
            if (lab->cellules[arrivee].visitee) ok = 1;
        }
    } while (!ok && essais < 1000);

    if (!ok) {
        fprintf(stderr, "Erreur : impossible de générer un labyrinthe imparfait avec ces paramètres\n");
        return 1;
    }

    char *json = lab_vers_json(lab, (int)depart, (int)arrivee, NULL, -1);
    int r = ecrire_texte(sortie, json);
    DBG("écrit dans %s", sortie ? sortie : "stdout");
    free(json); free(lab->cellules); free(lab);
    return r;
}
