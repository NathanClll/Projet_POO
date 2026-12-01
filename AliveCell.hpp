#include <iostream>
#include "Cell.hpp"
#pragma once

class AliveCell : public Cell{
    public :
    AliveCell();
    ~AliveCell() override;
    bool actualiser_etat() override;
};