#pragma once
#include "Regle.h"
#include "Morte.h"
#include "Vivante.h"

class RegleConway : public Regle {
public:
    const Etat& prochainEtat(const Etat& etat, int voisines) const override;
private:
    Vivante vivante;
    Morte morte;

};