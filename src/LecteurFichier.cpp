#include"LecteurFichier.h"
#include <fstream>
#include"Vivante.h"

Grille LecteurFichier::lireFichier(const std::string& chemin) {
    std::ifstream fichier(chemin);
    int nbLignes;
    int nbColonnes;
    fichier >> nbLignes;
    fichier >> nbColonnes;
    
    Grille grille(nbLignes, nbColonnes);

    for (int l = 0; l < nbLignes; l++) {
        for (int c = 0; c < nbColonnes; c++) {
            int valeur;
            fichier >> valeur;
            if (valeur == 1) {
                grille.cellule(l, c).changerEtat(Vivante::unique());
            }
        }
    }
    return grille;
}