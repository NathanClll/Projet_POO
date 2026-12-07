#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>

namespace NS_Composants { class Grid; }
namespace NS_IHM { class RenderGrid; }
namespace NS_SVC { class ServiceFichier; }
namespace NS_SVC { class Rules; }

namespace NS_SVC {
    class GameOfLife {
        private:
            NS_SVC::ServiceFichier* fichier;
            NS_Composants::Grid* grid;
            NS_IHM::RenderGrid* renderGrid;
            NS_SVC::Rules* rule;
        public:
            GameOfLife();
            ~GameOfLife();
            void update();
            NS_Composants::Grid getGrid() const ;
            NS_IHM::RenderGrid getRenderGrid();
            NS_SVC::Rules* getRule() const;
        };
    }