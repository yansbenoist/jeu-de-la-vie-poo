#pragma once
#include "Regle.h"
#include "Morte.h"
#include "Vivante.h"

class RegleConway : public Regle {
public:
    const Etat& prochainEtat(const Etat& etatActuel, int nbVoisinesVivantes) const override;
private:
    Vivante etatVivant;
    Morte etatMort;

};