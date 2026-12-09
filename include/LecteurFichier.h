#pragma once                                        // Lu une seule fois par le compilateur
#include"Grille.h"                                  // Pour connaître la classe Grille
#include <string>                                   // Pour le texte (std::string)

class LecteurFichier{                               // Lit le fichier de départ et fait une Grille
public:                                             // Accessible de l'extérieur
    Grille lireFichier(const std::string& chemin);  // Lance une erreur si le fichier est mauvais
};                                                  // Fin de la classe LecteurFichier
