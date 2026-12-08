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
    this->message.resize(5);//force 5 cases dans le vector

    f_in.open(chemin.c_str(), std::ios::in | std::ios::binary);
    int i = 0;
    
    while (i < 5 && f_in.get(c))//Conditions d'arrêt
    {
        if (i<4){//Condition pour récupérer les 4 attibuts (règle, grille, width et heigth)
            if (c == '\n') {//Condition pour changer d'attribut
                i++;
                continue;
            }else{//Ajout dans message de i chaque caractères
                this->message[i] += c;
            }
        }else if(c == '0'||c == '1'){//si i<4 faux ça peux que être i = 4 donc on ajoute tout les élément restants égale à 0 ou 1 dans message[4]
            this->message[4] += c;//On pourrait rajoute c==2 pour mettre une cellule bloquer(qui ne change pas d'état)
        }
    }
    
    for(int i= 0;i<4;i++){//affiche tout sauf la grille pour pas avoir de problème si y en a pas
        std::cout<<message[i]<<std::endl;
    }
    
    f_in.close();
    return this->message;
}

std::string NS_Composants::ClFichier::lire_resultat(const std::string& chemin){
    //méthode qui permet de lire un fichier résultat(utiliser pour les assertions)
    char c;
    std::string message_res;

    f_in.open(chemin.c_str(), std::ios::in | std::ios::binary);
    
    while (f_in.get(c))
    {
        if(c == '0'||c == '1'){
            message_res += c;
        }
    }
    return message_res;
}



void NS_Composants::ClFichier::ecrire(const NS_Composants::Grid& grid, const std::string& chemin)
{//on écrit dans la grille 
    f_out.open(chemin.c_str(), std::ios::out | std::ios::trunc);//On écrase le fichier précédent (0 octets)
    for (int y = 0; y < grid.getGridHeight(); ++y) {
        for (int x = 0; x < grid.getGridWidth(); ++x) {
            const NS_Composants::Cell* cell = grid.getCell(x, y);
            if (cell != nullptr && cell->getCellState() == NS_Composants::CellState::Alive) {
                f_out << '1';//si cellule vivante on met 1 sinon 0
            } else {
                f_out << '0';
            }
        }
        f_out << '\n';
    }

    f_out.close();
}
