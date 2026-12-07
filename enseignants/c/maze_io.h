#ifndef MAZE_IO_H
#define MAZE_IO_H

#include <stdio.h>
#include "encodage.h"
#include "src/cJSON.h"

/* Mode débogage : actif si la variable d'environnement DEBUG vaut "1". */
int debug_actif(void);
#define DBG(...) do { if (debug_actif()) { fprintf(stderr, "[DEBUG] " __VA_ARGS__); fputc('\n', stderr); } } while (0)

/* Lecture complète d'un fichier (NULL ou "-" => stdin). Retourne un buffer malloc'é. */
char *lire_tout(const char *chemin);

/* Écriture d'un texte dans un fichier (NULL => stdout). Retourne 0 si OK. */
int ecrire_texte(const char *chemin, const char *texte);

/* JSON (format FN) -> Labyrinthe + T_lab.
   solution_len vaut -1 s'il n'y a pas de champ "solution". Retourne 0 si OK. */
int json_vers_lab(const char *json, Labyrinthe *src, T_lab *lab, int *solution_len);

/* T_lab -> texte JSON (format FN). solution peut être NULL (champ omis). À libérer avec free(). */
char *lab_vers_json(const T_lab *lab, int depart, int arrivee, const int *solution, int solution_len);

/* Les fonctions de generator.c affichent parfois sur stdout : on masque stdout autour de leurs appels
   (vers stderr si DEBUG=1, sinon /dev/null) pour ne pas corrompre le JSON. */
void stdout_masquer(void);
void stdout_restaurer(void);

void liberer_labyrinthe(Labyrinthe *src, T_lab *lab);

#endif
