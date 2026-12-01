#include <SFML/Graphics.hpp>
#include "Cell.hpp"
#include "AliveCell.hpp"
#include "DeadCell.hpp"
#include "Map.hpp"
#include <vector>
#include <optional>
#include <ctime>
#include <cstdlib>
#include <iostream>


int main() {
    Map map(10, 80, 80);

    sf::RenderWindow window(
        sf::VideoMode(sf::Vector2u(
            static_cast<unsigned int>(map.getGridWidth() * map.getCellSize()),
            static_cast<unsigned int>(map.getGridHeight() * map.getCellSize())
        )),
        "Game of Life"
    );

    
    map.initializeGrid();

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        map.renderGrid(window);

        sf::sleep(sf::milliseconds(100));
    }

    return 0;
}