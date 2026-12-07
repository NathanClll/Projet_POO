#include "GameOfLife.hpp"
#include "Cell.hpp"
#include "BasicCell.hpp"
#include "Grid.hpp"
#include "BasicGrid.hpp"
#include "RenderGrid.hpp"
#include "Rules.hpp"
#include "ConwayRule.hpp"

NS_SVC::GameOfLife::GameOfLife(){
    rule = new NS_SVC::ConwayRule();
    grid = new NS_Composants::BasicGrid(80, 80);
    grid->initializeGrid();
    renderGrid = new NS_IHM::RenderGrid();
}
NS_SVC::GameOfLife::~GameOfLife()=default;

void NS_SVC::GameOfLife::update() {
    int iteration =0;
    while (iteration < 40) {
        grid->iterationGrid(*rule);
        iteration++;
    }

    
}



