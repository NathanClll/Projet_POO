#include "ConwayRule.hpp"
#include <iostream>
#include <vector>
#include "Cell.hpp"

enum class CellState;

NS_Composants::CellState NS_SVC::ConwayRule::getNewCellState(int aliveNeighbors, NS_Composants::CellState state) const{
    switch (state)
    {
    case NS_Composants::CellState::Alive:
        if(aliveNeighbors==2 ||aliveNeighbors ==3){//Si cellule vivante et qu'elle a 2 ou 3 voisins elle reste vivante
            return NS_Composants::CellState::Alive;
        }else{
            return NS_Composants::CellState::Dead;// sinon elle meurt
        }
        break;
    
    case NS_Composants::CellState::Dead:

        if(aliveNeighbors ==3){

            return NS_Composants::CellState::Alive;//Si la cellule morte a exactement 3 voisins elle devient vivante
        }else{
            return NS_Composants::CellState::Dead;//sinon elle meurt
        }
        break;
        default://Au cas ou meme si c est pas vraiment utile (état par défaut = mort)
            return NS_Composants::CellState::Dead;
    }
    
}