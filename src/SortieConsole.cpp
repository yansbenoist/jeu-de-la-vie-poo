#include "SortieConsole.h"                                                // Pour connaître la classe SortieConsole
#include <filesystem>                                                     // Créer des dossiers
#include <fstream>                                                        // Écrire dans des fichiers
#include <iostream>                                                       // Écrire dans la console

SortieConsole::SortieConsole(const std::string& dossierSortie) {          // Constructeur avec le dossier de sortie
    dossier = dossierSortie;                                              // Nom du dossier
    generation = 1;                                                       // Le premier fichier est la génération 1
    std::filesystem::create_directories(dossier);                         // Crée le dossier s'il n'existe pas
}                                                                         // Fin du constructeur

void SortieConsole::afficher(const Grille& grille) {                      // Écrit la grille dans un fichier
    std::string chemin = dossier + "/generation_" + std::to_string(generation) + ".txt";  // dossier/generation_N.txt
    std::ofstream fichier(chemin);                                        // Ouvre le fichier en écriture
    if (!fichier) {                                                       // Si l'ouverture a raté
        std::cerr << "Impossible d'ecrire " << chemin << std::endl;       // Message d'erreur
        return;                                                           // On s'arrête là
    }                                                                     // Fin du if

    fichier << grille.nombreLignes() << " " << grille.nombreColonnes() << std::endl;  // Première ligne : la taille de la grille
    for (int l = 0; l < grille.nombreLignes(); l++) {                     // Pour chaque ligne
        for (int c = 0; c < grille.nombreColonnes(); c++) {               // Pour chaque case de la ligne
            fichier << grille.cellule(l, c).direEtat().estVivante();      // Écrit 1 si vivante, 0 si morte
            if (c < grille.nombreColonnes() - 1) {                        // Si ce n'est pas la dernière colonne
                fichier << " ";                                           // Espace entre les chiffres
            }                                                             // Fin du if
        }                                                                 // Fin de la boucle des colonnes
        fichier << std::endl;                                             // Retour à la ligne
    }                                                                     // Fin de la boucle des lignes

    generation++;                                                         // Génération suivante
}                                                                         // Fin de afficher
