#include "Jeu.h"
#include "LecteurFichier.h"
#include "RegleConway.h"
#include "SortieConsole.h"

#include <filesystem>
#include <iostream>
#include <string>
#include "SortieGraphique.h"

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
    
    if (argc >= 4 && std::string(argv[3]) == "graphique") {
    SortieGraphique sortie(grille.nombreLignes(), grille.nombreColonnes());
    Jeu jeu(grille, regle, sortie);

    sortie.afficher(jeu.lireGrille());
    sf::Clock chrono;
    const sf::Time delai = sf::milliseconds(300);
    int toursJoues = 0;
    bool changement = true;

    while (sortie.traiterEvenements()) {
        if (changement && toursJoues < nombreToursMax &&
            chrono.getElapsedTime() >= delai) {
            changement = jeu.avancerTour();
            ++toursJoues;
            sortie.afficher(jeu.lireGrille());
            chrono.restart();
        }

        sf::sleep(sf::milliseconds(10));
    }

    return 0;
}



    SortieConsole sortie(chemin + "_out");
    Jeu jeu(grille, regle, sortie);

    int toursJoues = jeu.lancerPartie(nombreToursMax);
    std::cout << toursJoues << " generation(s) ecrite(s) dans " << chemin << "_out" << std::endl;
    return 0;
}
