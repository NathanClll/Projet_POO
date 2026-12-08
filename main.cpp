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
#include "ServiceFichier.hpp"
#include "ClFichier.hpp"
#include <cassert>
#include <fstream>

void testerGrille(const std::string& fichier, int iterations) {
    NS_SVC::GameOfLife jeu(fichier);

    for (int i = 0; i < iterations; i++) {
        jeu.update();
    }

    NS_Composants::ClFichier lecteur;
    std::string grilleInitiale = lecteur.lire_resultat(fichier);        // la grille du fichier d'entree
    std::string grilleFinale   = lecteur.lire_resultat("resultat.txt"); // la grille apres les iterations

    assert(grilleFinale == grilleInitiale);
    std::cout << "Test réussi " << fichier << " : identique apres " << iterations << " iterations" << std::endl << std::endl;
}



int main() {

    testerGrille("1.txt", 2);       // oscillateur de periode 2
    testerGrille("2.txt", 10);      // les 4 coins forment un bloc sur le tore
    testerGrille("3.txt", 10);           // forme stable
    testerGrille("4.txt", 2);  // oscillateur a cheval sur le bord
    testerGrille("5.txt", 10);         // oscillateur de periode 2
    testerGrille("6.txt", 10);           // forme stable

    std::cout << "Tous les tests sont passes." << std::endl;


    std::string fichier_source;
    std::cout<<"Entrer le chemin du fichier (Ici, seulement {nom_du_fichier}.txt marche) : "<<std::endl;
    std::cin>>fichier_source;

    NS_SVC::GameOfLife gameOfLife = NS_SVC::GameOfLife(fichier_source);
    NS_IHM::RenderGrid affichage;
    std::cout<<"Faire flèche du haut pour ralentir le temps entre chaque itération et flèche du bas pour l'accélérer ! "<<std::endl;
    sf::RenderWindow window(
        sf::VideoMode(sf::Vector2u(
            static_cast<unsigned int>(gameOfLife.getGrid().getGridWidth() * gameOfLife.getGrid().getCellSize()),
            static_cast<unsigned int>(gameOfLife.getGrid().getGridHeight() * gameOfLife.getGrid().getCellSize())
        )),
        "Game of Life"
    );
    

    int temp_clock= 100;//temps de base entre chaque itération
    sf::Clock clock;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close(); //fermer la simulation
            }
        

    
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)) {
            window.close(); // fermer la simulation si on appuie sur la touche Q
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            temp_clock += 10; // Augmenter le temps entre chaque itération
            std::cout << "délai itération : " << temp_clock << std::endl;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            if(temp_clock-10 <1){ // réduire le temps entre chaque itération(limité à 1ms)
                temp_clock =1;
            }else{
                temp_clock-=10;
            }
            std::cout << "délai itération : " << temp_clock<< std::endl;
        }
        }
        

        if (clock.getElapsedTime() >= sf::milliseconds(temp_clock)) {
            gameOfLife.update(); //update la grille à chaque fois que le temps est écoulé
            clock.restart();//redémarre le timer
        }

        
        
        window.clear();


        affichage.setRenderGrid(window, gameOfLife.getGrid());//affichage de la nouvelle grille

        window.display();


    }

    

    return 0;
    

}