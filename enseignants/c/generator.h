#include <assert.h>
#include "encodage.h"

#ifndef GENERATOR_H
#define GENERATOR_H

#define STACK_THRESHOLD 1000
#define DEFAULT_W 10
#define DEFAULT_H 10

// tirage au sort des voisins possibles pour avoir un ordre aléatoire 
typedef unsigned char T_directions[4];

typedef struct {
    long * data; 
    long size; 
    long sp; 
} T_pile; 

typedef struct {
    long * data; 
    long size; 
    long debut; 
    long fin; 
} T_file; 

void enfiler(T_file * p, long v);
long defiler(T_file * p) ;
T_file * creer_file(long s) ;
T_pile * creer_pile(long s) ;
void empiler(T_pile * p, long v);
long depiler(T_pile * p);
void recursive_backtracking (T_lab * lab, long depart);
void braided_maze(T_lab * lab, unsigned char taux, unsigned char show_deadlocks);
void bfs(T_lab * lab, long depart, long arrivee) ;
void deconnexifier(T_lab * lab, unsigned char taux);
long composantes(T_lab * lab) ;
void compter_cycles(T_lab * lab) ;
long nb_cycles(T_lab *lab, long *nb_comp) ; 

#endif