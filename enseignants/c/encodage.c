#include "encodage.h"

void matrice_vers_labyrinthe(Labyrinthe *source, T_lab *lab) {
    lab->w = source->largeur;
    lab->h = source->hauteur;
    int i; 

    long n = lab->w * lab->h;

    lab->cellules = calloc(n, sizeof(T_cellule));
    if (lab->cellules == NULL) {
        fprintf(stderr,"erreur calloc");
        return;
    }

    for (long i = 0; i < n; i++) {
        long x = i % lab->w;
        long y = i / lab->w;

        lab->cellules[i].n = (y > 0) &&
            source->labyrinthe[i][i - lab->w];

        lab->cellules[i].e = (x < lab->w - 1) &&
            source->labyrinthe[i][i + 1];

        lab->cellules[i].s = (y < lab->h - 1) &&
            source->labyrinthe[i][i + lab->w];

        lab->cellules[i].o = (x > 0) &&
            source->labyrinthe[i][i - 1];

        lab->cellules[i].visitee = 0;
        lab->cellules[i].pred = -1;
    }

    for(i=0;i<lab->w * lab->h;i++) {
        lab->cellules[i].visitee = 0;
        lab->cellules[i].pred = i;  
    }
}


void lab_vers_map(T_lab *lab, int *map) {
    long n = lab->w * lab->h;

    for (long i = 0; i < n; i++) {
        map[i] = lab->cellules[i].n
               + 2 * lab->cellules[i].e
               + 4 * lab->cellules[i].s
               + 8 * lab->cellules[i].o;
    }
}

void afficher_map(T_lab *lab, int *map) {
    for (long y = 0; y < lab->h; y++) {
        for (long x = 0; x < lab->w; x++) {
            printf("%2d ", map[y * lab->w + x]);
        }
        printf("\n");
    }
}

void afficher_lab(T_lab * lab, char show_pred) {
    int l,c; 

    #ifdef DEBUG
    for(l=0;l<lab->h; l++) for(c=0;c<lab->w;c++) {
        printf("%d",lab->cellules[l*lab->w+c].n);
        printf("%d",lab->cellules[l*lab->w+c].e);
        printf("%d",lab->cellules[l*lab->w+c].s);
        printf("%d",lab->cellules[l*lab->w+c].o);
        printf("%d",lab->cellules[l*lab->w+c].visitee);
    }
    printf("\n");
    #endif 

    for(l=0;l<lab->h; l++) {
        for(c=0;c<lab->w;c++) { //murs du haut
            if (lab->cellules[l*lab->w+c].n == FERME) printf("+---"); 
            else printf("+   "); 
        }
        printf("+\n"); 
    
        for(c=0;c<lab->w;c++) { //murs de gauche (et donc de droite de la cellule de gauche)
            if (lab->cellules[l*lab->w+c].o == FERME) printf("|"); 
            else printf(" "); 
            
            if (show_pred) {
                printf("%3ld", lab->cellules[l*lab->w+c].pred);
            } else {
                if (lab->cellules[l*lab->w+c].visitee) printf(" v ");
                else printf("   ");
            }
        }
        printf("|\n"); 
    }
    for(c=0;c<lab->w;c++) printf("+---"); 
    printf("+\n"); 
}


T_lab * creer_lab_vide(long w, long h) {
    T_lab * pAux; 

    pAux = malloc(sizeof(T_lab));
    if (pAux == NULL) {
        perror("Echec allocation lab\n"); 
        exit(1);
    } 

    pAux->w = w; 
    pAux->h = h; 

    pAux->cellules = (T_cellule *) calloc(w * h, sizeof(T_cellule)); 
    if (pAux->cellules == NULL) {
        perror("Echec allocation des cellules\n"); 
        exit(1);
    }
    // memset(aux.cellules,1,w*h*5); 
    // // inutile : on considère que 0 c'est non visité / non ouvert 
    return pAux; 
}


void creer_mur(T_lab * lab, long l, long c, unsigned char direction) {
    // penser à ouvrir deux murs ! 
    printf2("On ouvre %d,%d ", l, c);
    switch(direction) {
        case N : 
            lab->cellules[l*lab->w+c].n = FERME;
            lab->cellules[(l-1)*lab->w+c].s = FERME;
            printf0("mur N\n");
        break;
        case E : 
            lab->cellules[l*lab->w+c].e = FERME;
            lab->cellules[l*lab->w+c+1].o = FERME;
            printf0("mur E\n");
        break;
        case S : 
            lab->cellules[l*lab->w+c].s = FERME;
            lab->cellules[(l+1)*lab->w+c].n = FERME;
            printf0("mur S\n");
        break;
        case O : 
            lab->cellules[l*lab->w+c].o = FERME;
            lab->cellules[l*lab->w+c-1].e = FERME;
            printf0("mur O\n");
        break;
    }
}

void casser_mur(T_lab * lab, long l, long c, unsigned char direction) {
    // penser à casser deux murs ! 
    printf2("On casse %d,%d ", l, c);
    switch(direction) {
        case N : 
            lab->cellules[l*lab->w+c].n = OUVERT;
            lab->cellules[(l-1)*lab->w+c].s = OUVERT;
            printf0("mur N\n");
        break;
        case E : 
            lab->cellules[l*lab->w+c].e = OUVERT;
            lab->cellules[l*lab->w+c+1].o = OUVERT;
            printf0("mur E\n");
        break;
        case S : 
            lab->cellules[l*lab->w+c].s = OUVERT;
            lab->cellules[(l+1)*lab->w+c].n = OUVERT;
            printf0("mur S\n");
        break;
        case O : 
            lab->cellules[l*lab->w+c].o = OUVERT;
            lab->cellules[l*lab->w+c-1].e = OUVERT;
            printf0("mur O\n");
        break;
    }
}
