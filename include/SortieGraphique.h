#pragma once
#include "Affichage.h"
#include <SFML/Graphics.hpp>

class SortieGraphique : public Affichage {
private:
    sf::RenderWindow fenetre;
    int delaiMs;
    int tailleCase;
    void traiterEvenements();
public:
    SortieGraphique(int lignes, int colonnes, int delaiChoisiMs);
    void afficher(const Grille& grille) override;
    void attendreFermeture();
};
