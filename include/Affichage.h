#pragma once
#include "Grille.h"

class Affichage {
public:
    virtual void afficher(const Grille& grille) = 0;
    virtual ~Affichage() = default;
};
