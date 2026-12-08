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
#include "ConwayRule.hpp"



int main() {


    NS_SVC::GameOfLife gameOfLife = NS_SVC::GameOfLife("fichier.txt");
    NS_IHM::RenderGrid affichage;
    
    sf::RenderWindow window(
        sf::VideoMode(sf::Vector2u(
            static_cast<unsigned int>(gameOfLife.getGrid().getGridWidth() * gameOfLife.getGrid().getCellSize()),
            static_cast<unsigned int>(gameOfLife.getGrid().getGridHeight() * gameOfLife.getGrid().getCellSize())
        )),
        "Game of Life"
    );
    


    sf::Clock clock;
    const sf::Time stepTime = sf::milliseconds(100);
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }


        if (clock.getElapsedTime() >= stepTime) {
            gameOfLife.update();
            clock.restart();
        }

        
        
        window.clear();


        affichage.setRenderGrid(window, gameOfLife.getGrid());

        window.display();


    }
    
    return 0;
}