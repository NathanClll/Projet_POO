#include "ClFichier.hpp"
#include <fstream>
#include <stdexcept>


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

void NS_Composants::ClFichier::ecrire(const std::string& texte, const std::string& chemin) const
{
    std::ofstream flux(chemin.c_str(), std::ios::out | std::ios::binary );
    flux << texte;
    flux.close();
}
