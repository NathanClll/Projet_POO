#include <iostream>
#include <vector>
#include "Rules.hpp"
#pragma once



namespace NS_SVC{
    class ConwayRule : public NS_SVC::Rules {
    public:
        ConwayRule() = default;
        ~ConwayRule() override = default;
        NS_Composants::CellState getNewCellState(int aliveNeighbors, NS_Composants::CellState state) const override;
    };
}