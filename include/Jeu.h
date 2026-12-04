#pragma once
#include "Grille.h"
#include "Regle.h"

class Jeu {
private:
    Grille grille;
    const Regle& regle;
public:
    Jeu(const Grille& grilleInitiale, const Regle& regleChoisie);
    bool avancerTour();
    const Grille& lireGrille() const;
};
