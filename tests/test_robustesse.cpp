#include "LecteurFichier.h"

#include <iostream>
#include <stdexcept>
#include <string>

int echecs = 0;

// Vérifie que la lecture du fichier est refusée avec une erreur claire.
void testerRefus(const std::string& nom, const std::string& chemin) {
    LecteurFichier lecteur;
    try {
        lecteur.lireFichier(chemin);
        std::cout << "ECHEC  " << nom << " (fichier accepte)\n";
        echecs++;
    } catch (const std::runtime_error& erreur) {
        std::cout << "OK     " << nom << " -> " << erreur.what() << "\n";
    }
}

int main() {
    testerRefus("fichier introuvable", "tests/donnees/n_existe_pas.txt");
    testerRefus("taille qui n'est pas un nombre", "tests/donnees/invalide_taille.txt");
    testerRefus("valeur differente de 0 et 1", "tests/donnees/invalide_valeur.txt");
    testerRefus("grille incomplete", "tests/donnees/invalide_incomplet.txt");

    if (echecs > 0) {
        std::cerr << echecs << " test(s) en echec.\n";
        return 1;
    }
    std::cout << "Tous les tests de robustesse passent.\n";
    return 0;
}
