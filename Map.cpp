#include "Map.hpp"
#include "AliveCell.hpp"
#include "DeadCell.hpp"
#include <vector>
#include <optional>
#include <ctime>
#include <cstdlib>
#include <iostream>

Map::Map(int cellsize_, int gridWidth_, int gridHeight_) : cellSize(cellsize_), gridWidth(gridWidth_), gridHeight(gridHeight_) {
    grid.resize(gridWidth, std::vector<Cell*>(gridHeight, nullptr));
}

Map::~Map() {
    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            delete grid[x][y];
        }
    }
}


void Map::initializeGrid() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    grid.resize(gridWidth, std::vector<Cell*>(gridHeight, nullptr));
    
    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            int k = std::rand() % 2;
            switch (k)
            {
            case 0:
                grid[x][y] = new DeadCell(); 
                break;
            
            case 1:
                grid[x][y] = new AliveCell(); 
                break;
            }
             
        }
    }
}

void Map::renderGrid(sf::RenderWindow &window) {
    window.clear();
    sf::RectangleShape cell(sf::Vector2f(
        static_cast<float>(cellSize) - 1.0f,
        static_cast<float>(cellSize) - 1.0f
    ));

    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            if (dynamic_cast<AliveCell*>(grid[x][y])) {
                cell.setPosition(sf::Vector2f(
                    static_cast<float>(x * cellSize),
                    static_cast<float>(y * cellSize)
                ));
                window.draw(cell);
            }
        }
    }
    window.display();
}

