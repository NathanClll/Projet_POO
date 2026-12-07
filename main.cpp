#include "Grid.hpp"
#include "BasicGrid.hpp"
#include "Rules.hpp"
#include "ConwayRule.hpp"
#include "Cell.hpp"
#include "BasicCell.hpp"
#include <vector>
#include <optional>
#include <ctime>
#include <cstdlib>
#include <iostream>


int main() {
    NS_Composants::BasicGrid grid(10, 10);
    grid.initializeGrid();
    grid.iterationGrid(NS_SVC::ConwayRule());
    return 0;
}