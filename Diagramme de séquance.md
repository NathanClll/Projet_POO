sequenceDiagram
    autonumber
    actor User
    participant Main
    participant GameOfLife
    participant Map
    participant Cell
    participant ConwayRule
    participant RenderMap
    participant Fichier

    User->>Main : Fournie le fichier de paramètres
    Main->>GameOfLife: GameOfLife() (initialise les paramètres)
    loop Pour chaque iteration
    activate GameOfLife
    Main->>GameOfLife: update()
    Note over GameOfLife: Créer tableau temporaire  (vector) nextStates[Height][Width]

    loop Pour chaque ligne y et colonne x
        GameOfLife->>Map: récupérer cellule (x, y)
        GameOfLife->>GameOfLife: getVoisins(x,y)
        GameOfLife->>ConwayRule: getNewCellState(Cell&, voisins)
        activate ConwayRule
        ConwayRule-->>GameOfLife: nouvel état (CellState)
        deactivate ConwayRule
        Note over GameOfLife: nextStates[x][y] = nouvel état
    end

    loop Pour chaque cellule (x, y)
        GameOfLife->>Cell: setCellState(nextStates[x][y])
    end

    Note over GameOfLife: Supprimer nextStates
    deactivate GameOfLife

    
    Main->>Fichier : write(grid&) (Fonction pour écrire la grille dans un fichier)
    activate Fichier
    Fichier-->>Main: Renvoie le fichier avec la grille
    deactivate Fichier
    Main->>RenderMap: RenderMapGrid(window)
    activate RenderMap
    RenderMap->>Map: lire l'états des cellules
    RenderMap-->>Main: affiche la grille
    deactivate RenderMap
    end
    Main-->>User : récupère le ficher update(optionnel)
    