#pragma once
#include <string>
#include "ClFichier.hpp"

namespace NS_Composants { class ClFichier; }

namespace NS_SVC
{
    class serviceFichier
    {
    private:
        NS_Composants::ClFichier* fichier;
        serviceFichier(const serviceFichier&);
        serviceFichier& operator=(const serviceFichier&);

    public:
        serviceFichier(void);
        ~serviceFichier(void);
        std::string lire(const std::string& chemin);
        void ecrire(const NS_Composants::Grid& grid, const std::string& chemin);
    };
}
