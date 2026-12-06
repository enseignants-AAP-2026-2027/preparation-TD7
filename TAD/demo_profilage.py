#! /usr/bin/env python3

"""  Démonstration du profilage d'un programme """

from listes_simplement_chainees import ListeChainee

def construire_liste(n):
    liste = ListeChainee()

    for i in range(n):
        liste.inserer_queue(i)

    for i in range(n):
        liste.inserer_tete(i)

    return liste


if __name__ == "__main__":
    L = construire_liste(10000)
    L.afficher()

