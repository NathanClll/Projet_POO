#include <iostream>
#pragma once

class Cell{
    public :
    Cell() = default;
    virtual ~Cell() = default;
    virtual bool actualiser_etat() = 0;
};