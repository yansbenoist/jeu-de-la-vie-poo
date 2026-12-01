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
    Cellule& cellule(int ligne, int colonne);
    int compterVoisinesVivantes(int ligne, int colonne);
};
