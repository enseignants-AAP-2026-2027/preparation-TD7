# APP 2026-2027 -- TP8

## Support de cours

[Support de cours TD7 au format Google docs](https://docs.google.com/presentation/d/13n4dB13EAFWZDdEUnmP_X27dZBmRbXoZJSbjXGTJFGI)

## Format json natif

Le format JSON Natif qui vous est imposé est le suivant : 

```json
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
``` 

Ce format se compose des éléments suivants : 
- *format* : nom du format (FN pour le format natif, F1 ou un nom de votre choix pour le format que vous choisirez pour le fil rouge)
- *largeur* : largeur du labyrinthe
- *hauteur* : hauteur du labyrinthe
- *depart* : indice de la cellule de départ - null si la cellule est indéterminée
- *arrivee* : indice de la cellule d'arrivée - null si la cellule est indéterminée
- *labyrinthe* : matrice d'ajacence représentant les relations d'accessibilité entre deux cellules. La case d'indice `(i,j)` vaut 1 lorsqu'il existe un passage entre les cellules d'indice `i` et `j`, elle vaut `0` sinon. 
- *solution* : tableau des cellules à parcourir dans l'ordre pour relier la cellule `depart` à la cellule `arrivee`. Ce champ peut être ommis, la liste peut être vide. 

Les indices sont spécifiés en numérotant les cellules du labyrinthe à partir de `0`. Ainsi, la première cellule en haut à gauche, située aux coordoonées `(0,0)`, a pour indice `0`. La seconde cellule de la première ligne située aux coordoonées `(0,1)` a pour indice `1`. La première cellule de la seconde ligne située aux coordoonées `(1,0)` a pour indice `largeur`. 

Plusieurs fichiers d'exemple sont disponibles dans le répertoire `exemples`. 


### Exercice 1 : appropriation du format natif

En utilisant les éléments proposés dans le support de cours, produire un programme affichant les caractéristiques et le nombre de passages ouverts d'un labyrinthe au format `FN` dont le chemin est passé en argument. Votre programme devra vérifier la cohérence entre la dimension de la matrice d'adjacence fournie et les valeurs des paramètres `largeur` et `hauteur`, ainsi que la faisabilité de la solution fournie. 

Tester des formats dans lesquels les cellules de départ/arrivée sont `null`, dans lesquels la solution n'est pas présente, vide ou erronée. 

## Branching git 

Git permet de travailler simultanément sur plusieurs versions d'un même projet grâce à un mécanisme de branches (*branching*). Une branche permet de développer une fonctionnalité ou de réaliser une modification indépendamment du travail effectué sur les autres branches.

La branche `main` constitue la branche principale du projet. 

Les commandes suivantes permettent de gérer les branches et de suivre l'état du dépôt :

- `git branch` : affiche la liste des branches locales. La branche courante est signalée par un astérisque (`*`).
- `git branch <nom>` : crée une nouvelle branche sans changer de branche courante.
- `git switch <nom>` : permet de basculer sur une branche existante.
- `git switch -c <nom>` : crée une nouvelle branche et bascule immédiatement dessus.
- `git status` : affiche l'état du dépôt de travail. Cette commande permet notamment de connaître la branche courante, les fichiers modifiés, les fichiers ajoutés et les éventuelles modifications qui ne sont pas encore enregistrées dans un commit.
- `git branch -a` : affiche les branches locales et les branches distantes connues du dépôt.

Il est recommandé d'utiliser régulièrement `git status` afin de vérifier l'état du dépôt avant et après chaque opération importante.

### Exercice 2 : travail collaboratif dans un dépôt Git

L'objectif de cet exercice est de vous familiariser avec le travail collaboratif à l'aide de Git et de GitHub. Vous allez travailler par binômes afin de rejoindre un même dépôt distant et de créer une branche de développement individuelle. À l'issue de cet exercice, le dépôt GitHub du binôme doit contenir une branche principale `main` et deux branches individuelles, chacune contenant au moins un commit réalisé par l'étudiant correspondant.

**Étape 1 : création et partage du dépôt**

Un étudiant du binôme crée un nouveau dépôt GitHub privé, nommé `TP8-GroupeTP-TRI1-TRI2`, dans l'organisation `AAP-26-27`, à partir du dépôt [https://github.com/AAP-26-27/template-filrouge](https://github.com/AAP-26-27/template-filrouge). Ce dépôt configure un environnement codespaces pour votre fil rouge avec les modules nécessaires pour l'accompagnement du développement. 

Il initialise le dépôt avec un fichier `README.md`, puis ajoute son camarade comme collaborateur du dépôt, en lui accordant les droits nécessaires pour pouvoir y contribuer, depuis l'interface graphique de GitHub. 

**Étape 2 : ouverture du dépôt distant**

Chaque étudiant du binôme ouvre le dépôt dans un environnement `Codespaces` pour pouvoir y travailler. 
Alternativement, comme pour les autres TPs, il est possible d'utiliser votre propre système d'exploitation si vous le souhaitez, en récupérant une copie locale du dépôt distant sur votre ordinateur à l'aide de la commande :

```bash
git clone <url-du-depot>
```

**Étape 3 : création d'une branche individuelle**

Une fois dans le dépôt distant, vérifiez que le dépôt est correctement configuré et identifiez la branche courante :

```bash
git status
git branch
```

Chaque étudiant crée sa propre branche à partir de la branche `main`, en lui donnant par exemple son prénom : 

```bash
git switch -c prenom1
```


Vérifiez que vous travaillez bien sur votre branche respective :

```bash
git branch
git status
```

**Étape 4 : première contribution**

Chaque étudiant modifie le fichier `README.md` en ajoutant une courte présentation de son travail. Enregistrez ensuite vos modifications dans un commit :

```bash
git add README.md
git commit -m "Ajout de ma présentation"
```

Publiez votre branche sur le dépôt distant :

```bash
git push -u origin <nom-de-votre-branche> # publie la branche pour la première fois et configure automatiquement son suivi distant
git push # fonctionne si la branche locale possède déjà une branche distante associée (upstream).
```

**Étape 5 : vérification du travail collaboratif**

Depuis l'interface Web de GitHub, vérifiez que les deux branches individuelles sont bien présentes dans le dépôt distant.

Chaque étudiant doit ensuite vérifier qu'il peut accéder à la branche de son camarade depuis son dépôt local.

Pour cela, commencez par récupérer les informations relatives aux branches distantes :

```bash
git fetch
```

Affichez ensuite l'ensemble des branches connues du dépôt local :

```bash
git branch -a
```

Identifiez la branche distante de votre camarade (sous la forme `remotes/origin/nom-de-branche`).

Pour pouvoir consulter son contenu, créez une branche locale associée à cette branche distante :

```bash
git switch --track origin/nom-de-branche
```

Vous pouvez désormais consulter le travail de votre camarade et récupérer ses dernières modifications avec :

```bash
git pull
```

**Remarque :** `git fetch` récupère les informations des branches distantes, tandis que `git pull` récupère et intègre les modifications de la branche distante associée à la branche locale courante.

## Outils d’accompagnement du développement

### Présentation des outils

Le développement d'un projet informatique ne se limite pas à l'écriture du code. Différents outils permettent d'améliorer sa qualité, de produire une documentation, de vérifier son fonctionnement et d'identifier d'éventuels problèmes de performances.

Plusieurs de ces outils ont été présentés lors d'un précédent TP. Nous allons les réutiliser en nous appuyant notamment sur le module `TAD/listes_simplement_chainees_modifie.py`, qui implémente les listes simplement chaînées. Ce fichier a été modifié pour faire apparaître quelques fautes de style et une documentation complète. 

#### Vérification de la qualité du code avec Ruff et Pycodestyle

La qualité du code contribue à sa lisibilité, à sa maintenabilité et à sa fiabilité.

Deux outils peuvent être utilisés pour détecter automatiquement certains problèmes :

- `ruff` : analyse le code Python afin de détecter différentes erreurs et mauvaises pratiques. Il propose également des corrections automatiques et des fonctionnalités de formatage.
- `pycodestyle` : vérifie le respect des conventions de style Python (PEP 8).

Quelques commandes utiles :

```bash
ruff check . # Analyse les fichiers Python du projet.
ruff check --fix . # Applique automatiquement certaines corrections.
ruff format . # Formate les fichiers Python.
pycodestyle . # Vérifie le respect des conventions de style.
```
Ces outils ne garantissent pas que le programme fonctionne correctement : ils contribuent à améliorer la qualité du code, mais ne remplacent pas les tests.

#### Documentation du code avec Pdoc

La documentation est indispensable pour faciliter la compréhension et la réutilisation du code, notamment lorsque plusieurs étudiants travaillent sur un même projet.

L'outil `pdoc` permet de produire automatiquement une documentation HTML à partir des docstrings présentes dans les modules, les classes et les fonctions Python.

Une docstring doit notamment préciser :

- l'objectif de la fonction ;
- ses paramètres ;
- les valeurs retournées ;
- les éventuelles exceptions levées.

La commande suivante permet de générer la documentation d'un module :

```bash
pdoc -o docs TAD/listes_simplement_chainees.py
```

Le répertoire `docs` contient alors les fichiers HTML permettant de consulter la documentation dans un navigateur.

#### Profilage du code avec Pyinstrument

Le profilage permet d'analyser l'exécution d'un programme afin d'identifier les fonctions qui consomment le plus de temps.

L'outil `pyinstrument` permet de réaliser cette analyse et de présenter les résultats sous la forme d'une arborescence des appels de fonctions. Il a été intégré dans les modules installés du présent container, par l'intermédiaire du fichier `Dockerfile`. 

Pour lancer le profilage d'un programme :

```bash
pyinstrument mon_programme.py
```

Le rapport obtenu permet notamment d'identifier les fonctions les plus coûteuses et de comprendre comment le temps d'exécution se répartit entre les différentes opérations. 

### Exercice 4 : utilisation des outils d'accompagnement du développement

#### Étape 1 : vérification de la qualité du code

Utilisez `ruff` et `pycodestyle` pour analyser le fichier `listes_simplement_chainees.py`.

Exécutez les commandes suivantes, examinez les problèmes signalés par les outils d'analyse et corrigez ceux qui sont pertinents.

```bash
ruff check TAD/listes_simplement_chainees_modifie.py
pycodestyle TAD/listes_simplement_chainees_modifie.py
```


Utilisez la commande suivante pour formater votre code. Vérifiez que les modifications apportées ne changent pas le comportement du programme.

```bash
ruff format TAD/listes_simplement_chainees.py
```

#### Étape 2 : documentation du code

Générez la documentation du module `TAD/listes_simplement_chainees_modifie.py`, poussez votre code sur le dépôt distant et consultez la documentation depuis votre navigateur Web. 

```bash
pdoc TAD/listes_simplement_chainees_modifie.py -o docs
```

Vérifiez que le répertoire `docs` contient bien les fichiers HTML produits et que les classes et méthodes sont correctement documentées.

#### Étape 3 : étude des performances avec Pyinstrument

L'objectif est d'identifier les opérations les plus coûteuses dans l'implémentation de la liste simplement chaînée lorsqu'on l'utilise. Le répertoire `TAD`contient un fichier `demo_profilage.py` qui importe la classe `ListeChainee`, crée une liste et réalise un grand nombre d'insertions successives en tête et en queue.

Lancez le profilage, examinez le rapport obtenu et identifiez les fonctions qui consomment le plus de temps. 
Vérifiez notamment que la méthode `inserer_queue` est plus coûteuse que `inserer_tete`.

```bash
pyinstrument TAD/demo_profilage.py
```

## Cahier des charges du fil rouge

Au plus tard avant la fin de la *dernière séance de décembre* : 
- Vous devez avoir complété ce [fichier partagé](https://docs.google.com/spreadsheets/d/1-YALCvCZRbAa6nmSN5uCi5fvAebPoG41MHpXtDxmW5I) pour indiquer la constitution de vos groupes de mini-projet.
- Vous devez avoir créé dans l'organisation AAP-26-27 un dépôt *privé* portant le nom de votre groupe. 
- Dans la branche main de ce dépôt, vous devez créer un fichier `README.md` présentant les choix d'implémentation de votre groupe. Vous présenterez notamment :
    - les endodages internes que vous avez choisi d'utiliser ; 
    - les interfaces des fonctions à développer (nom, paramètres, objectifs) ;
    - l'impact de l'activation du *mode débogage* sur chacun de vos programmes ; 
    - les fixtures vous permettant de travailler en autonomie en attendant la fourniture des résultats de chacun de vos camarades. 
- Dans le cadre de ce mini-projet, chaque étudiant devra disposer de sa propre branche afin de pouvoir développer les fonctionnalités qui lui sont attribuées sans perturber le travail de ses camarades. Votre dépôt doit donc également contenir une branche par étudiant, contenant un fichier `README.md` présentant le travail auquel s'engage l'étudiant concerné.
- La présentation du découpage du travail de votre équipe doit être validé par l'enseignant référent de votre groupe TP lors de la dernière séance de décembre, dans la cellule prévue à cet effet du document partagé. 
    - Le travail de chacun devra pouvoir être suivi grâce à *l'historique des commits* du dépôt github : chacun pensera à pousser régulièrement son travail sur le dépôt distant. 

Au plus tard le *25 décembre* :
- Le travail auquel chaque étudiant s'est engagé dans son fichier README.md doit avoir été finalisé dans sa branche du dépôt github
- Le fichier `README.md` de chaque branche doit avoir été mis à jour pour rendre compte du travail réalisé. 
- La branche doit contenir un slide de présentation *au format pdf* présentant l'architecture du code développé, qui servira de support lors de la première soutenance individuelle. 

Au plus tard le *8 janvier à 20h*, vous devez rendre les  livrables suivants dans la branche `main` de votre dépôt : 
- Un rapport *au format pdf* présentant votre travail collectif ;
- Un support de présentation *au format pdf* qui sera projeté lors de votre soutenance collective ;
- Un programme `adaptateur.py` permettant de transformer un labyrinthe au format JSON `FN` en un labyrinthe dans votre format JSON `F1`. 
    - Ce programme doit prendre comme option `-i` (*input*) le chemin du fichier JSON à transformer. Si cet argument n'est pas fourni, il doit lire le format à adapter depuis son entrée standard. 
    - Ce programme doit prendre comme option `-o` (*output*) le chemin du fichier JSON à transformer. Si cet argument n'est pas fourni, il doit écrire le format adapté sur sa sortie standard. 
    - Ce programme doit détecter le format du fichier d'entrée passé en argument pour déterminer la transformation à réaliser ;
    - Ce programme doit conserver dans le fichier de sortie l'ensemble des données disponibles dans le fichier d'entrée (uniquement celles décrites dans le format natif) ;
    - Ce programme peut prendre deux options supplémentaires permettant de spécifier de *nouvelles valeurs* pour les cellules de départ et d'arrivée, qui seront modifiées lors de l'adaptation : `-d` pour spécifier la cellule de départ, `-a` pour spécifier la cellule d'arrivée. 

- Un programme `generer.py` permettant de générer des labyrinthes au format `F1`. Ce programme doit accepter les arguments suivants : 
    - Les arguments obligatoires `-l` et `-h` permettent de spécifier la largeur et la hauteur du labyrinthe à produire ;
    - L'option `-t` décrit le type du labyrinthe à produire. Elle peut valoir `parfait` ou `imparfait`. Un labyrinthe imparfait devra contenir des cycles *ET* ne pas être connexe. En l'absence de cet argument, le labyrinthe à produire est quelconque. 
    - Les options `-d` et `-a` permettent de spécifier les cellules de départ et d'arrivée, dans le cas où le labyrinthe est imparfait ; 
    - L'option `-o` permet de spécifier le chemin du fichier JSON à écrire. Si ce chemin n'est pas fourni, l'objet JSON représentant le labyrinthe doit être fourni sur la sortie standard du programme.

- Un programme `resoudre.py` permettant de résoudre un labyrinthe, en fournissant le *plus court chemin* permettant de relier la cellule de départ à la cellule d'arrivée.  
    - Ce programme doit prendre comme option `-i` (*input*)  le chemin d'un fichier JSON dans votre format `F1` contenant la structure du labyrinthe à résoudre et les cellules de départ et d'arrivée. Si cet argument n'est pas fourni, il doit lire le labyrinthe à résoudre depuis son entrée standard. 
    - Ce programme doit prendre comme option `-o` (*output*) le chemin du fichier JSON où écrire la solution (en plus de la structure du labyrinthe et de ses cellules de départ et d'arrivée), au format `F1`. En cas d'absence de cette option, l'objet JSON représentant la solution doit être écrit sur la sortie standard du programme.

- Un programme `afficher.py` permettant d'afficher graphiquement un labyrinthe et son éventuelle solution, au format PNG. 
    - Ce programme doit prendre comme option `-i` (*input*) le chemin du fichier JSON contenant le labyrinthe à afficher, au format `F1`. Si cet argument n'est pas fourni, il doit lire le format à afficher depuis son entrée standard. 
    - Ce programme doit prendre comme argument `-o` (*output*) le chemin du fichier image à produire.
    - Si le champ `solution` est présent dans le fichier JSON d'entrée, le chemin solution devra être présenté en rouge dans l'image générée. 
    - Si vous utilisez une graphicage à partir de tuiles, les options `-t taille` et `-w fichier_tileset_blanc` et `-r fichier_tileset_rouge` doivent être proposées. 

- Chacun de vos programmes devra être muni d'un *mode débogage*, activé par la création d'une variable d'environnement `DEBUG=1` sur le shell depuis lequel les programmes sont invoqués. Chaque programme devra offrir l'option `-h` permettant de rappeler à l'utilisateur les options disponibles et leurs significations. 

- Des scripts shell seront utilisés pour tester vos programmes. Si vos programmes sont mal nommés, ou ne respectent pas les interfaces décrites ci-dessus, les scripts de tests automatisés ne fonctionneront pas et il ne sera pas possible d'évaluer votre livrable, ce qui entraînera des pénalités. 


## Exécutables de démonstration fournis (en C)

Vous trouverez dans le répertoire `bin` plusieurs exécutables gérant le format natif `FN`, qui respectent des contraintes identiques à celles du cahier des charges de votre fil rouge. 

- Le programme `generer` permet de générer un labyrinthe ; 
- Le programme `resoudre` permet de résoudre un labyrinthe ; 
- Le programme `afficher` permet d'afficher un labyrinthe. 

### Exercice 4 : prise en main des programmes fournis 

Tester les programmes fournis pour vérifier qu'ils respectent les contraintes décrites dans le cahier des charges, en utilisant les  options proposées ou des redirections :


```bash
./generer -l 10 -h 10 -t parfait -o parfait_10x10.json
./generer -l 10 -h 10 -t parfait -d 0 -a 99 -o parfait_10x10_0-99.json
./afficher -i parfait_10x10.json -r ../../affichage/tiles/2d_maze_tiles_red.png -w ../../affichage/tiles/2d_maze_tiles_white.png -t 64 -o voir.png
./afficher -i parfait_10x10_0-99.json -r ../../affichage/tiles/2d_maze_tiles_red.png -w ../../affichage/tiles/2d_maze_tiles_white.png -t 64 -o voir.png
./resoudre -i parfait_10x10_0-99.json -o parfait_10x10_0-99_solved.json
./afficher -i parfait_10x10_0-99_solved.json -r ../../affichage/tiles/2d_maze_tiles_red.png -w ../../affichage/tiles/2d_maze_tiles_white.png -t 64 -o voir.png

./generer -l 10 -h 10 -t imparfait  -o imparfait_10x10.json
./generer -l 10 -h 10 -t imparfait  -o imparfait_10x10.json -d 0 -a 99
./afficher -i imparfait_10x10.json -r ../../affichage/tiles/2d_maze_tiles_red.png -w ../../affichage/tiles/2d_maze_tiles_white.png -t 64 -o voir.png
./resoudre -i imparfait_10x10.json -o imparfait_10x10_solved.json
./afficher -i imparfait_10x10_solved.json -r ../../affichage/tiles/2d_maze_tiles_red.png -w ../../affichage/tiles/2d_maze_tiles_white.png -t 64 -o voir.png

./generer -l 10 -h 10 -t parfait | ./afficher -r ../../affichage/tiles/2d_maze_tiles_red.png -w ../../affichage/tiles/2d_maze_tiles_white.png -t 64 -o voir.png

./generer -l 10 -h 10 -t imparfait -d 0 -a 50| ./afficher -r ../../affichage/tiles/2d_maze_tiles_red.png -w ../../affichage/tiles/2d_maze_tiles_white.png -t 64 -o voir.png

./generer -l 10 -h 10 -t parfait -d0 -a99| ./resoudre | ./afficher -r ../../affichage/tiles/2d_maze_tiles_red.png -w ../../affichage/tiles/2d_maze_tiles_white.png -t 64 -o voir.png

./generer -l 10 -h 10 -t imparfait -d0 -a99| ./resoudre | ./afficher -r ../../affichage/tiles/2d_maze_tiles_red.png -w ../../affichage/tiles/2d_maze_tiles_white.png -t 64 -o voir.png
```

### Exercice 5 : prise en main des solutions d'affichage graphique des labyrinthes

Deux programmes d'affichage de labyrinthes en python sont proposés dans le répertoire `affichage`. 

Utilisez ces programmes pour produire 4 images de labyrinthe : 
- `lab1.png` devra représenter la structure du labyrinthe à l'aide de lignes droites ; 
- `lab2.png` devra représenter la structure du labyrinthe à l'aide des tuiles du fichier `2d_maze_tiles_white.png`
- `lab3.png` devra représenter la structure du labyrinthe à l'aide des tuiles du fichier `2d_path_tiles_white.png`
- `lab4.png` devra représenter la structure du labyrinthe à l'aide des tuiles du fichier `gpt_tileset_white.png`
