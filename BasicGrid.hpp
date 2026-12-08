#include <iostream>
#include <vector>
#include "Grid.hpp"
#include "Rules.hpp"
#include "Cell.hpp"
#pragma once


namespace NS_Composants{
    class BasicGrid : public NS_Composants::Grid {
    public:
        BasicGrid() = default;
        BasicGrid(int gridHeight, int gridWidth);
        ~BasicGrid() override = default;
        void initializeGrid() override;
        void initializeGrid(const std::string& gridInfo) override;
        void iterationGrid(const NS_SVC::Rules &rule) override;
        int getCellSize() const override;
        int getGridWidth() const override;
        int getGridHeight() const override;
        NS_Composants::Cell* getCell(int x, int y) const override;
        const std::vector<std::vector<NS_Composants::Cell*>>& getGrid() const override;
        int getAliveNeighbor(int x, int y) const override;

    };
}    