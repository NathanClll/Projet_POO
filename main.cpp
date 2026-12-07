#include <SFML/Graphics.hpp>
#include "Cell.hpp"
#include "Grid.hpp"
#include "BasicGrid.hpp"
#include "RenderGrid.hpp"
#include "GameOfLife.hpp"
#include <vector>
#include <optional>
#include <ctime>
#include <cstdlib>
#include <iostream>
#include "ConwayRule.hpp"



int main() {
    NS_Composants::BasicGrid grid(80, 80);
    
   

    sf::RenderWindow window(
        sf::VideoMode(sf::Vector2u(
            static_cast<unsigned int>(grid.getGridWidth() * grid.getCellSize()),
            static_cast<unsigned int>(grid.getGridHeight() * grid.getCellSize())
        )),
        "Game of Life"
    );
    

    
    grid.initializeGrid();

    NS_SVC::GameOfLife game;

    game.update();


    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        NS_IHM::RenderGrid affichage;
        
        
        window.clear();

        affichage.setRenderGrid(window, grid);

        window.display();
        
        sf::sleep(sf::milliseconds(1000));

    }

    return 0;
}