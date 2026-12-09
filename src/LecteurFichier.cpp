#include"LecteurFichier.h"                                                // Pour connaître la classe LecteurFichier
#include <fstream>                                                        // Lire des fichiers
#include <stdexcept>                                                      // Pour runtime_error
#include"Vivante.h"                                                       // Pour Vivante::unique()

Grille LecteurFichier::lireFichier(const std::string& chemin) {           // Lit le fichier et renvoie la grille
    std::ifstream fichier(chemin);                                        // Ouvre le fichier en lecture
    if (!fichier) {                                                       // Si l'ouverture a raté
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);  // Erreur, attrapée dans le main
    }                                                                     // Fin du if

    int nbLignes;                                                         // Nombre de lignes lu
    int nbColonnes;                                                       // Nombre de colonnes lu
    fichier >> nbLignes;                                                  // Lit le nombre de lignes
    fichier >> nbColonnes;                                                // Lit le nombre de colonnes
    if (!fichier || nbLignes <= 0 || nbColonnes <= 0) {                   // Pas des nombres, ou pas positifs
        throw std::runtime_error("Premiere ligne invalide : il faut deux nombres positifs (lignes colonnes)");  // Erreur : première ligne invalide
    }                                                                     // Fin du if

    Grille grille(nbLignes, nbColonnes);                                  // Grille toute morte de la bonne taille

    for (int l = 0; l < nbLignes; l++) {                                  // Pour chaque ligne
        for (int c = 0; c < nbColonnes; c++) {                            // Pour chaque case de la ligne
            int valeur;                                                   // Chiffre de la case
            fichier >> valeur;                                            // Lit le chiffre
            if (!fichier || (valeur != 0 && valeur != 1)) {               // Case manquante, ou ni 0 ni 1
                throw std::runtime_error("Case (" + std::to_string(l) + ", " + std::to_string(c)  // Erreur avec la position de la case...
                                         + ") manquante ou invalide : il faut un 0 ou un 1");  // ... et le problème
            }                                                             // Fin du if
            if (valeur == 1) {                                            // Si la case vaut 1
                grille.cellule(l, c).changerEtat(Vivante::unique());      // La cellule devient vivante
            }                                                             // Fin du if
        }                                                                 // Fin de la boucle des colonnes
    }                                                                     // Fin de la boucle des lignes
    return grille;                                                        // Renvoie la grille remplie
}                                                                         // Fin de lireFichier
