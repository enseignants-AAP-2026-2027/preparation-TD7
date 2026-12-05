#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>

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

#define STACK_THRESHOLD 1000
#define DEFAULT_W 10
#define DEFAULT_H 10
#define TRUE 1
#define FALSE 0 


// labyrinthe : tableau de cellules 
enum {N=0, E, S, O}; 

// #define EXIST(w,h,l,c) ( \
//     ( ( (l<0) && (printf("l inferieur 0\n")) ) \
//     || ( (l>(h-1)) && (printf("l superieur h-1\n")) ) \
//     || ( (c<0) && (printf("c inferieur 0\n")) ) \
//     || ( (c>w-1) && (printf("c superieur w-1\n")) ) \
//     ) ? 0 : 1)

#define EXIST(w,h,l,c) ( ( (l<0)  || (l>(h-1)) || (c<0) || (c>w-1) ) ? 0 : 1)
#define VOISIN(w,l,c,dir) ((dir == N) ? (l-1)*w+c : ((dir == S) ? (l+1)*w+c : ((dir == E) ? l*w+c+1 : l*w+c-1))) 
#define MAX(a,b) ((a>=b) ? a : b)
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
    long pred; 
} T_cellule; 

typedef struct {
    long w; 
    long h; 
    T_cellule * cellules; 
} T_lab; 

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

void enfiler(T_file * p, long v) {

    printf1("on enfile %d\n",v);
    if (p->fin == p->size) {
        p->data = realloc(p->data, (p->size + STACK_THRESHOLD) * sizeof(long)); 
        p->size = p->size + STACK_THRESHOLD; 
        if (p->data == NULL) {
            perror("Echec reallocation pile.data\n"); 
            exit(1);
        }
    }

    // on enfile en queue : ça ne déplace que la fin 
    p->data[p->fin++] = v; 
}

long defiler(T_file * p) {
    assert(p->debut != p->fin); 
    // on defile en tete
    p->debut++; 
    // il faudrait tout décaler mais c'est coûteux... 
    return p->data[p->debut-1]; 
}

T_file * creer_file(long s) {
    T_file * pAux;
    pAux = malloc(sizeof(T_file)); 
    if (pAux == NULL) {
        perror("Echec allocation file\n"); 
        exit(1);
    }
    pAux->size = s; 
    pAux->debut = 0; 
    pAux->fin = 0; 
    pAux->data = malloc(s * sizeof(long)); 
    if (pAux->data == NULL) {
        perror("Echec allocation file.data\n"); 
        exit(1);
    }

    return pAux; 
}

T_pile * creer_pile(long s) {
    T_pile * pAux;
    pAux = malloc(sizeof(T_pile)); 
    if (pAux == NULL) {
        perror("Echec allocation pile\n"); 
        exit(1);
    }
    pAux->size = s; 
    pAux->sp = 0; 
    pAux->data = malloc(s * sizeof(long)); 
    if (pAux->data == NULL) {
        perror("Echec allocation pile.data\n"); 
        exit(1);
    }

    return pAux; 
}

void empiler(T_pile * p, long v) {

    printf1("on empile %d\n",v);
    if (p->size == p->sp) {
        p->data = realloc(p->data, (p->size + STACK_THRESHOLD) * sizeof(long)); 
        p->size = p->size + STACK_THRESHOLD; 
        if (p->data == NULL) {
            perror("Echec reallocation pile.data\n"); 
            exit(1);
        }
    }

    p->data[p->sp++] = v; 
}

long depiler(T_pile * p) {
    assert(p->sp >0); 
    p->sp--; 
    return p->data[p->sp]; 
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



void recursive_backtracking (T_lab * lab, long depart) {
    // NB : lab existe en mémoire
    unsigned char i;
    long l, c, w, dir, flag_voisin_existe; 
    T_pile * p = creer_pile(STACK_THRESHOLD); 
    long cellule, cellule_voisine; 

    w = lab->w; 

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
    // afficher_lab(lab, FALSE);

    while(p->sp >0) {    
    
        // cellule = sommet de la pile
        // cellule est un entier qui donne accès à l et c 
        // l = cellule / lab->w
        // c = cellule % lab->w 
        cellule = p->data[p->sp-1]; 
        printf1("Sommet à traiter : %d\n", cellule);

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
            #ifdef DEBUG
            afficher_lab(lab, FALSE);
            #endif 
        } else {
            printf1("On depile %d\n",cellule);
            depiler(p);
        }
            



    }

}

