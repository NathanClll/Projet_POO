#include "ServiceFichier.hpp"

NS_SVC::ServiceFichier::ServiceFichier(void){
    this->fichier = new NS_Composants::ClFichier();
}

NS_SVC::ServiceFichier::~ServiceFichier(void){
    delete this->fichier;
}

std::vector<std::string> NS_SVC::ServiceFichier::lire(const std::string& chemin){
    return this->fichier->lire(chemin);
}

void NS_SVC::ServiceFichier::ecrire(const NS_Composants::Grid& grid, const std::string& chemin){
    this->fichier->ecrire(grid, chemin);
}
