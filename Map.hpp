#include <iostream>
#include <vector>
#pragma once

class Map {
    private:
        int cellSize; const
        int gridWidth; const 
        int gridHeight; const
        std::vector<std::vector<Cell*>> grid; const
    public:
        Map(int cellsize, int gridWidth, int gridHeight);
        ~Map();
        void initializeGrid();
        void renderGrid(sf::RenderWindow &window);
};
