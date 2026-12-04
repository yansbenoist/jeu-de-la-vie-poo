#pragma once

#include "Affichage.h"
#include <SFML/Graphics.hpp>

class SortieGraphique : public Affichage {
private:
    sf::RenderWindow fenetre;

public:
    SortieGraphique(int lignes, int colonnes);
    void afficher(const Grille& grille);
    bool traiterEvenements();
};