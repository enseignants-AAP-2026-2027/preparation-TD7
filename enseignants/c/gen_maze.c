#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>
#include "encodage.h"
#include "generator.h"

int main(int argc, char * argv[]) {
    long w=DEFAULT_W,h=DEFAULT_H; 
    int depart; 
    int arrivee; 

    if (argc>2) {
        w = atoi(argv[1]); 
        h = atoi(argv[2]); 
    }

    if (w<3 || h<3) {
        fprintf(stderr,"Un labyrinthe doit avoir au moins 3 cases de côté\n");
        return 1; 
    }

    depart = 0; 
    arrivee = w*h-1; 

    srand((long)time(NULL));
    T_lab * lab = creer_lab_vide(w,h);
    //casser_mur(&l,1,2,S);
    //casser_mur(&l,0,1,E);

    compter_cycles(lab);
    afficher_lab(lab, TRUE);

    recursive_backtracking (lab, 0);
    printf("lab parfait\n");
    afficher_lab(lab, FALSE);
    compter_cycles(lab);
    afficher_lab(lab, TRUE);

    compter_cycles(lab);

    braided_maze(lab,50, TRUE); 
    printf("lab imparfait\n");
    afficher_lab(lab, FALSE);
    compter_cycles(lab);
    afficher_lab(lab, TRUE);

    bfs(lab, depart, arrivee);
    printf("chemin %d -> %d\n", depart, arrivee);
    afficher_lab(lab, FALSE);
    
    deconnexifier(lab, 15);
    printf("lab imparfait\n");
    afficher_lab(lab, FALSE);

    compter_cycles(lab);
    afficher_lab(lab, TRUE);

}

// TODO : produire README avec questions portant sur les fixtures
