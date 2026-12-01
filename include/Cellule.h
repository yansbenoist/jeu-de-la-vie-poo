#pragma once
#include "Etat.h"

class Cellule {
public: 
    Cellule(const Etat& etatDepart);
    const Etat& direEtat() const;
    void changerEtat(const Etat& nouvelEtat);
private:
    const Etat* etat;

};