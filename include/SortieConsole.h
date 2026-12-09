#pragma once                                          // Lu une seule fois par le compilateur
#include "Affichage.h"                                // SortieConsole hérite d'Affichage
#include <string>                                     // Pour le texte (std::string)

class SortieConsole : public Affichage {              // Écrit chaque génération dans un fichier
private:                                              // Accessible seulement dans SortieConsole
    std::string dossier;                              // Dossier où écrire les fichiers
    int generation;                                   // Numéro de la prochaine génération
public:                                               // Accessible de l'extérieur
    SortieConsole(const std::string& dossierSortie);  // Constructeur avec le dossier de sortie
    void afficher(const Grille& grille) override;     // Redéfinition : écrit la grille dans un fichier
};                                                    // Fin de la classe SortieConsole
