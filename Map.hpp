#include <iostream>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Cell.hpp"
#include <vector>
#include <optional>
#include <ctime>
#include <cstdlib>
#include <iostream>
#pragma once

class Map {
    private:
        const int cellSize;
        const int gridWidth;
        const int gridHeight;
    protected:
        std::vector<std::vector<Cell*>> grid;
    public:
        Map(int cellsize, int gridWidth, int gridHeight);
        ~Map();
        void initializeGrid();
        void renderGrid(sf::RenderWindow &window);
        int getCellSize() const { return cellSize; }
        int getGridWidth() const { return gridWidth; }
        int getGridHeight() const { return gridHeight; }
};

