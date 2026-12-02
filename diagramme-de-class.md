classDiagram

namespace IHM {
    class RenderMap {
        +RenderMap()
        +~RenderMap()
        +initializeGrid(Map &grid) void
        +renderGrid(sf::RenderWindow &window) void
    }
}

namespace Service {
    class ServiceFichier{
        -NS_composants::CLfichier* fichier
        -serviceFichier(const serviceFichier&)
        -operator=(const serviceFichier&) serviceFichier&
        +serviceFichier()
        +~serviceFichier()
        +lire(chemin: string) string
        +ecrire(texte: string, chemin: string) void
    }

    class GameOfLife {
        -ServiceFicher Fichier
        -Map grid
        -RenderMap renderGrid
        -Rules rule
        +GameOfLife()
        +~GameOfLife()
        +update() void
        +getVoisins(int x, int y) vector&lt;pair&lt;int, int&gt;&gt;
        +getMap() Map
        +getRenderMap() RenderMap
        +getRule() Rules
    }

    class Rules {
        <<abstract>>
        +Rules()
        +~Rules() virtual
        +getNewCellState(Cell&, vector&lt;Cell&gt;&) virtual CellState
    }

    class ConwayRule {
        +ConwayRule()
        +~ConwayRule() override
        +getNewCellState(Cell&, vector&lt;Cell&gt;&) CellState override
    }
}

namespace Composants {
    class Map {
        -const int cellSize
        -const int gridWidth
        -const int gridHeight
        -vector&lt;vector&lt;Cell&gt;&gt; grid
        +Map(int cellSize, int gridWidth, int gridHeight)
        +~Map()
        +getCellSize() const int
        +getGridWidth() const int
        +getGridHeight() const int
        +getCell(int x, int y) Cell
        +getGrid() vector&lt;vector&lt;Cell&gt;&gt;
    }

    class Cell {
        -CellState cell
        +Cell()
        +~Cell()
        +getCellState() const CellState
        +setCellState(CellState state) void
    }

    class CellState {
        <<enumeration>>
        Alive,
        Dead
    }

    class CLFichier {
        -message: string
        -f_in: ifstream
        -f_out: ofstream
        +lire(chemin: string) string
        +ecrire(texte: string, chemin: string) void
    }
}

GameOfLife *-- Rules : Composition
GameOfLife o-- ServiceFichier : Agrégation
ServiceFichier *-- CLFichier : Composition
Rules <|-- ConwayRule : hérite
GameOfLife *-- RenderMap : Composition
GameOfLife *-- Map : Composition
Map o-- Cell : Agrégation
Cell *-- CellState : Composition