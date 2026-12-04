#pragma once
#include "Affichage.h"
#include <string>

class SortieConsole : public Affichage {
private:
    std::string dossier;
    int generation;
public:
    SortieConsole(const std::string& dossierSortie);
    void afficher(const Grille& grille) override;
};
