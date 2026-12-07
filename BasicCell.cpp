#include <iostream>
#include <vector>
#include "Cell.hpp"
#include "BasicCell.hpp"


NS_Composants::BasicCell::BasicCell() : Cell(NS_Composants::CellState::Dead, 0) {}

NS_Composants::BasicCell::BasicCell(NS_Composants::CellState state_, int aliveNeighborCount) : NS_Composants::Cell(state_, aliveNeighborCount) {}

NS_Composants::CellState NS_Composants::BasicCell::getCellState() const {
    return state;
}

void NS_Composants::BasicCell::setCellState(NS_Composants::CellState newState) {
    state = newState;
}

int NS_Composants::BasicCell::getAliveNeighborCount() const {
    return AliveNeighborCount;
}

void NS_Composants::BasicCell::setAliveNeighborCount(int count) {
    AliveNeighborCount = count;
}