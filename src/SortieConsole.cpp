#include "SortieConsole.h"
#include <filesystem>
#include <fstream>
#include <iostream>

SortieConsole::SortieConsole(const std::string& dossierSortie) {
    dossier = dossierSortie;
    generation = 1;
    std::filesystem::create_directories(dossier);
}

void SortieConsole::afficher(const Grille& grille) {
    std::string chemin = dossier + "/generation_" + std::to_string(generation) + ".txt";
    std::ofstream fichier(chemin);
    if (!fichier) {
        std::cerr << "Impossible d'ecrire " << chemin << std::endl;
        return;
    }

    fichier << grille.nombreLignes() << " " << grille.nombreColonnes() << std::endl;
    for (int l = 0; l < grille.nombreLignes(); l++) {
        for (int c = 0; c < grille.nombreColonnes(); c++) {
            fichier << grille.cellule(l, c).direEtat().estVivante();
            if (c < grille.nombreColonnes() - 1) {
                fichier << " ";
            }
        }
        fichier << std::endl;
    }

    generation++;
}
