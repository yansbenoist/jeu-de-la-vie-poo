#pragma once                                          // Lu une seule fois par le compilateur
#include "Grille.h"                                   // Pour connaître la classe Grille

class Affichage {                                     // Classe mère abstraite des affichages
public:                                               // Accessible de l'extérieur
    virtual void afficher(const Grille& grille) = 0;  // Virtuelle pure : chaque fille écrit la sienne
    virtual ~Affichage() = default;                   // Destructeur virtuel : détruit la vraie classe
};                                                    // Fin de la classe Affichage
