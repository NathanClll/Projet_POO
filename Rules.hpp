#include <iostream>
#include <vector>
#include "Cell.hpp"
#pragma once


namespace NS_SVC{
    class Rules {
    public:
        Rules() = default;
        virtual ~Rules() = default;
        virtual NS_Composants::CellState getNewCellState(int aliveNeighbors, NS_Composants::CellState state) const = 0;
    };
}