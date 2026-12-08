#include "ClFichier.hpp"
#include <fstream>
#include <stdexcept>
#include <iostream>
#include <string>
#include <vector>

#include "Grid.hpp"


std::vector<std::string> NS_Composants::ClFichier::lire(const std::string& chemin)
{
    char c;
    this->message.resize(4);
    for(int i = 0; i < 4; ++i) {
        this->message[i].clear();
    }
    f_in.open(chemin.c_str(), std::ios::in | std::ios::binary);
    int i = 0;
    while( i != 4){
        while (f_in.get(c)&& c != '\r')
    {
        if (c == '\r') {
            continue;
        }
        if (c == '\n') {
            i++;
            continue;
        }else{
            this->message[i] += c;
        }
        
    }
    i++;
    }
    for(int i= 0;i<4;i++){
        std::cout<<message[i]<<std::endl;
    }
    
    f_in.close();
    return this->message;
}

void NS_Composants::ClFichier::ecrire(const NS_Composants::Grid& grid, const std::string& chemin)
{
    f_out.open(chemin.c_str(), std::ios::out | std::ios::trunc);
    for (int y = 0; y < grid.getGridHeight(); ++y) {
        for (int x = 0; x < grid.getGridWidth(); ++x) {
            const NS_Composants::Cell* cell = grid.getCell(x, y);
            if (cell != nullptr && cell->getCellState() == NS_Composants::CellState::Alive) {
                f_out << '1';
            } else {
                f_out << '0';
            }
        }
        f_out << '\n';
    }

    f_out.close();
}
