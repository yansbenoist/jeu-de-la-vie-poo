#pragma once
#include "Affichage.h"
#include "Grille.h"
#include "Regle.h"

class Jeu {
private:
    Grille grille;
    const Regle& regle;
    Affichage& affichage;
public:
    Jeu(const Grille& grilleInitiale, const Regle& regleChoisie, Affichage& affichageChoisi);
    bool avancerTour();
    int lancerPartie(int nombreToursMax);
    const Grille& lireGrille() const;
};
