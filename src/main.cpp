#include "Jeu.h"
#include "LecteurFichier.h"
#include "RegleConway.h"
#include "SortieConsole.h"

#include <filesystem>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Utilisation : " << argv[0] << " <fichier> [nombre de tours]" << std::endl;
        return 1;
    }

    std::string chemin = argv[1];
    if (!std::filesystem::exists(chemin)) {
        std::cerr << "Fichier introuvable : " << chemin << std::endl;
        return 1;
    }

    int nombreToursMax = 100;
    if (argc >= 3) {
        nombreToursMax = std::stoi(argv[2]);
    }

    LecteurFichier lecteur;
    Grille grille = lecteur.lireFichier(chemin);

    RegleConway regle;
    SortieConsole sortie(chemin + "_out");
    Jeu jeu(grille, regle, sortie);

    int toursJoues = jeu.lancerPartie(nombreToursMax);
    std::cout << toursJoues << " generation(s) ecrite(s) dans " << chemin << "_out" << std::endl;
    return 0;
}
