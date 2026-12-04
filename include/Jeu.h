#pragma once
#include "Grille.h"

class Jeu {
private:
Grille grille;
public:
    bool avancerTour();
    const Grille& lireGrille() const;
    Jeu(const Grille& grilleInitiale);
};
