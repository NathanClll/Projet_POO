#include "RenderGrid.hpp"
#include "Cell.hpp"
#include "Grid.hpp"

namespace NS_Composants { class Grid; }

NS_IHM::RenderGrid::RenderGrid() = default;

NS_IHM::RenderGrid::~RenderGrid() = default;


void NS_IHM::RenderGrid::renderGrid(sf::RenderWindow &window, const NS_Composants::Grid &grid) {
    window.clear();
    sf::RectangleShape cell(sf::Vector2f(
        static_cast<float>(cellSize) - 1.0f,
        static_cast<float>(cellSize) - 1.0f
    ));

    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            if (dynamic_cast<AliveCell*>(grid[x][y])) {
                cell.setPosition(sf::Vector2f(
                    static_cast<float>(x * cellSize),
                    static_cast<float>(y * cellSize)
                ));
                window.draw(cell);
            }
        }
    }
    window.display();
}