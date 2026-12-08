#pragma once
#include <string>
#include <vector>
#include "ClFichier.hpp"

namespace NS_Composants { class ClFichier; }

namespace NS_SVC
{
    class ServiceFichier
    {
    private:
        NS_Composants::ClFichier* fichier;
        ServiceFichier(const ServiceFichier&);
        ServiceFichier& operator=(const ServiceFichier&);

    public:
        ServiceFichier(void);
        ~ServiceFichier(void);
        std::vector<std::string> lire(const std::string& chemin);
        void ecrire(const NS_Composants::Grid& grid, const std::string& chemin);
    };
}