void braided_maze(T_lab * lab, unsigned char taux, unsigned char show_deadlocks) {
    long i,j, l, c;
    long nb_passages ;
    T_cellule cellule; 
    long i_cellule;
    unsigned char flag_mur_ouvert, dir; 
    long nb_a_casser; 
    long nb_impasses; 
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

    for(i=0;i<lab->w * lab->h;i++) {
        cellule = lab->cellules[i]; 
        nb_passages = cellule.n + cellule.e + cellule.s + cellule.o; 
        if (nb_passages == 1) {
            empiler(pile_impasses,i);
            if (show_deadlocks) lab->cellules[i].visitee = 1; 
        } else {
            if (show_deadlocks) lab->cellules[i].visitee = 0;
        }
    }

    afficher_lab(lab, FALSE);

    nb_impasses = pile_impasses->sp; 
    printf1("%d impasses\n", nb_impasses);

    nb_a_casser = MAX(1,(nb_impasses * taux) /100); 
    printf2("objectif : casser %lf murs, ici %d\n", (float) (nb_impasses * taux) /100, nb_a_casser);

    // nb : on laisse les murs dans la pile
    // pour éviter de les faire sortir en réorganisant ? 
    // on échange entre l'impasse choisie et le dernier, puis on depile
    
    while(nb_a_casser >0) {
        for(j=0;j<pile_impasses->sp && (nb_a_casser >0);j++) {
            i_cellule = pile_impasses->data[j];
            if (rand()%2) {
                // on ouvre l'un des murs au hasard vers un voisin qui existe 
                printf1("On cherche à ouvrir %d \n", i_cellule); 

                dir = rand()%24; 
                flag_mur_ouvert = 0; 
                i=0; 
                while ((i<4) && (!flag_mur_ouvert))
                {
                    l = i_cellule / lab->w; 
                    c = i_cellule % lab->w ; 
                    printf3("Cellule %d,%d : direction %d\n", l,c,tab_directions[dir][i]);
                    // On teste la direction voisins[i] (N,E,S,O)

                    switch(tab_directions[dir][i]) {
                        case N : 
                            
                            if ( EXIST(lab->w,lab->h,l-1,c) && (lab->cellules[i_cellule].n == FERME) ) {
                                flag_mur_ouvert = 1; 
                                casser_mur(lab, i_cellule / lab->w, i_cellule % lab->w, N);
                                pile_impasses->data[j] = pile_impasses->data[pile_impasses->sp-1]; 
                                pile_impasses->data[pile_impasses->sp-1] = i_cellule; 
                                depiler(pile_impasses);
                                nb_a_casser--;  
                            }
                            
                        break;
                        case E : 
                            if (EXIST(lab->w,lab->h,l,c+1) && (lab->cellules[i_cellule].e == FERME)) {
                                flag_mur_ouvert = 1; 
                                casser_mur(lab, i_cellule / lab->w, i_cellule % lab->w, E);
                                pile_impasses->data[j] = pile_impasses->data[pile_impasses->sp-1]; 
                                pile_impasses->data[pile_impasses->sp-1] = i_cellule; 
                                depiler(pile_impasses); 
                                nb_a_casser--; 
                            }
                            
                        break;
                        case S : 
                            if (EXIST(lab->w,lab->h,l+1,c) && (lab->cellules[i_cellule].s == FERME)) {
                                flag_mur_ouvert = 1; 
                                casser_mur(lab, i_cellule / lab->w, i_cellule % lab->w, S); 
                                pile_impasses->data[j] = pile_impasses->data[pile_impasses->sp-1]; 
                                pile_impasses->data[pile_impasses->sp-1] = i_cellule; 
                                depiler(pile_impasses);
                                nb_a_casser--;
                            }
                            
                        break;
                        case O : 
                            if (EXIST(lab->w,lab->h,l,c-1) && (lab->cellules[i_cellule].o == FERME)) {
                                flag_mur_ouvert = 1; 
                                casser_mur(lab, i_cellule / lab->w, i_cellule % lab->w, O); 
                                pile_impasses->data[j] = pile_impasses->data[pile_impasses->sp-1]; 
                                pile_impasses->data[pile_impasses->sp-1] = i_cellule; 
                                depiler(pile_impasses);
                                nb_a_casser--; 
                            }
                            
                        break;
                    } // fin switch 

                    i++;
                }

            }
        }
    }

}

