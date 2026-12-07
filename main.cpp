#include "Grid.hpp"
#include "BasicGrid.hpp"
#include "Rules.hpp"
#include "ConwayRule.hpp"
#include "Cell.hpp"
#include "BasicCell.hpp"
#include "GameOfLife.hpp"
#include <vector>
#include <optional>
#include <ctime>
#include <cstdlib>
#include <iostream>


int main() {
    NS_SVC::GameOfLife gameOfLife;
    
    sf::RenderWindow window(
        sf::VideoMode(sf::Vector2u(
            static_cast<unsigned int>(gameOfLife.getGrid().getGridWidth() * gameOfLife.getGrid().getCellSize()),
            static_cast<unsigned int>(gameOfLife.getGrid().getGridHeight() * gameOfLife.getGrid().getCellSize())
        )),
        "Game of Life"
    );
    

    
    gameOfLife.getGrid().initializeGrid();


    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        gameOfLife.update();
        std::cout << "Iteration completed." << std::endl;

        NS_IHM::RenderGrid affichage;
        
        
        window.clear();

        affichage.setRenderGrid(window, gameOfLife.getGrid());

        window.display();
        
        sf::sleep(sf::milliseconds(10000));


    }
    
    return 0;
}