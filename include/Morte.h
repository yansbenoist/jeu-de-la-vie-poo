#pragma once
#include "Etat.h"

class Morte : public Etat {
public:
    bool estVivante() const override;
    static const Morte& unique();
};