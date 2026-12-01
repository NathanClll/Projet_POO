#include "Map.hpp"

Map::Map(int cellsize, int gridWidth, int gridHeight) : cellSize(cellsize), gridWidth(gridWidth), gridHeight(gridHeight) {
    grid.resize(gridWidth, std::vector<Cell*>(gridHeight, nullptr));
}

Map::~Map() {
    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            delete grid[x][y];
        }
    }
}

void Map:: initializeGrid(){}

void Map:: renderGrid(sf::RenderWindow &window){}