flowchart TD
    A([Début update]) --> B[Créer tableau temporaire de CellState]
    B --> C[Initialiser x = 0, y = 0]
    C --> D{x < gridHeight ?}
    D -- Non --> K[Parcourir la grille initiale]
    D -- Oui --> E{y < gridWidth ?}
    E -- Non --> J[x++, y = 0]
    J --> D
    E -- Oui --> F[Récupérer les coordonnées de la cellule actuelle et voisins avec getVoisins]
    F --> G[Exécuter rule.getNewCellState pour obtenir le prochain CellState]
    G --> H[Enregistrer le CellState dans le tableau temporaire]
    H --> I[y++]
    I --> E

    K --> L[Remplacer le CellState de chaque Cell par la valeur du tableau temporaire, setCellState]
    L --> M[effacer tempGrid]
    M --> N([Fin update])