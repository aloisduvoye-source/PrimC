# PrimC

Générateur de labyrinthes parfaits en C, basé sur l'algorithme de Prim randomisé.

```
#############
#   # #     #
# ### # # # #
# #     # # #
# # ### # ###
#     # #   #
#############
```

## Compilation

```sh
make        # compile ./prim
make clean  # supprime build/ et l'exécutable
make re     # recompile tout
```

## Utilisation

```sh
./prim                  # labyrinthe de 10 x 10 cellules
./prim <hauteur> <largeur>
make run ARGS="20 30"
```

Le labyrinthe est écrit sur la sortie standard : `#` pour un mur, un espace pour un passage. La grille fait `2n+1` caractères de côté pour `n` cellules.

Il peut être envoyé directement à [AstarC](../AstarC) :

```sh
./prim 20 30 | ../AstarC/astar
```

## Algorithme

1. Tout est mur ; une cellule de départ aléatoire est creusée.
2. Ses voisines (à 2 cases) sont ajoutées à la **frontière**.
3. Tant que la frontière n'est pas vide : on en tire une cellule au hasard, on la relie à une voisine déjà creusée en cassant le mur entre elles, puis on ajoute ses propres voisines à la frontière.

Le résultat est un labyrinthe **parfait** : sans boucle, et toutes les cellules sont accessibles.

## Structure

```
src/
├── main.c    arguments, initialisation, affichage
├── grid.h/c  structure Grid (création, remplissage, lecture, affichage, libération), partagé avec AstarC
└── prim.h/c  génération du labyrinthe
```
