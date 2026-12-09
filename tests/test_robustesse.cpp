#include "LecteurFichier.h"                                               // On teste la lecture des fichiers

#include <iostream>                                                       // Écrire les résultats
#include <stdexcept>                                                      // Pour runtime_error
#include <string>                                                         // Le texte

int echecs = 0;                                                           // Nombre de tests ratés

// Vérifie que la lecture du fichier est refusée avec une erreur claire.
void testerRefus(const std::string& nom, const std::string& chemin) {     // Le fichier doit être refusé
    LecteurFichier lecteur;                                               // Lecteur de fichiers
    try {                                                                 // On essaie de lire
        lecteur.lireFichier(chemin);                                      // Doit lancer une erreur
        std::cout << "ECHEC  " << nom << " (fichier accepte)\n";          // Pas d'erreur : test raté
        echecs++;                                                         // Un échec de plus
    } catch (const std::runtime_error& erreur) {                          // Erreur lancée : c'est voulu
        std::cout << "OK     " << nom << " -> " << erreur.what() << "\n";  // OK avec le message d'erreur
    }                                                                     // Fin du try/catch
}                                                                         // Fin de testerRefus

int main() {                                                              // Programme des tests de robustesse
    testerRefus("fichier introuvable", "tests/donnees/n_existe_pas.txt");  // Fichier qui n'existe pas
    testerRefus("taille qui n'est pas un nombre", "tests/donnees/invalide_taille.txt");  // Première ligne invalide
    testerRefus("valeur differente de 0 et 1", "tests/donnees/invalide_valeur.txt");  // Case ni 0 ni 1
    testerRefus("grille incomplete", "tests/donnees/invalide_incomplet.txt");  // Cases manquantes

    if (echecs > 0) {                                                     // Si un test a raté
        std::cerr << echecs << " test(s) en echec.\n";                    // Nombre d'échecs
        return 1;                                                         // Arrêt avec erreur
    }                                                                     // Fin du if
    std::cout << "Tous les tests de robustesse passent.\n";               // Tout est bon
    return 0;                                                             // Fin sans erreur
}                                                                         // Fin du main
