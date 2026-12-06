#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef ENCODAGE_H
#define ENCODAGE_H

#define TRUE 1
#define FALSE 0 
#define OUVERT 1
#define FERME 0

// labyrinthe : tableau de cellules 
enum {N=0, E, S, O}; 

#define EXIST(w,h,l,c) ( ( (l<0)  || (l>(h-1)) || (c<0) || (c>w-1) ) ? 0 : 1)
#define VOISIN(w,l,c,dir) ((dir == N) ? (l-1)*w+c : ((dir == S) ? (l+1)*w+c : ((dir == E) ? l*w+c+1 : l*w+c-1))) 
#define MAX(a,b) ((a>=b) ? a : b)

#ifdef DEBUG 
    #define printf0(s) printf(s)
    #define printf1(s,a) printf(s,a)
    #define printf2(s,a,b) printf(s,a,b)
    #define printf3(s,a,b,c) printf(s,a,b,c)
#else 
    #define printf0(s) 
    #define printf1(s,a)  
    #define printf2(s,a,b)  
    #define printf3(s,a,b,c)  
#endif 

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

void matrice_vers_labyrinthe(Labyrinthe *source, T_lab *lab); 
void lab_vers_map(T_lab *lab, int *map); 
void afficher_lab(T_lab * lab, char show_pred); 
void afficher_map(T_lab *lab, int *map);
T_lab * creer_lab_vide(long w, long h);
void creer_mur(T_lab * lab, long l, long c, unsigned char direction) ;
void casser_mur(T_lab * lab, long l, long c, unsigned char direction);

#endif