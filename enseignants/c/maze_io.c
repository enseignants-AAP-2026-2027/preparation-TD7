#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include "maze_io.h"

int debug_actif(void) {
    const char *d = getenv("DEBUG");
    return d != NULL && strcmp(d, "1") == 0;
}

char *lire_tout(const char *chemin) {
    FILE *f = stdin;
    if (chemin != NULL && strcmp(chemin, "-") != 0) {
        f = fopen(chemin, "rb");
        if (f == NULL) { perror(chemin); return NULL; }
    }
    size_t cap = 4096, n = 0;
    char *buf = malloc(cap);
    if (buf == NULL) return NULL;
    size_t r;
    while ((r = fread(buf + n, 1, cap - n - 1, f)) > 0) {
        n += r;
        if (cap - n < 2) {
            cap *= 2;
            char *t = realloc(buf, cap);
            if (t == NULL) { free(buf); return NULL; }
            buf = t;
        }
    }
    buf[n] = '\0';
    if (f != stdin) fclose(f);
    return buf;
}

int ecrire_texte(const char *chemin, const char *texte) {
    FILE *f = stdout;
    if (chemin != NULL) {
        f = fopen(chemin, "wb");
        if (f == NULL) { perror(chemin); return 1; }
    }
    fputs(texte, f);
    fputc('\n', f);
    if (f != stdout) fclose(f); else fflush(stdout);
    return 0;
}

/* optionnel : si le champ est absent, *out vaut -1 (retourne 0) ; s'il est présent mais non numérique : erreur */
static int champ_entier_opt(const cJSON *racine, const char *nom, int *out) {
    const cJSON *e = cJSON_GetObjectItemCaseSensitive(racine, nom);
    *out = -1;
    if (e == NULL || cJSON_IsNull(e)) return 0;
    if (!cJSON_IsNumber(e)) {
        fprintf(stderr, "JSON invalide : champ \"%s\" non numérique\n", nom);
        return 1;
    }
    *out = e->valueint;
    return 0;
}

static int champ_entier(const cJSON *racine, const char *nom, int *out) {
    const cJSON *e = cJSON_GetObjectItemCaseSensitive(racine, nom);
    if (!cJSON_IsNumber(e)) {
        fprintf(stderr, "JSON invalide : champ \"%s\" manquant ou non numérique\n", nom);
        return 1;
    }
    *out = e->valueint;
    return 0;
}

int json_vers_lab(const char *json, Labyrinthe *src, T_lab *lab, int *solution_len) {
    memset(src, 0, sizeof *src);
    memset(lab, 0, sizeof *lab);
    *solution_len = -1;

    cJSON *racine = cJSON_Parse(json);
    if (racine == NULL) { fprintf(stderr, "JSON invalide (erreur de syntaxe)\n"); return 1; }

    if (champ_entier(racine, "largeur", &src->largeur) ||
        champ_entier(racine, "hauteur", &src->hauteur) ||
        champ_entier_opt(racine, "depart", &src->depart) ||
        champ_entier_opt(racine, "arrivee", &src->arrivee)) { cJSON_Delete(racine); return 1; }

    if (src->largeur <= 0 || src->hauteur <= 0) {
        fprintf(stderr, "Dimensions invalides\n"); cJSON_Delete(racine); return 1;
    }
    int n = src->largeur * src->hauteur;
    if (src->depart >= n || src->arrivee >= n) {
        fprintf(stderr, "Départ ou arrivée hors du labyrinthe\n"); cJSON_Delete(racine); return 1;
    }

    const cJSON *mat = cJSON_GetObjectItemCaseSensitive(racine, "labyrinthe");
    if (!cJSON_IsArray(mat) || cJSON_GetArraySize(mat) != n) {
        fprintf(stderr, "Matrice d'adjacence invalide (%d lignes attendues)\n", n);
        cJSON_Delete(racine); return 1;
    }
    src->labyrinthe = calloc(n, sizeof(int *));
    if (src->labyrinthe == NULL) { cJSON_Delete(racine); return 1; }
    for (int i = 0; i < n; i++) {
        const cJSON *ligne = cJSON_GetArrayItem(mat, i);
        if (!cJSON_IsArray(ligne) || cJSON_GetArraySize(ligne) != n) {
            fprintf(stderr, "Ligne %d de la matrice invalide\n", i);
            liberer_labyrinthe(src, lab); cJSON_Delete(racine); return 1;
        }
        src->labyrinthe[i] = malloc(n * sizeof(int));
        if (src->labyrinthe[i] == NULL) { liberer_labyrinthe(src, lab); cJSON_Delete(racine); return 1; }
        for (int j = 0; j < n; j++) {
            const cJSON *v = cJSON_GetArrayItem(ligne, j);
            src->labyrinthe[i][j] = cJSON_IsNumber(v) ? (v->valueint != 0) : 0;
        }
    }

    const cJSON *sol = cJSON_GetObjectItemCaseSensitive(racine, "solution");
    if (cJSON_IsArray(sol)) {
        int m = cJSON_GetArraySize(sol);
        src->solution = malloc((m > 0 ? m : 1) * sizeof(int));
        for (int i = 0; i < m; i++) {
            const cJSON *v = cJSON_GetArrayItem(sol, i);
            src->solution[i] = cJSON_IsNumber(v) ? v->valueint : -1;
        }
        *solution_len = m;
    }
    cJSON_Delete(racine);

    matrice_vers_labyrinthe(src, lab);
    if (lab->cellules == NULL) { liberer_labyrinthe(src, lab); return 1; }
    DBG("JSON lu : %dx%d, depart=%d, arrivee=%d, solution=%d cellules",
        src->largeur, src->hauteur, src->depart, src->arrivee, *solution_len);
    return 0;
}

char *lab_vers_json(const T_lab *lab, int depart, int arrivee, const int *solution, int solution_len) {
    long w = lab->w, n = lab->w * lab->h;
    cJSON *racine = cJSON_CreateObject();
    cJSON_AddStringToObject(racine, "format", "FN");
    cJSON_AddNumberToObject(racine, "largeur", (double)lab->w);
    cJSON_AddNumberToObject(racine, "hauteur", (double)lab->h);
    if (depart >= 0)  cJSON_AddNumberToObject(racine, "depart", depart);
    if (arrivee >= 0) cJSON_AddNumberToObject(racine, "arrivee", arrivee);

    cJSON *mat = cJSON_AddArrayToObject(racine, "labyrinthe");
    int *ligne = malloc(n * sizeof(int));
    for (long i = 0; i < n; i++) {
        memset(ligne, 0, n * sizeof(int));
        const T_cellule *c = &lab->cellules[i];
        if (c->n) ligne[i - w] = 1;
        if (c->e) ligne[i + 1] = 1;
        if (c->s) ligne[i + w] = 1;
        if (c->o) ligne[i - 1] = 1;
        cJSON_AddItemToArray(mat, cJSON_CreateIntArray(ligne, (int)n));
    }
    free(ligne);

    if (solution != NULL && solution_len >= 0)
        cJSON_AddItemToObject(racine, "solution", cJSON_CreateIntArray(solution, solution_len));

    char *txt = cJSON_Print(racine);
    cJSON_Delete(racine);
    return txt;
}

void liberer_labyrinthe(Labyrinthe *src, T_lab *lab) {
    if (src->labyrinthe != NULL) {
        long n = (long)src->largeur * src->hauteur;
        for (long i = 0; i < n; i++) free(src->labyrinthe[i]);
        free(src->labyrinthe);
        src->labyrinthe = NULL;
    }
    free(src->solution); src->solution = NULL;
    free(lab->cellules); lab->cellules = NULL;
}