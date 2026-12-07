#include "ServiceFichier.hpp"

NS_SVC::serviceFichier::serviceFichier(void){
    this->fichier = new NS_Composants::ClFichier();
}

NS_SVC::serviceFichier::~serviceFichier(void){
    delete this->fichier;
}

std::string NS_SVC::serviceFichier::lire(const std::string& chemin){
    return this->fichier->lire(chemin);
}

void NS_SVC::serviceFichier::ecrire(const std::string& texte, const std::string& chemin){
    this->fichier->ecrire(texte, chemin);
}
