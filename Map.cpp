#include "Map.hpp"

Map::Map(int cellsize, int gridWidth, int gridHeight) : cellSize(cellsize), gridWidth(gridWidth), gridHeight(gridHeight) {
    std::vector<std::vector<Cell*>> grid(gridWidth, std::vector<Cell*>(gridHeight));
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
    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            grid[x][y] = std::rand() % 2;  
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
            if (grid[x][y] == 1) {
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