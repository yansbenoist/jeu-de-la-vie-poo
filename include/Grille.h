#pragma once                                                    // Lu une seule fois par le compilateur
#include <vector>                                               // Tableaux dynamiques (vector)
#include "Cellule.h"                                            // Pour connaître la classe Cellule

class Grille{                                                   // Le plateau : des cellules en lignes et colonnes
private:                                                        // Accessible seulement dans Grille
    int nbLignes;                                               // Nombre de lignes
    int nbColonnes;                                             // Nombre de colonnes
    std::vector<std::vector<Cellule>> cellules;                 // Tableau 2D : cellules[ligne][colonne]
public:                                                         // Accessible de l'extérieur
    Grille(int lignesVoulues,int colonnesVoulues);              // Constructeur : toutes les cellules mortes
    Cellule& cellule(int ligne, int colonne);                   // Renvoie la cellule (modifiable)
    const Cellule& cellule(int ligne, int colonne) const;       // Renvoie la cellule (lecture seule)
    int compterVoisinesVivantes(int ligne, int colonne) const;  // Nombre de voisines vivantes (0 à 8)
    int nombreLignes() const;                                   // Renvoie le nombre de lignes
    int nombreColonnes() const;                                 // Renvoie le nombre de colonnes
};                                                              // Fin de la classe Grille
