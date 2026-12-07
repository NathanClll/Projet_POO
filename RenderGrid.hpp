#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Grid.hpp"

namespace NS_Composants { class Grid; }

namespace NS_IHM {
    class RenderGrid {
        public:
        RenderGrid();
        ~RenderGrid();
        void setRenderGrid(sf::RenderWindow &window, const NS_Composants::Grid &grid);
    };
}