void bfs(T_lab * lab, long depart, long arrivee) {
    long w,l,c;
    long i;  
    long i_cellule, i_voisin, longueur_plus_court_chemin;
    T_cellule cellule; 
    T_file * f = creer_file(STACK_THRESHOLD);

    /*
    BFS(labyrinthe, depart, arrivee)

        Initialiser toutes les cellules comme non visitées
        Créer une file vide
        Créer un tableau parent

        Marquer depart comme visitée
        Enfiler depart

        TANT QUE la file n'est pas vide :

            cellule = défiler

            SI cellule = arrivee :
                ARRÊTER

            POUR chaque direction (N, E, S, O) :

                SI le passage dans cette direction est ouvert :

                    voisin = cellule voisine

                    SI voisin n'est pas visité :

                        Marquer voisin comme visité
                        parent[voisin] = cellule
                        Enfiler voisin

                    FIN SI

                FIN SI

            FIN POUR

        FIN TANT QUE

        SI arrivee n'est pas visitée :
            RETOURNER "Aucun chemin"

        SINON :
            chemin = liste vide
            cellule = arrivee

            TANT QUE cellule != depart :
                Ajouter cellule au chemin
                cellule = parent[cellule]

            Ajouter depart au chemin
            Inverser le chemin

            RETOURNER chemin

    FIN
    */

    w = lab->w; 

    for(i=0;i<lab->w * lab->h;i++) {
        lab->cellules[i].visitee = 0;         
    }

    lab->cellules[depart].visitee = 1;  
    enfiler(f,depart);

    while(f->debut != f->fin) {
        i_cellule = defiler(f);
        cellule = lab->cellules[i_cellule];

        l = i_cellule / lab->w; 
        c = i_cellule % lab->w ; 

        if(i_cellule == arrivee) {
            // TODO 
            break;
        }

        for(i=0;i<4;i++) {            
            switch(i) {
                case N : 
                    if(cellule.n == OUVERT) {
                        i_voisin = VOISIN(w,l,c,N);
                        if(! lab->cellules[i_voisin].visitee) {
                            lab->cellules[i_voisin].visitee = 1; 
                            lab->cellules[i_voisin].pred = i_cellule; 
                            enfiler(f,i_voisin);
                        }
                    }
                break;
                case E : 
                    if(cellule.e == OUVERT) {
                        i_voisin = VOISIN(w,l,c,E);
                        if(! lab->cellules[i_voisin].visitee) {
                            lab->cellules[i_voisin].visitee = 1; 
                            lab->cellules[i_voisin].pred = i_cellule; 
                            enfiler(f,i_voisin);
                        }
                    }

                break;
                case S : 
                    if(cellule.s == OUVERT) {
                        i_voisin = VOISIN(w,l,c,S);
                        if(! lab->cellules[i_voisin].visitee) {
                            lab->cellules[i_voisin].visitee = 1; 
                            lab->cellules[i_voisin].pred = i_cellule; 
                            enfiler(f,i_voisin);
                        }
                    }
                break;
                case O : 
                    if(cellule.o == OUVERT) {
                        i_voisin = VOISIN(w,l,c,O);
                        if(! lab->cellules[i_voisin].visitee) {
                            lab->cellules[i_voisin].visitee = 1; 
                            lab->cellules[i_voisin].pred = i_cellule; 
                            enfiler(f,i_voisin);
                        }
                    }
                break;
            } // fin switch 
        }

    }

    if (lab->cellules[arrivee].visitee ==0) {
        printf0("pas de chemin vers l'arrivee\n");
    } else {
        for(i=0;i<lab->w * lab->h;i++) {
            lab->cellules[i].visitee = 0;         
        }
        i_cellule = arrivee;
        longueur_plus_court_chemin = 0; 
        while(i_cellule != depart) {
            lab->cellules[i_cellule].visitee = 1; 
            i_cellule = lab->cellules[i_cellule].pred;
            longueur_plus_court_chemin++;
        }
        lab->cellules[i_cellule].visitee = 1;
        longueur_plus_court_chemin++;
        printf1("longueur_plus_court_chemin : %d\n", longueur_plus_court_chemin);
    }
}

