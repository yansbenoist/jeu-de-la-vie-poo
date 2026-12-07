#include"LecteurFichier.h"
#include <fstream>
#include <stdexcept>
#include"Vivante.h"

Grille LecteurFichier::lireFichier(const std::string& chemin) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
    }

    int nbLignes;
    int nbColonnes;
    fichier >> nbLignes;
    fichier >> nbColonnes;
    if (!fichier || nbLignes <= 0 || nbColonnes <= 0) {
        throw std::runtime_error("Premiere ligne invalide : il faut deux nombres positifs (lignes colonnes)");
    }

    Grille grille(nbLignes, nbColonnes);

    for (int l = 0; l < nbLignes; l++) {
        for (int c = 0; c < nbColonnes; c++) {
            int valeur;
            fichier >> valeur;
            if (!fichier || (valeur != 0 && valeur != 1)) {
                throw std::runtime_error("Case (" + std::to_string(l) + ", " + std::to_string(c)
                                         + ") manquante ou invalide : il faut un 0 ou un 1");
            }
            if (valeur == 1) {
                grille.cellule(l, c).changerEtat(Vivante::unique());
            }
        }
    }
    return grille;
}
