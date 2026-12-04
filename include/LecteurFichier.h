#pragma once
#include"Grille.h"
#include <string>

class LecteurFichier{
public:
    Grille lireFichier(const std::string& chemin);
};