#include "Jeu.h"
#include "LecteurFichier.h"
#include "RegleConway.h"
#include "SortieConsole.h"
#include "SortieGraphique.h"

#include <iostream>
#include <stdexcept>
#include <string>

bool lireEntier(const std::string& texte, int minimum, int& resultat) {
    try {
        std::size_t caracteresLus = 0;
        int valeur = std::stoi(texte, &caracteresLus);
        if (caracteresLus != texte.size() || valeur < minimum) {
            return false;
        }
        resultat = valeur;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Utilisation : " << argv[0]
                  << " <fichier> [nombre de tours] [console|graphique] [delai en ms]" << std::endl;
        return 1;
    }

    std::string chemin = argv[1];

    int nombreToursMax = 100;
    if (argc >= 3 && !lireEntier(argv[2], 1, nombreToursMax)) {
        std::cerr << "Nombre de tours invalide : " << argv[2] << " (entier de 1 ou plus)" << std::endl;
        return 1;
    }

    std::string mode = "console";
    if (argc >= 4) {
        mode = argv[3];
    }
    if (mode != "console" && mode != "graphique") {
        std::cerr << "Mode inconnu : " << mode << " (console ou graphique)" << std::endl;
        return 1;
    }

    int delaiMs = 300;
    if (argc >= 5 && !lireEntier(argv[4], 0, delaiMs)) {
        std::cerr << "Delai invalide : " << argv[4] << " (entier de 0 ou plus, en ms)" << std::endl;
        return 1;
    }

    LecteurFichier lecteur;
    Grille grille(1, 1);
    try {
        grille = lecteur.lireFichier(chemin);
    } catch (const std::runtime_error& erreur) {
        std::cerr << erreur.what() << std::endl;
        return 1;
    }

    RegleConway regle;

    if (mode == "graphique") {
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
