#include "Jeu.h"                                                          // Pour créer le jeu
#include "LecteurFichier.h"                                               // Pour lire le fichier de départ
#include "RegleConway.h"                                                  // La règle du jeu de la vie
#include "SortieConsole.h"                                                // Mode console
#include "SortieGraphique.h"                                              // Mode graphique

#include <iostream>                                                       // Écrire dans la console
#include <stdexcept>                                                      // Attraper les erreurs
#include <string>                                                         // Le texte

bool lireEntier(const std::string& texte, int minimum, int& resultat) {   // Transforme un texte en entier valable
    try {                                                                 // On essaie
        std::size_t caracteresLus = 0;                                    // Nombre de caractères lus
        int valeur = std::stoi(texte, &caracteresLus);                    // Texte vers entier
        if (caracteresLus != texte.size() || valeur < minimum) {          // Texte en trop, ou nombre trop petit
            return false;                                                 // Pas valable
        }                                                                 // Fin du if
        resultat = valeur;                                                // Range le nombre (référence)
        return true;                                                      // Valable
    } catch (const std::exception&) {                                     // stoi a lancé une erreur
        return false;                                                     // Pas valable
    }                                                                     // Fin du try/catch
}                                                                         // Fin de lireEntier

int main(int argc, char* argv[]) {                                        // Début du programme, argv = les mots tapés
    if (argc < 2) {                                                       // Pas de fichier donné
        std::cerr << "Utilisation : " << argv[0]                          // Message d'utilisation...
                  << " <fichier> [nombre de tours] [console|graphique] [delai en ms]" << std::endl;  // ... avec les arguments possibles
        return 1;                                                         // Arrêt avec erreur
    }                                                                     // Fin du if

    std::string chemin = argv[1];                                         // Chemin du fichier de départ

    int nombreToursMax = 100;                                             // 100 tours par défaut
    if (argc >= 3 && !lireEntier(argv[2], 1, nombreToursMax)) {           // Nombre de tours donné mais invalide
        std::cerr << "Nombre de tours invalide : " << argv[2] << " (entier de 1 ou plus)" << std::endl;  // Message d'erreur
        return 1;                                                         // Arrêt avec erreur
    }                                                                     // Fin du if

    std::string mode = "console";                                         // Mode console par défaut
    if (argc >= 4) {                                                      // Si un mode est donné
        mode = argv[3];                                                   // On le garde
    }                                                                     // Fin du if
    if (mode != "console" && mode != "graphique") {                       // Mode inconnu
        std::cerr << "Mode inconnu : " << mode << " (console ou graphique)" << std::endl;  // Message d'erreur
        return 1;                                                         // Arrêt avec erreur
    }                                                                     // Fin du if

    int delaiMs = 300;                                                    // 300 ms par défaut
    if (argc >= 5 && !lireEntier(argv[4], 0, delaiMs)) {                  // Délai donné mais invalide
        std::cerr << "Delai invalide : " << argv[4] << " (entier de 0 ou plus, en ms)" << std::endl;  // Message d'erreur
        return 1;                                                         // Arrêt avec erreur
    }                                                                     // Fin du if

    LecteurFichier lecteur;                                               // Lecteur du fichier
    Grille grille(1, 1);                                                  // Grille provisoire, remplacée juste après
    try {                                                                 // On essaie de lire le fichier
        grille = lecteur.lireFichier(chemin);                             // Grille lue dans le fichier
    } catch (const std::runtime_error& erreur) {                          // Fichier absent ou mal écrit
        std::cerr << erreur.what() << std::endl;                          // Affiche le message d'erreur
        return 1;                                                         // Arrêt avec erreur
    }                                                                     // Fin du try/catch

    RegleConway regle;                                                    // La règle du jeu de la vie

    if (mode == "graphique") {                                            // Mode graphique
        SortieGraphique sortie(grille.nombreLignes(), grille.nombreColonnes(), delaiMs);  // Ouvre la fenêtre
        Jeu jeu(grille, regle, sortie);                                   // Le jeu avec la sortie graphique

        sortie.afficher(jeu.lireGrille());                                // Affiche la grille de départ
        int toursJoues = jeu.lancerPartie(nombreToursMax);                // Lance la partie
        std::cout << toursJoues << " generation(s) affichee(s)" << std::endl;  // Nombre de générations affichées
        sortie.attendreFermeture();                                       // Attend le clic sur la croix
        return 0;                                                         // Fin sans erreur
    }                                                                     // Fin du mode graphique

    SortieConsole sortie(chemin + "_out");                                // Mode console : dossier fichier_out
    Jeu jeu(grille, regle, sortie);                                       // Le jeu avec la sortie console

    int toursJoues = jeu.lancerPartie(nombreToursMax);                    // Lance la partie
    std::cout << toursJoues << " generation(s) ecrite(s) dans " << chemin << "_out" << std::endl;  // Nombre de générations écrites
    return 0;                                                             // Fin sans erreur
}                                                                         // Fin du main
