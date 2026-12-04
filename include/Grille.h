#pragma once
#include <vector>
#include "Cellule.h"

class Grille{
private:
    int nbLignes;
    int nbColonnes;
    std::vector<std::vector<Cellule>> cellules;
public:
    Grille(int lignesVoulues,int colonnesVoulues);
    int nombreLignes() const { return nbLignes; }
    int nombreColonnes() const { return nbColonnes; }
    Cellule& cellule(int ligne, int colonne);
    const Cellule& cellule(int ligne, int colonne) const;
    int compterVoisinesVivantes(int ligne, int colonne);
};
