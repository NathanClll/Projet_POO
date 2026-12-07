#pragma once
#include <string>
#include <fstream>

namespace NS_Composants
{
    class ClFichier {
    private:
        std::string message;
        std::ifstream f_in;
        std::ofstream f_out;
    public:
        std::string lire(const std::string& chemin);
        void ecrire(const std::string& texte, const std::string& chemin) const;
    };
}
