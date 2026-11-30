#pragma once
#include "Etat.h"

class Vivante : public Etat {
public:
    bool estVivante() const override;
};