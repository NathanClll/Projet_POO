#include <iostream>
#include <vector>
#pragma once

namespace NS_Composants{

enum class CellState {
    Alive,
    Dead
};

class Cell{
    protected:
        
        CellState state;
        int AliveNeighborCount;
    public :
    Cell() = default;
    Cell(CellState state, int aliveNeighborCount) : state(state), AliveNeighborCount(aliveNeighborCount) {}
    virtual ~Cell() = default;
    virtual CellState getCellState() const = 0;
    virtual void setCellState(CellState newState) = 0;
    virtual int getAliveNeighborCount() const = 0;
    virtual void setAliveNeighborCount(int AliveNeighborCount) = 0;
};
}
