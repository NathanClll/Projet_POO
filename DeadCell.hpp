#include <iostream>
#include "Cell.hpp"
#pragma once

class DeadCell : public Cell{
    public :
    DeadCell();
    ~DeadCell() override;
    bool actualiser_etat() override;
};