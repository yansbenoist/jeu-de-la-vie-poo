#include "LecteurFichier.h"                                               // On donne accès au compilateur à LecteurFichier.h, parce qu'on teste la lecture des fichiers.

#include <iostream>                                                       // On donne accès à la bibliothèque iostream, pour écrire les résultats des tests dans la console.
#include <stdexcept>                                                      // On donne accès à la bibliothèque stdexcept, pour attraper l'erreur runtime_error.
#include <string>                                                         // On donne accès à la bibliothèque string (le texte en C++).

int echecs = 0;                                                           // Variable globale (visible dans tout le fichier) qui compte le nombre de tests ratés. Elle démarre à 0.

// Vérifie que la lecture du fichier est refusée avec une erreur claire.
void testerRefus(const std::string& nom, const std::string& chemin) {     // La fonction testerRefus, qui renvoie un void. Elle reçoit le nom du test et le chemin d'un fichier mauvais, et vérifie que la lecture le refuse bien.
    LecteurFichier lecteur;                                               // On crée un objet lecteur de la classe LecteurFichier.
    try {                                                                 // On essaie de lire le fichier. Si une erreur est lancée, on saute au catch.
        lecteur.lireFichier(chemin);                                      // On lit le fichier. Comme il est mauvais, lireFichier devrait lancer une erreur ici.
        std::cout << "ECHEC  " << nom << " (fichier accepte)\n";          // Si on arrive sur cette ligne, aucune erreur n'a été lancée : le mauvais fichier a été accepté, on écrit « ECHEC » avec le nom du test.
        echecs++;                                                         // On augmente de 1 le nombre de tests ratés.
    } catch (const std::runtime_error& erreur) {                          // Si lireFichier a lancé une erreur, on la récupère ici sous le nom erreur : c'est ce qu'on voulait.
        std::cout << "OK     " << nom << " -> " << erreur.what() << "\n";  // On écrit « OK », le nom du test et le message de l'erreur (what() donne le texte), pour vérifier qu'il est clair.
    }                                                                     // Fin du try/catch.
}                                                                         // Fin de la fonction testerRefus.

int main() {                                                              // La fonction main du programme de tests de robustesse, là où il démarre.
    testerRefus("fichier introuvable", "tests/donnees/n_existe_pas.txt");  // Test : un fichier qui n'existe pas doit être refusé.
    testerRefus("taille qui n'est pas un nombre", "tests/donnees/invalide_taille.txt");  // Test : un fichier dont la première ligne n'est pas deux nombres doit être refusé.
    testerRefus("valeur differente de 0 et 1", "tests/donnees/invalide_valeur.txt");  // Test : un fichier avec une case qui n'est ni 0 ni 1 doit être refusé.
    testerRefus("grille incomplete", "tests/donnees/invalide_incomplet.txt");  // Test : un fichier où il manque des cases doit être refusé.

    if (echecs > 0) {                                                     // Si au moins un test a raté.
        std::cerr << echecs << " test(s) en echec.\n";                    // On écrit dans la console des erreurs combien de tests ont raté.
        return 1;                                                         // On arrête le programme avec le code 1, qui veut dire « erreur ».
    }                                                                     // Fin du if « tests ratés ».
    std::cout << "Tous les tests de robustesse passent.\n";               // On écrit dans la console que tous les tests de robustesse passent.
    return 0;                                                             // On arrête le programme avec le code 0, qui veut dire « tout s'est bien passé ».
}                                                                         // Fin de la fonction main des tests de robustesse.
