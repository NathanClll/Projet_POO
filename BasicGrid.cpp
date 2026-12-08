#include <iostream>
#include <vector>
#include "BasicGrid.hpp"
#include "Rules.hpp"
#include "Cell.hpp"
#include "BasicCell.hpp"
#include <ctime>



NS_Composants::BasicGrid::BasicGrid(int gridHeight, int gridWidth) : Grid(gridHeight, gridWidth) {}

void NS_Composants::BasicGrid::initializeGrid() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    currentGrid.resize(gridWidth, std::vector<Cell*>(gridHeight, nullptr));

    nextGrid.resize(gridWidth, std::vector<NS_Composants::CellState>(gridHeight, NS_Composants::CellState::Dead));

    
    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            int k = std::rand() % 2;//Cellule random 0 = vivant et 1 = mort
            switch (k)
            {
            case 0:
                currentGrid[x][y] = new BasicCell(NS_Composants::CellState::Alive, 0); 
                break;
            
            case 1:
                currentGrid[x][y] = new BasicCell(NS_Composants::CellState::Dead, 0); 
                break;
            }
        }
             
        }
        for (int x = 0; x < gridWidth; ++x) {
            for (int y = 0; y < gridHeight; ++y) {
                currentGrid[x][y]->setAliveNeighborCount(getAliveNeighbor(x, y)); // Ici on met à jour le nombre de voisins vivants pour chaque cellule après l'initialisation de la grille
            }
        }
}

void NS_Composants::BasicGrid::initializeGrid(const std::string& gridInfo) {
    currentGrid.resize(gridWidth, std::vector<Cell*>(gridHeight, nullptr));
    nextGrid.resize(gridWidth, std::vector<NS_Composants::CellState>(gridHeight, NS_Composants::CellState::Dead));

    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            char cellChar = gridInfo[y * gridWidth + x];//Permet de récupérer dans le bonne ordre chaque élément de la grille du fichier
            if (cellChar == '1') {
                currentGrid[x][y] = new BasicCell(NS_Composants::CellState::Alive, 0);
            } else {
                currentGrid[x][y] = new BasicCell(NS_Composants::CellState::Dead, 0);
            }
        }
    }

    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            currentGrid[x][y]->setAliveNeighborCount(getAliveNeighbor(x, y));
        }
    }
}

void NS_Composants::BasicGrid::iterationGrid(const NS_SVC::Rules &rule) {
    for (int x = 0; x < gridWidth; ++x) {// on creer nextGrid avec les nouveau état des cellule
        for (int y = 0; y < gridHeight; ++y) {
            NS_Composants::CellState currentState = currentGrid[x][y]->getCellState();
            NS_Composants::CellState newState = rule.getNewCellState(currentGrid[x][y]->getAliveNeighborCount(), currentState);

            nextGrid[x][y] = newState;
        }
    }
    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            if (currentGrid[x][y]->getCellState() != nextGrid[x][y]) {//On modifie l'état si il est différent de l'actuelle
                currentGrid[x][y]->setCellState(nextGrid[x][y]);
            }
        }
    }
    for (int x = 0; x < gridWidth; ++x) {//On compte de nouveaus les voisins
         for (int y = 0; y < gridHeight; ++y) {
            int neighborCount = getAliveNeighbor(x, y);
            currentGrid[x][y]->setAliveNeighborCount(neighborCount);
        }//On a 3 double boucle car on a besoin de faire 1 par 1 afin d'éviter que l'état ne change avant que toute les cellule n'ai changé
    }
}

int NS_Composants::BasicGrid::getCellSize() const {
    return cellSize;
}

int NS_Composants::BasicGrid::getGridWidth() const {
    return gridWidth;
}

int NS_Composants::BasicGrid::getGridHeight() const {
    return gridHeight;
}

NS_Composants::Cell* NS_Composants::BasicGrid::getCell(int x, int y) const {
    return currentGrid[x][y];
}

const std::vector<std::vector<NS_Composants::Cell*>>& NS_Composants::BasicGrid::getGrid() const {
    return currentGrid;
}

int NS_Composants::BasicGrid::getAliveNeighbor(int x, int y) const {
    int aliveNeighbors = 0;
    for (std::size_t i = 0; i < neighbor.size(); i++) {
        if (x+std::get<0>(neighbor[i]) >= 0 && x+std::get<0>(neighbor[i]) < gridWidth && y+std::get<1>(neighbor[i]) >= 0 && y+std::get<1>(neighbor[i]) < gridHeight) {
            if (currentGrid[x+std::get<0>(neighbor[i])][y+std::get<1>(neighbor[i])]->getCellState() == NS_Composants::CellState::Alive) {
                aliveNeighbors++;//Ajoute que si x et y sont compris entre  et la taille de la grille-1
            }
        }
    }
    return aliveNeighbors;
}
