#include <iostream>
#include <vector>
#include "Cell.hpp"
#include "Rules.hpp"
#pragma once

namespace NS_Composants{
class Grid {
protected:
    const std::vector<std::pair<int, int>> neighbor = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
    const int cellSize;
    const int gridWidth;
    const int gridHeight;
    std::vector<std::vector<NS_Composants::Cell*>> currentGrid;

    std::vector<std::vector<NS_Composants::CellState>> nextGrid;


public:
    Grid() : cellSize(10), gridWidth(10), gridHeight(10) {};
    Grid( int gridHeight, int gridWidth) : cellSize(10), gridWidth(gridWidth), gridHeight(gridHeight) {}
    virtual ~Grid() = default;
    virtual void initializeGrid() = 0;
    virtual void initializeGrid(const std::string& gridInfo) = 0;
    virtual void iterationGrid(const NS_SVC::Rules &rule) = 0;
    virtual int getCellSize() const = 0;
    virtual int getGridWidth() const = 0;
    virtual int getGridHeight() const = 0;
    virtual NS_Composants::Cell* getCell(int x, int y) const = 0;
    virtual const std::vector<std::vector<NS_Composants::Cell*>>& getGrid() const = 0;
    virtual int getAliveNeighbor(int x, int y) const = 0;
    
};

}

