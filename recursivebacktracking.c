#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>

#define STACK_THRESHOLD 1000

// labyrinthe : tableau de cellules 
enum {N=0, E, S, O}; 

#define EXIST(w,h,l,c) (((l<0) || (l>(h-1)) || (c<0) || (c>w-1)) ? 0 : 1)
#define VOISIN(w,l,c,dir) ((dir == N) ? (l-1)*w+c : ((dir == S) ? (l+1)*w+c : ((dir == E) ? l*w+c+1 : l*w+c-1))) 

#define OUVERT 1
#define FERME 0



// tirage au sort des voisins possibles pour avoir un ordre aléatoire 
typedef unsigned char T_directions[4];
T_directions tab_directions[] = {
    {N,E,S,O},
    {N,E,O,S},
    {N,S,E,O},
    {N,S,O,E},
    {N,O,E,S},
    {N,O,S,E},
    {E,S,O,N},
    {E,S,N,O},
    {E,O,S,N},
    {E,O,N,S},
    {E,N,O,S},
    {E,N,S,O},
    {S,O,E,N},
    {S,O,N,E},
    {S,E,O,N},
    {S,E,N,O},
    {S,N,E,O},
    {S,N,O,E},
    {O,E,S,N},
    {O,E,N,S},
    {O,S,E,N},
    {O,S,N,E},
    {O,N,E,S},
    {O,N,S,E}
};

typedef struct {
    unsigned char n; 
    unsigned char e; 
    unsigned char s; 
    unsigned char o; 
    unsigned char visitee; 
} T_cellule; 

typedef struct {
    unsigned int w; 
    unsigned int h; 
    T_cellule * cellules; 
} T_lab; 

typedef struct {
    unsigned int * data; 
    unsigned int size; 
    unsigned int sp; 
} T_pile; 

T_pile * creer_pile(unsigned int s) {
    T_pile * pAux;
    pAux = malloc(sizeof(T_pile)); 
    if (pAux == NULL) {
        perror("Echec allocation pile\n"); 
        exit(1);
    }
    pAux->size = s; 
    pAux->sp = 0; 
    pAux->data = malloc(s * sizeof(unsigned int)); 
    if (pAux->data == NULL) {
        perror("Echec allocation pile.data\n"); 
        exit(1);
    }

    return pAux; 
}

void empiler(T_pile * p, unsigned int v) {

    // printf("on empile %d\n",v);
    if (p->size == p->sp) {
        p->data = realloc(p->data, (p->size + STACK_THRESHOLD) * sizeof(unsigned int)); 
        if (p->data == NULL) {
            perror("Echec reallocation pile.data\n"); 
            exit(1);
        }
    }

    p->data[p->sp++] = v; 
}

unsigned int depiler(T_pile * p) {
    assert(p->sp >0); 
    p->sp--; 
    return p->data[p->sp]; 
}

T_lab create_lab_vide(unsigned int w, unsigned int h) {
    T_lab aux = {0}; 
    aux.w = w; 
    aux.h = h; 
    aux.cellules = (T_cellule *) calloc(w * h, sizeof(T_cellule)); 
    if (aux.cellules == NULL) {
        perror("Echec allocation des cellules\n"); 
        exit(1);
    }
    // memset(aux.cellules,1,w*h*5); // inutile : on considère que 0 c'est non visite / non ouvert 
    return aux; 
}


void afficher_lab(T_lab lab) {
    int l,c; 

    /*
    for(l=0;l<lab.h; l++) for(c=0;c<lab.w;c++) {
        printf("%d",lab.cellules[l*lab.w+c].n);
        printf("%d",lab.cellules[l*lab.w+c].e);
        printf("%d",lab.cellules[l*lab.w+c].s);
        printf("%d",lab.cellules[l*lab.w+c].o);
        printf("%d",lab.cellules[l*lab.w+c].visitee);
    }
    printf("\n");*/

    for(l=0;l<lab.h; l++) {
        for(c=0;c<lab.w;c++) { //murs du haut
            if (lab.cellules[l*lab.w+c].n == FERME) printf("+---"); 
            else printf("+   "); 
        }
        printf("+\n"); 
    
        for(c=0;c<lab.w;c++) { //murs de gauche (et donc de droite de la cellule de gauche)
            if (lab.cellules[l*lab.w+c].o == FERME) printf("|"); 
            else printf(" "); 
            if (lab.cellules[l*lab.w+c].visitee) printf(" v ");
            else printf("   ");
        }
        printf("|\n"); 
    }
    for(c=0;c<lab.w;c++) printf("+---"); 
    printf("+\n"); 
}

