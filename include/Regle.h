#pragma once
#include "Etat.h"

class Regle{
public:
    virtual const Etat& prochainEtat(const Etat& etat, int voisines) const = 0;
    virtual ~Regle() = default;
};