void deconnexifier(T_lab * lab, unsigned char taux) {
    // rend le labyrinthe non connexe, tout en sauvegardant le chemin prédéterminé (cellules marquées 'visitee')
    // le taux est exprimé en nombre de cellules dans lesquelles on doit refermer un mur 
    long i,j,i_cellule,nb_murs = 0, nb_cellules_avec_murs=0, nb_a_refermer; 
    unsigned char flag_mur_ferme, dir; 
    T_cellule cellule; 
    T_pile * pile_cellules_avec_murs = creer_pile(STACK_THRESHOLD);

    for(i=0;i<lab->w * lab->h;i++) {
        cellule = lab->cellules[i]; 
        nb_murs = 4-(cellule.n + cellule.e + cellule.s + cellule.o); 
        if ( (nb_murs > 1) && (lab->cellules[i].visitee == 0) ) {
            nb_cellules_avec_murs ++; 
            empiler(pile_cellules_avec_murs,i);
        }    
    }
    
    nb_a_refermer = MAX(1,(nb_cellules_avec_murs * taux) /100); 
    printf2("objectif : casser %lf murs, ici %d\n", (float) (nb_cellules_avec_murs * taux) /100, nb_a_refermer);

    while (nb_a_refermer>0) {
        for(j=0;j<pile_cellules_avec_murs->sp && (nb_a_refermer >0);j++) {
            i_cellule = pile_cellules_avec_murs->data[j];
            if (rand()%2) {
                // on referme l'un des murs au hasard 
                printf1("On cherche à ouvrir %d \n", i_cellule); 

                dir = rand()%24; 
                flag_mur_ferme = 0; 
                i=0; 
                while ((i<4) && (!flag_mur_ferme))
                {

                    printf3("Cellule %d,%d : direction %d\n", l,c,tab_directions[dir][i]);
                    // On teste la direction voisins[i] (N,E,S,O)
                    // Si la cellule n'appartient pas au chemin à protéger, même si elle est voisine, 
                    // Ce n'est pas grave de casser un mur menant à une cellule à protéger
                    // Car si c'était un passage utilisé, la cellule ferait aussi partie du chemin à protéger !
                    switch(tab_directions[dir][i]) {
                        case N : 
                            
                            if (lab->cellules[i_cellule].n == OUVERT) {
                                flag_mur_ferme = 1; 
                                creer_mur(lab, i_cellule / lab->w, i_cellule % lab->w, N);
                                pile_cellules_avec_murs->data[j] = pile_cellules_avec_murs->data[pile_cellules_avec_murs->sp-1]; 
                                pile_cellules_avec_murs->data[pile_cellules_avec_murs->sp-1] = i_cellule; 
                                depiler(pile_cellules_avec_murs);
                                nb_a_refermer--;  
                            }
                            
                        break;
                        case E : 
                            if (lab->cellules[i_cellule].e == OUVERT) {
                                flag_mur_ferme = 1; 
                                creer_mur(lab, i_cellule / lab->w, i_cellule % lab->w, E);
                                pile_cellules_avec_murs->data[j] = pile_cellules_avec_murs->data[pile_cellules_avec_murs->sp-1]; 
                                pile_cellules_avec_murs->data[pile_cellules_avec_murs->sp-1] = i_cellule; 
                                depiler(pile_cellules_avec_murs); 
                                nb_a_refermer--; 
                            }
                            
                        break;
                        case S : 
                            if (lab->cellules[i_cellule].s == OUVERT) {
                                flag_mur_ferme = 1; 
                                creer_mur(lab, i_cellule / lab->w, i_cellule % lab->w, S); 
                                pile_cellules_avec_murs->data[j] = pile_cellules_avec_murs->data[pile_cellules_avec_murs->sp-1]; 
                                pile_cellules_avec_murs->data[pile_cellules_avec_murs->sp-1] = i_cellule; 
                                depiler(pile_cellules_avec_murs);
                                nb_a_refermer--;
                            }
                            
                        break;
                        case O : 
                            if (lab->cellules[i_cellule].o == OUVERT) {
                                flag_mur_ferme = 1; 
                                creer_mur(lab, i_cellule / lab->w, i_cellule % lab->w, O); 
                                pile_cellules_avec_murs->data[j] = pile_cellules_avec_murs->data[pile_cellules_avec_murs->sp-1]; 
                                pile_cellules_avec_murs->data[pile_cellules_avec_murs->sp-1] = i_cellule; 
                                depiler(pile_cellules_avec_murs);
                                nb_a_refermer--; 
                            }
                            
                        break;
                    } // fin switch 

                    i++;
                }

            }
        }
    }    
    
} 
     
