#include "GameOfLife.hpp"
#include "Cell.hpp"
#include "BasicCell.hpp"
#include "DonutGrid.hpp"
#include "Grid.hpp"
#include "BasicGrid.hpp"
#include "RenderGrid.hpp"
#include "Rules.hpp"
#include "ConwayRule.hpp"
#include "ServiceFichier.hpp"
#include <iostream>
#include <string>
#include <vector>

NS_SVC::GameOfLife::GameOfLife(){
    rule = new NS_SVC::ConwayRule();
    fichier = new NS_SVC::ServiceFichier();
    grid = new NS_Composants::BasicGrid(120, 120);
    grid->initializeGrid();
    renderGrid = new NS_IHM::RenderGrid();
}
NS_SVC::GameOfLife::GameOfLife(std::string chemin) {
    fichier = new NS_SVC::ServiceFichier();
    std::vector<std::string> message = NS_SVC::ServiceFichier().lire(chemin);
    if (message.size() < 4) {
        std::cout << "Erreur : Pas de fichiers correctes (" << message.size() << " lignes lues)" << std::endl;
        return;
    }
    
    if(message[0] == "Conway"){
        rule = new NS_SVC::ConwayRule();
    }
    if(message[1] == "BasicGrid"){
        int width_ = std::stoi(message[2]);
        int height_ =  std::stoi(message[3]);
        grid = new NS_Composants::BasicGrid(width_,height_);
    }else if (message[1] == "DonutGrid") {
        int width_ = std::stoi(message[2]);
        int height_ =  std::stoi(message[3]);
        grid = new NS_Composants::DonutGrid(width_,height_);
    }else{
        std::cout << "Erreur : grille incorrecte (" << message[1] << ")" << std::endl;
        return;
    }
    grid->initializeGrid();
    renderGrid = new NS_IHM::RenderGrid();
    if (this->grid == nullptr || this->rule == nullptr) {
        std::cout << "Erreur : Échec de création du jeu (rule ou grid est NULL)" << std::endl;
    }
    
}
NS_SVC::GameOfLife::~GameOfLife()=default;

void NS_SVC::GameOfLife::update() {

    grid->iterationGrid(*rule);
    fichier->ecrire(*grid,"resultat.txt");
    
}



