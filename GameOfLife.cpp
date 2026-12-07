#include "GameOfLife.hpp"
#include "Cell.hpp"
#include "BasicCell.hpp"
#include "Grid.hpp"
#include "BasicGrid.hpp"
#include "RenderGrid.hpp"
#include "Rules.hpp"

NS_SVC::GameOfLife::GameOfLife()=default;
NS_SVC::GameOfLife::~GameOfLife()=default;

void NS_SVC::GameOfLife::update() {
    int iteration =0;
    while (iteration < 40) {
        grid->iterationGrid(*rule);
        iteration++;
    }

    
}



