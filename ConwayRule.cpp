#include "ConwayRule.hpp"
#include <iostream>
#include <vector>
#include "Cell.hpp"

enum class CellState;

NS_Composants::CellState NS_SVC::ConwayRule::getNewCellState(int aliveNeighbors, NS_Composants::CellState state) const{
    switch (state)
    {
    case NS_Composants::CellState::Alive:
        if(aliveNeighbors==2 ||aliveNeighbors ==3){
            return NS_Composants::CellState::Alive;
        }else{
            return NS_Composants::CellState::Dead;
        }
        break;
    
    case NS_Composants::CellState::Dead:

        if(aliveNeighbors ==3){

            return NS_Composants::CellState::Alive;
        }else{
            return NS_Composants::CellState::Dead;
        }
        break;
        default:
            return NS_Composants::CellState::Dead;
    }
    
}