void casser_mur(T_lab * lab, unsigned int l, unsigned int c, unsigned char direction) {
    // penser à casser deux murs ! 
    switch(direction) {
        case N : 
            lab->cellules[l*lab->w+c].n = OUVERT;
            lab->cellules[(l-1)*lab->w+c].s = OUVERT;
            
        break;
        case E : 
            lab->cellules[l*lab->w+c].e = OUVERT;
            lab->cellules[l*lab->w+c+1].o = OUVERT;
            
        break;
        case S : 
            lab->cellules[l*lab->w+c].s = OUVERT;
            lab->cellules[(l+1)*lab->w+c].n = OUVERT;
        break;
        case O : 
            lab->cellules[l*lab->w+c].o = OUVERT;
            lab->cellules[l*lab->w+c-1].e = OUVERT;
        break;
    }
}



void recursive_backtracking (T_lab * lab, unsigned int depart) {
    // NB : lab existe en mémoire
    unsigned char i;
    unsigned int l, c, w, h, dir, flag_voisin_existe; 
    T_pile * p = creer_pile(STACK_THRESHOLD); 
    unsigned int cellule, cellule_voisine; 

    w = lab->w; 
    h = lab->h; 

    /*
    Empiler la cellule de départ
    marquer la cellule de départ comme visitée

    TANT QUE la pile n'est pas vide :

        cellule = sommet de la pile

        SI un voisin non visité existe :
            choisir un voisin
            ouvrir le passage
            marquer le voisin comme visité
            empiler le voisin

        SINON :
            dépiler la cellule

    FIN TANT QUE
    */

    empiler(p,depart); 
    lab->cellules[depart].visitee = 1;
    // afficher_lab(*lab);

    while(p->sp >0) {    
    
        // cellule = sommet de la pile
        // cellule est un entier qui donne accès à l et c 
        // l = cellule / lab->w
        // c = cellule % lab->w 
        cellule = p->data[p->sp-1]; 
        // printf("Sommet à traiter : %d\n", cellule);

        dir = rand()%24; 
        flag_voisin_existe = 0; 
        i=0; 
        while ((i<4) && (!flag_voisin_existe))
        {
            l = cellule / lab->w; 
            c = cellule % lab->w ; 
            // printf("Cellule %d,%d : direction %d\n", l,c,tab_directions[dir][i]);
            cellule_voisine = VOISIN(w,l,c,tab_directions[dir][i]); 
            // On teste la direction voisins[i] (N,E,S,O)

            switch(tab_directions[dir][i]) {
                case N : 
                    
                    if ( (EXIST(lab->w,lab->h,l-1,c)) && (! lab->cellules[cellule_voisine].visitee) ) {
                        flag_voisin_existe = 1; 
                        casser_mur(lab, cellule / lab->w, cellule % lab->w, N); 
                        lab->cellules[cellule_voisine].visitee = 1;
                        empiler(p,cellule_voisine);
                    }
                    
                break;
                case E : 
                    if ( (EXIST(lab->w,lab->h,l,c+1)) && (! lab->cellules[cellule_voisine].visitee) ) {
                        flag_voisin_existe = 1; 
                        casser_mur(lab, cellule / lab->w, cellule % lab->w, E); 
                        lab->cellules[cellule_voisine].visitee = 1;
                        empiler(p,cellule_voisine);
                    }
                    
                break;
                case S : 
                    if ( (EXIST(lab->w,lab->h,l+1,c)) && (! lab->cellules[cellule_voisine].visitee) ) {
                        flag_voisin_existe = 1; 
                        casser_mur(lab, cellule / lab->w, cellule % lab->w, S); 
                        lab->cellules[cellule_voisine].visitee = 1;
                        empiler(p,cellule_voisine);
                    }
                    
                break;
                case O : 
                    if ( (EXIST(lab->w,lab->h,l,c-1)) && (! lab->cellules[cellule_voisine].visitee) ) {
                        flag_voisin_existe = 1; 
                        casser_mur(lab, cellule / lab->w, cellule % lab->w, O); 
                        lab->cellules[cellule_voisine].visitee = 1;
                        empiler(p,cellule_voisine);
                    }
                    
                break;
            } // fin switch 

            i++;
        }

        if (flag_voisin_existe) {
            // afficher_lab(*lab);
        } else {
            // printf("On depile %d\n",cellule);
            depiler(p);
        }
            



    }

}

