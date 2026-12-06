#! /usr/bin/env python3

"""  Démonstration de la production d'images de labyrinthes à partir de tuiles avec PIL """

import sys
from pathlib import Path
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from PIL import Image
import subprocess


def write_plot(fichier,  titre): 
    # produit une courbe à partir des données du graphique en mémoire, 
    # stockée dans le fichier indiqué par l'argument filename

    plt.title(titre)
    # fichier = Path(__file__).with_name(filename)
    plt.savefig(fichier, dpi=200, bbox_inches="tight")
    print(f"Graphique enregistré dans : {fichier}")
    plt.close()

def figure_tuiles (chemin_tuiles, taille_tuile, chemin_fichier):
    # Charger la banque de tuiles
    tileset = Image.open(chemin_tuiles)
    tuile4 = tileset.crop((0, 0, taille_tuile, taille_tuile))
    tuile3BGH = tileset.crop((taille_tuile, 0, 2*taille_tuile, taille_tuile))
    tuile2BG = tileset.crop((2*taille_tuile, 0, 3*taille_tuile, taille_tuile))
    tuile2HB = tileset.crop((3*taille_tuile, 0, 4*taille_tuile, taille_tuile))
    tuile1B = tileset.crop((4*taille_tuile, 0, 5*taille_tuile, taille_tuile))
    tuile0 = tileset.crop((5*taille_tuile, 0, 6*taille_tuile, taille_tuile))
    
    # tuile4.save("tuileHDBG.png")
    # tuile3BGH.save("tuileHBG.png")
    # tuile2BG.save("tuileBG.png")
    # tuile2HB.save("tuileHB.png")
    # tuile1B.save("tuileB.png")
    # tuile0.save("tuileVide.png")
    
    images1 = [
        tuile1B,             # B
        tuile1B.rotate(90),  # D
        tuile1B.rotate(180), # H
        tuile1B.rotate(270)  # G
    ]

    images3BGH = [
        tuile3BGH,             # BGH
        tuile3BGH.rotate(90),  # GHD
        tuile3BGH.rotate(180), # HDB
        tuile3BGH.rotate(270)  # DBG
    ]

    images2BG = [
        tuile2BG,             # BG
        tuile2BG.rotate(90),  # DB
        tuile2BG.rotate(180), # HD
        tuile2BG.rotate(270)  # GH
    ]

    images2HB = [
        tuile2HB,             # HB
        tuile2HB.rotate(90),  # GD
    ]

    # Création de la figure
    plt.figure(figsize=(3, 3))
    plt.xticks([1])
    plt.yticks([1])
    
    plt.imshow(images1[1], extent=[0, 1, 0, 1]) # extent = [xmin, xmax, ymin, ymax] 
    plt.imshow(images2BG[2], extent=[0, 1, 1, 2])
    plt.imshow(images2BG[1], extent=[0, 1, 2, 3])

    plt.imshow(images2BG[3], extent=[1, 2, 0, 1])
    plt.imshow(images2BG[0], extent=[1, 2, 1, 2])
    plt.imshow(images2HB[1], extent=[1, 2, 2, 3])

    plt.imshow(images1[2], extent=[2, 3, 0, 1])
    plt.imshow(images2HB[0], extent=[2, 3, 1, 2])
    plt.imshow(images2BG[0], extent=[2, 3, 2, 3])
    
    # Configuration de l'affichage (repère informatique standard)
    plt.axis("equal") 
    write_plot(chemin_fichier, "Exemple de labyrinthe 3x3 représenté à l'aide de tuiles")



if __name__ == "__main__":

    if len(sys.argv) == 1 or len(sys.argv) == 3 :
        sys.stderr.write("Fournir : chemin du fichier de tuiles [,taille d'une tuile, chemin du fichier à produire]\n")
        sys.exit(1)

    if len(sys.argv) == 2:
        # On affiche juste les caractéristiques des tuiles
        chemin_tuiles = sys.argv[1]
        print("Caractéristiques du fichier de tuiles :")
        resultat = subprocess.run(
            ["file", chemin_tuiles],
            capture_output=True,
            text=True
        )
        print(resultat.stdout)
        print(resultat.stderr)
        sys.stderr.write("Fournir : chemin du fichier de tuiles [,taille d'une tuile, chemin du fichier à produire]\n")
        sys.exit(1)

    if len(sys.argv) == 4:
        chemin_tuiles = sys.argv[1]
        taille_tuile = int(sys.argv[2])
        chemin_fichier = sys.argv[3]
        print("Enregistrement dans",chemin_fichier)
        figure_tuiles(chemin_tuiles, taille_tuile, chemin_fichier)




