#include "RenderGrid.hpp"
#include "Cell.hpp"
#include "Grid.hpp"
#include "BasicGrid.hpp"

namespace NS_Composants { class Grid; }

NS_IHM::RenderGrid::RenderGrid() = default;

NS_IHM::RenderGrid::~RenderGrid() = default;


void NS_IHM::RenderGrid:: setRenderGrid(sf::RenderWindow &window, const NS_Composants::Grid &grid) {
    window.clear();
    sf::RectangleShape cell(sf::Vector2f(
        static_cast<float>(grid.getCellSize()) - 1.0f,
        static_cast<float>(grid.getCellSize()) - 1.0f
    ));

    for (int x = 0; x < grid.getGridWidth(); ++x) {
        for (int y = 0; y < grid.getGridHeight(); ++y) {
            if (grid.getCell(x, y)->getCellState()==NS_Composants::CellState::Alive) {
                cell.setPosition(sf::Vector2f(//créer un carré blanc que si la cellule est vivant
                    static_cast<float>(x * grid.getCellSize()),
                    static_cast<float>(y * grid.getCellSize())
                ));
                window.draw(cell);
            }
        }
    }
    window.display();
}