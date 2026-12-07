#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>

namespace NS_Composants { class Grid; }

namespace NS_IHM {
    class RenderGrid {
        RenderGrid();
        ~RenderGrid();
        void renderGrid(sf::RenderWindow &window, const NS_Composants::Grid &grid);
    };
}