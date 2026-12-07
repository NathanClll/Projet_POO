#include <iostream>
#include <vector>
#include "Cell.hpp"
#pragma once

namespace NS_Composants{
class BasicCell : public NS_Composants::Cell {
    public:
        BasicCell();
        BasicCell(NS_Composants::CellState state, int aliveNeighborCount);
        ~BasicCell() override = default;
        NS_Composants::CellState getCellState() const override;
        void setCellState(NS_Composants::CellState newState) override;
        int getAliveNeighborCount() const override;
        void setAliveNeighborCount(int count) override;
};
}