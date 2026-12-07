#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>

using namespace std;

namespace NS_Composants { class Cell; }
namespace NS_SVC { class Rules; }

namespace NS_Composants {
    class Grid{
        protected:
        const vector<pair<int,int>> neighbor;
        const int cellSize;
        const int gridWidth;
        const int gridHeight;
        vector<vector<Cell*>> currentGrid;
        vector<vector<Cell*>> nextGrid;
        vector<Cell*> isGettingDelete;
        public:
        Grid(int cellSize, int gridWidth, int gridHeight);
        virtual ~Grid();
        virtual void initializeGrid();
        virtual void iterationGrid(const NS_SVC::Rules &rule);
        virtual int getCellSize() const;
        virtual int getGridWidth() const;
        virtual int getGridHeight() const;
        virtual Cell* getCell(int x, int y) const;
        virtual vector<vector<Cell*>>& getGrid() const;
    };

}