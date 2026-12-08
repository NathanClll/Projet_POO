# Projet POO : le jeu de la vie

Implémentation en C++ du jeu de la vie de John Conway, construite autour des concepts de la programmation orientée objet
(héritage, polymorphisme, séparation des responsabilités). L'affichage utilise la bibliothèque SFML.

Projet réalisé en binôme par Nathan (NathanClll) et Selwa (SelwaBeddi) en CPIA2.

## Fonctionnalités

- Simulation du jeu de la vie avec la règle de Conway :
  - une cellule morte avec exactement 3 voisines vivantes devient vivante 
  - une cellule vivante avec 2 ou 3 voisines vivantes reste vivante, sinon elle meurt
- Deux types de grille :
  - `BasicGrid` : grille à bords fermés 
  - `DonutGrid` : grille torique (Extension bonus du sujet)
- Affichage graphique SFML : la simulation démarre au lancement, une itération toutes les 100 ms mais qui est modifiable avec flèche du haut et du bas
- Écriture de l'état de la grille dans `resultat.txt` à chaque itération (`1` = vivante, `0` = morte, une ligne par ligne de la grille)
- Tests unitaires de l'état de la grille après un nombre arbitraire d'itérations

## Prérequis

- un compilateur C++ (`g++`) ;
- SFML

## Compilation et lancement

```
make          # compile l'application (./main)
make run      # compile et lance
make test     # compile et lance les tests unitaires
make clean    # supprime la compilation actuelle 
```

L'application lit le fichier `fichier.txt` situé dans le répertoire courant, puis ouvre la fenêtre.

## Fichier d'entrée

`fichier.txt` contient cinq arguments :


| Ligne | Contenu | Valeurs acceptées |
|-------|---------|-------------------|
| 1 | règle de calcul | `Conway` |
| 2 | type de grille | `BasicGrid` ou `DonutGrid` |
| 3 | nombre de lignes de la grille | entier |
| 4 | nombre de colonnes de la grille | entier |
| 5 | la grille en binaire (peut prendre plusieurs lignes) | entier |

```
Exemples:

Conway
DonutGrid
10
5
0000011010
0000111010
1100101100
1111000000
1000011001
```

L'état initial des cellules est tiré au hasard à chaque lancement (une chance sur deux d'être vivante) sauf si on fournit une grille dans le fichier d'entrée.

## Architecture

Le code est découpé en quatre espaces de noms, un par responsabilité :

| Espace de noms | Rôle | Classes |
|----------------|------|---------|
| `NS_Composants` | éléments du jeu | `Cell`, `BasicCell`, `Grid`, `BasicGrid`, `DonutGrid`, `ClFichier` |
| `NS_SVC` | logique métier et services | `GameOfLife`, `Rules`, `ConwayRule`, `ServiceFichier` |
| `NS_IHM` | interface graphique | `RenderGrid` |
| `NS_TEST` | tests unitaires | fonctions de `TestGrille` |

Principes appliqués :

- **Polymorphisme d'héritage** : `Cell` (interface) → `BasicCell` ; `Grid` (interface) → `BasicGrid`, `DonutGrid`.
- **Le principe de Liskov** : la hiérarchie `Rules` → `ConwayRule` est séparée de celle des grilles. Une grille reçoit la règle en paramètre de `iterationGrid(const Rules&)`. Ajouter une nouvelle règle ne demande aucune modification des grilles.
- **Interface séparée de la logique** : `RenderGrid` ne fait que lire une `Grid` pour la dessiner. Les classes `Cell`, `Grid` et `Rules` (et leurs classes filles) ne dépendent pas de SFML, ce qui permet de les tester sans interface graphique.

### Diagramme de classes

```mermaid
classDiagram
    direction LR

    class Cell {
        <<abstract>>
        #CellState state
        #int AliveNeighborCount
        +getCellState() CellState
        +setCellState(CellState)
        +getAliveNeighborCount() int
        +setAliveNeighborCount(int)
    }
    class BasicCell

    class Grid {
        <<abstract>>
        #int gridWidth
        #int gridHeight
        #vector~vector~Cell*~~ currentGrid
        +initializeGrid()
        +initializeGrid(etat)
        +iterationGrid(Rules)
        +getAliveNeighbor(x, y) int
        +getCell(x, y) Cell*
    }
    class BasicGrid
    class DonutGrid

    class Rules {
        <<abstract>>
        +getNewCellState(aliveNeighbors, state) CellState
    }
    class ConwayRule

    class GameOfLife {
        +update()
        +getGrid() Grid
    }
    class ServiceFichier {
        +lire(chemin) vector~string~
        +ecrire(Grid, chemin)
    }
    class ClFichier
    class RenderGrid {
        +setRenderGrid(window, Grid)
    }

    Cell <|-- BasicCell
    Grid <|-- BasicGrid
    Grid <|-- DonutGrid
    Rules <|-- ConwayRule

    Grid "1" o-- "*" Cell : contient
    Grid ..> Rules : utilise
    GameOfLife --> Grid
    GameOfLife --> Rules
    GameOfLife --> ServiceFichier
    ServiceFichier --> ClFichier
    ClFichier ..> Grid : écrit
    RenderGrid ..> Grid : lit
```

### Déroulement d'une itération

```mermaid
sequenceDiagram
    participant Main as main
    participant GoL as GameOfLife
    participant G as Grid
    participant R as Rules
    participant F as ServiceFichier
    participant UI as RenderGrid

    loop toutes les 100 ms
        Main->>GoL: update()
        GoL->>G: iterationGrid(rule)
        loop pour chaque cellule
            G->>R: getNewCellState(voisines vivantes, état)
            R-->>G: nouvel état
        end
        G->>G: applique les nouveaux états, recompte les voisines
        GoL->>F: ecrire(grid, "resultat.txt")
    end
    Main->>UI: setRenderGrid(window, grid)
```

L'itération se fait en deux passes : tous les nouveaux états sont d'abord calculés dans `nextGrid`, puis appliqués, afin qu'une cellule ne voie jamais l'état déjà mis à jour de sa voisine.

## Tests unitaires

```
make test
```
        A COMPLETER

## Organisation du dépôt

```
main.cpp                      point d'entrée (fenêtre SFML + boucle de simulation)
Cell / BasicCell              cellules
Grid / BasicGrid / DonutGrid  grilles
Rules / ConwayRule            règles de calcul
GameOfLife                    orchestration du jeu
ServiceFichier / ClFichier    lecture et écriture de fichiers
RenderGrid                    affichage SFML
tests/main_test.cpp           suite de tests (cible `make test`)
```