long composantes(T_lab * lab) {
    long i,w, i_cellule,i_voisin, l,c;
    long nb_composantes=0; 
    T_pile * p  = creer_pile(STACK_THRESHOLD);
    w = lab->w;

    /*
    DFS_Composantes(labyrinthe):

    initialiser composante de toutes les cellules à 0
    nb_composantes ← 0

    POUR chaque cellule c du labyrinthe:

        SI composante[c] = 0 ALORS:

            nb_composantes ← nb_composantes + 1

            créer une pile vide
            composante[c] ← nb_composantes
            empiler(c)

            TANT QUE la pile n'est pas vide:

                courant ← dépiler()

                POUR chaque voisin v de courant (Nord, Est, Sud, Ouest):

                    SI v existe
                    ET le passage entre courant et v est ouvert
                    ET composante[v] = 0 ALORS:

                        composante[v] ← nb_composantes
                        empiler(v)

    retourner nb_composantes et composante
    */ 

    for(i=0;i<lab->w * lab->h;i++) {
        lab->cellules[i].visitee = 0;
        lab->cellules[i].pred = 0;  
        // visitee permet de connaitre la composante,  
        // pred de connaitre les cellules visitees
    }

    for(i=0;i<lab->w * lab->h;i++) {
        if(lab->cellules[i].pred == 0) {
            nb_composantes++;             
            lab->cellules[i].pred = nb_composantes; 
            empiler(p,i); 
            while(p->sp >0) {
                i_cellule = depiler(p);
                l = i_cellule / lab->w; 
                c = i_cellule % lab->w ; 
                i_voisin = (l-1)*w+c; // n 
                if (        (lab->cellules[i_cellule].n==OUVERT) 
                        &&  (lab->cellules[i_voisin].pred==0) ) {
                    lab->cellules[i_voisin].pred = nb_composantes; 
                    empiler(p,i_voisin);             
                }
                i_voisin = (l)*w+c+1; // e 
                if (        (lab->cellules[i_cellule].e==OUVERT) 
                        &&  (lab->cellules[i_voisin].pred==0) ) {
                    lab->cellules[i_voisin].pred = nb_composantes; 
                    empiler(p,i_voisin);             
                }
                i_voisin = (l+1)*w+c; // s 
                if (        (lab->cellules[i_cellule].s==OUVERT) 
                        &&  (lab->cellules[i_voisin].pred==0) ) {
                    lab->cellules[i_voisin].pred = nb_composantes; 
                    empiler(p,i_voisin);             
                }
                i_voisin = (l)*w+c-1; // o 
                if (        (lab->cellules[i_cellule].o==OUVERT) 
                        &&  (lab->cellules[i_voisin].pred==0) ) {
                    lab->cellules[i_voisin].pred = nb_composantes; 
                    empiler(p,i_voisin);             
                }                
            }
        }  
    }

    return nb_composantes; 
      
}


void compter_cycles(T_lab * lab) {
    // On veut vérifier s'il y a bien des cycles et des composantes connexes distinctes
    // On a la relation nb cycles = ouverts - nb cellules + composantes
    long murs_ouverts =0, murs_fermes=0, nb_composantes ; 
    T_cellule cellule; 
    long i; 

    for(i=0;i<lab->w * lab->h;i++) {
        cellule = lab->cellules[i];
        murs_ouverts += cellule.n + cellule.e + cellule.s + cellule.o;   
        murs_fermes +=  4 -  (cellule.n + cellule.e + cellule.s + cellule.o);
    }
    
    nb_composantes = composantes(lab); 

    murs_ouverts /=2; 
    printf("murs ouverts : %ld\n", murs_ouverts); 
    printf("murs fermes : %ld\n", murs_fermes-2*(lab->w + lab->h)); // TODO : mauvais calcul 
    printf("nb composantes : %ld\n",nb_composantes );
    printf("nb cycles : %ld\n",murs_ouverts-lab->w * lab->h+nb_composantes);
}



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
// TODO : libérer la mémoire des éléments alloués 