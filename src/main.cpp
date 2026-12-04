#include "Jeu.h"
#include "LecteurFichier.h"
#include "RegleConway.h"
#include "SortieConsole.h"
#include "SortieGraphique.h"

#include <filesystem>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Utilisation : " << argv[0]
                  << " <fichier> [nombre de tours] [console|graphique] [delai en ms]" << std::endl;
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

    std::string mode = "console";
    if (argc >= 4) {
        mode = argv[3];
    }
    if (mode != "console" && mode != "graphique") {
        std::cerr << "Mode inconnu : " << mode << " (console ou graphique)" << std::endl;
        return 1;
    }

    LecteurFichier lecteur;
    Grille grille = lecteur.lireFichier(chemin);
    RegleConway regle;

    if (mode == "graphique") {
        int delaiMs = 300;
        if (argc >= 5) {
            delaiMs = std::stoi(argv[4]);
        }

        SortieGraphique sortie(grille.nombreLignes(), grille.nombreColonnes(), delaiMs);
        Jeu jeu(grille, regle, sortie);

        sortie.afficher(jeu.lireGrille());
        int toursJoues = jeu.lancerPartie(nombreToursMax);
        std::cout << toursJoues << " generation(s) affichee(s)" << std::endl;
        sortie.attendreFermeture();
        return 0;
    }

    SortieConsole sortie(chemin + "_out");
    Jeu jeu(grille, regle, sortie);

    int toursJoues = jeu.lancerPartie(nombreToursMax);
    std::cout << toursJoues << " generation(s) ecrite(s) dans " << chemin << "_out" << std::endl;
    return 0;
}
