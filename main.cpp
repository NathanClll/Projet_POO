#include "Grid.hpp"
#include "BasicGrid.hpp"
#include "Rules.hpp"
#include "ConwayRule.hpp"
#include "Cell.hpp"
#include <SFML/Graphics.hpp>
#include "BasicCell.hpp"
#include <algorithm>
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
    

    int temp_clock= 100;
    sf::Clock clock;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        

    
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)) {
            window.close();
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            temp_clock += 10;
            std::cout << "délai itération : " << temp_clock << std::endl;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            if(temp_clock-10 <1){
                temp_clock =1;
            }else{
                temp_clock-=10;
            }
            std::cout << "délai itération : " << temp_clock << " ms" << std::endl;
        }
        }
        

        if (clock.getElapsedTime() >= sf::milliseconds(temp_clock)) {
            gameOfLife.update();
            clock.restart();
        }

        
        
        window.clear();


        affichage.setRenderGrid(window, gameOfLife.getGrid());

        window.display();


    }
    
    return 0;
}