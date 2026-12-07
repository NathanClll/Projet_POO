#include <iostream>
#include <SFML/Graphics.hpp>
#pragma once

namespace NS_SVC {
    enum class CellState {
        Alive,
        Dead
    };


class Cell {
    protected:
    int AliveNeighborCount; 
    CellState state;
    public:
    Cell(CellState state);
    virtual ~Cell();
    CellState getCellState() const;
    void setCellState(CellState newState); 
    int getAliveNeighborCount() const;
    void setAliveNeighborCount(int AliveNeighborCount);
}; 

}