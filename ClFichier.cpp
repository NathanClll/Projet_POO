#include "ClFichier.hpp"
#include <fstream>
#include <stdexcept>
#include <iostream>
#include <string>
#include "Grid.hpp"


std::string NS_Composants::ClFichier::lire(const std::string& chemin)
{
    char c;
    this->message.clear();
    f_in.open(chemin.c_str(), std::ios::in | std::ios::binary);
    
    while (f_in.get(c))
    {
        this->message += c;
    }
    f_in.close();
    return this->message;
}

void NS_Composants::ClFichier::ecrire(const NS_Composants::Grid& grid, const std::string& chemin)
{
    for (int x = 0; x < grid.getGridWidth(); ++x) {
        for (int y = 0; y < grid.getGridHeight(); ++y) {
            if (dynamic_cast<NS_Composants::Cell*>(grid.getCell(x, y))) {
                if(grid.getCell(x, y)->getCellState() == CellState::Alive) {
                    std::string var ="1";
                    std::ofstream flux(chemin.c_str());
                    flux << var;
                    flux.close();       
                } else {
                    std::string var ="0";
                    std::ofstream flux(chemin.c_str());
                    flux << var;
                    flux.close();
                }
                
            } else {
                std::cout << "erreur: la cellule n'est pas de type Cell" << std::endl;
            }
            std::ofstream flux(chemin.c_str());
            flux << "/n";
            flux.close();
        }
        std::cout << std::endl;
    }
}
