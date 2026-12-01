#pragma once
#include "Etat.h"

class Regle{
public:
    virtual const Etat& prochainEtat(const Etat& etatActuel, int nbVoisinesVivantes) const = 0;
    virtual ~Regle() = default;
};
