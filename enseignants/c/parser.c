
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>
#include "src/cJSON.h"
#include "encodage.h"

// NB : fichier produit avec l'aide de chat GPT - peut contenir des erreurs 

#define NB_SOURCE 6
#define NB_TUILES 16
#define RGBA 4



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
    Labyrinthe l;
    int map[20];

    if (argc != 2) {
        fprintf(stderr,"Fournir le fichier JSON à traiter\n"); 
        return 1;
    }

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

    
    lab_vers_map(&lab, map);
    afficher_map(&lab, map); 
   

    return 0;
}
