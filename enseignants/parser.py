#! /usr/bin/env python3

"""  Démonstration de la lecture d'un fichier JSON en python """

import sys
import json


"""
{
    "format": "FN",
    "largeur": 4,
    "hauteur": 5,
    "depart": 0,
    "arrivee": 19,
    "labyrinthe": [
        [0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0],
        [1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0],
        [0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0],
        [0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0],
        [0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0],
        [0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0],
        [0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0],
        [0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0],
        [0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0],
        [0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0],
        [0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0],
        [0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0],
        [0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0],
        [0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0],
        [0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0],
        [0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0],
        [0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0],
        [0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0],
        [0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1],
        [0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0]
    ],
    "solution": [0, 1, 2, 3, 7, 6, 5, 4, 8, 9, 10, 11, 15, 14, 13, 12, 16, 17, 18, 19]
}

"""



if __name__ == "__main__":

    if len(sys.argv) == 1:
        sys.stderr.write("Fournir le chemin du fichier json\n")
        sys.exit(1)

    
    chemin_json = sys.argv[1]
    with open(chemin_json, "r", encoding="utf-8") as fichier:
        objet = json.load(fichier)	

    largeur = int(objet["largeur"])
    hauteur = int(objet["hauteur"])
    depart = objet["depart"] # tester cas null
    arrivee = objet["arrivee"]
    matrice = objet["labyrinthe"]

    print("largeur :", largeur)
    print("hauteur :", hauteur)

    if depart is None : 
        print("depart inconnu")
    else :
        depart = int(depart)
        print("depart :", depart)   

    if arrivee is None : 
        print("arrivee inconnue")
    else :
        arrivee = int(arrivee)
        print("arrivee :", arrivee)   


    print("Nombre de cellules attendues :", largeur*hauteur)
    print("Taille de la matrice :", len(objet["labyrinthe"]))

    print("Passages ouverts :")
    for i,l2 in enumerate(matrice): 
        for j,v in enumerate(l2): 
            if (v==1) and (i<=j) : print(i,"<=>", j)

    print("Verification de la solution :")
    if "solution" not in objet or len(objet["solution"])==0 : 
        print("Solution non fournie")
    else : 
        solution = objet["solution"]
        last_sommet = solution[0]
        for i in range(1, len(solution)) : 
            if matrice[last_sommet][solution[i]] == 0: 
                print("chemin",last_sommet, solution[i], " impossible")
            else : 
                print("chemin",last_sommet, solution[i], " possible")
                last_sommet = solution[i]