void braided_maze(T_lab * lab, unsigned char taux) {
    unsigned int i, l, c, w, h;
    unsigned int nb_passages ;
    T_cellule cellule; 
    unsigned int i_cellule;
    unsigned char flag_mur_ouvert, dir; 
    T_pile * pile_impasses = creer_pile(STACK_THRESHOLD); 

    /*
    BRAIDED_MAZE(labyrinthe, taux)

        // Repérer les impasses initiales
        impasses = liste vide

        POUR chaque cellule du labyrinthe :

            SI la cellule possède exactement un passage ouvert :
                ajouter la cellule à impasses

        FIN POUR

        // Ajouter des passages supplémentaires
        POUR chaque cellule dans impasses :

            Tirer un nombre aléatoire entre 0 et 100

            SI ce nombre est inférieur au taux :

                directions = directions possibles vers les cellules voisines

                Mélanger aléatoirement les directions

                POUR chaque direction :

                    SI le voisin existe ET que le mur entre les deux cellules est fermé :

                        Ouvrir le mur de la cellule
                        Ouvrir le mur opposé du voisin

                        QUITTER LA BOUCLE

                    FIN SI

                FIN POUR

            FIN SI

        FIN POUR

    FIN
    */

    w = lab->w; 
    h = lab->h; 

    for(i=0;i<lab->w * lab->h;i++) {
        cellule = lab->cellules[i]; 
        nb_passages = cellule.n + cellule.e + cellule.s + cellule.o; 
        if (nb_passages == 1) {
            empiler(pile_impasses,i);
            lab->cellules[i].visitee = 1; 
        } else {
            lab->cellules[i].visitee = 0;
        }
    }

    printf("%d impasses\n", pile_impasses->sp);
    while(pile_impasses->sp > 0) {
        i_cellule = depiler(pile_impasses);
        if (rand()%100 < taux) {
            // on ouvre l'un des murs au hasard vers un voisin qui existe 
            
            dir = rand()%24; 
            flag_mur_ouvert = 0; 
            i=0; 
            while ((i<4) && (!flag_mur_ouvert))
            {
                l = i_cellule / lab->w; 
                c = i_cellule % lab->w ; 
                // printf("Cellule %d,%d : direction %d\n", l,c,tab_directions[dir][i]);
                // On teste la direction voisins[i] (N,E,S,O)

                switch(tab_directions[dir][i]) {
                    case N : 
                        
                        if ( EXIST(lab->w,lab->h,l-1,c) && (lab->cellules[i_cellule].n == FERME) ) {
                            flag_mur_ouvert = 1; 
                            casser_mur(lab, i_cellule / lab->w, i_cellule % lab->w, N); 
                        }
                        
                    break;
                    case E : 
                        if (EXIST(lab->w,lab->h,l,c+1) && (lab->cellules[i_cellule].e == FERME)) {
                            flag_mur_ouvert = 1; 
                            casser_mur(lab, i_cellule / lab->w, i_cellule % lab->w, E); 
                        }
                        
                    break;
                    case S : 
                        if (EXIST(lab->w,lab->h,l+1,c) && (lab->cellules[i_cellule].s == FERME)) {
                            flag_mur_ouvert = 1; 
                            casser_mur(lab, i_cellule / lab->w, i_cellule % lab->w, S); 
                        }
                        
                    break;
                    case O : 
                        if (EXIST(lab->w,lab->h,l,c-1) && (lab->cellules[i_cellule].o == FERME)) {
                            flag_mur_ouvert = 1; 
                            casser_mur(lab, i_cellule / lab->w, i_cellule % lab->w, O); 
                        }
                        
                    break;
                } // fin switch 

                i++;
            }

        }
    }

}




int main(char argc, char * argv[]) {

    srand((unsigned int)time(NULL));
    T_lab lab = create_lab_vide(5,5);
    //casser_mur(&l,1,2,S);
    //casser_mur(&l,0,1,E);

    recursive_backtracking (&lab, 0); 
    afficher_lab(lab);

    braided_maze(&lab,0); 
    afficher_lab(lab);

    braided_maze(&lab,100); 
    afficher_lab(lab);

}