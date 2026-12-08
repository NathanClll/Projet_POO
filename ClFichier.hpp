#pragma once
#include <string>
#include <fstream>
#include <vector>
#include "Grid.hpp"

namespace NS_Composants
{
    class ClFichier {
    private:
        std::vector<std::string> message;
        std::ifstream f_in;
        std::ofstream f_out;
    public:
        std::vector<std::string> lire(const std::string& chemin);
        std::string lire_resultat(const std::string& chemin);
        void ecrire(const NS_Composants::Grid& grid, const std::string& chemin);
    };
}
