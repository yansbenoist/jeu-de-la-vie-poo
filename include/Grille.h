#pragma once                                                    // Fichier lu une seule fois par le compilateur, sinon la classe Grille serait déclarée deux fois et ça planterait.
#include <vector>                                               // On donne accès à la bibliothèque vector : des tableaux qui gèrent leur taille tout seuls. La grille range ses cellules dedans.
#include "Cellule.h"                                            // On donne accès à Cellule.h au compilateur, parce que la grille contient des cellules.

class Grille{                                                   // On crée la classe Grille : le plateau du jeu de la vie, un tableau de cellules en lignes et colonnes.
private:                                                        // Ce qui suit sera accessible uniquement dans la classe Grille.
    int nbLignes;                                               // Création d'un attribut nbLignes de type int : le nombre de lignes de la grille.
    int nbColonnes;                                             // Création d'un attribut nbColonnes de type int : le nombre de colonnes de la grille.
    std::vector<std::vector<Cellule>> cellules;                 // Création d'un tableau de cellules en 2D (un vector de vector) : cellules[ligne][colonne] donne la cellule à cette position, les numéros commencent à 0.
public:                                                         // Ce qui suit est accessible depuis l'extérieur de la classe Grille.
    Grille(int lignesVoulues,int colonnesVoulues);              // Constructeur de Grille avec comme paramètres lignesVoulues et colonnesVoulues de type int. Au départ, toutes les cellules sont mortes.
    Cellule& cellule(int ligne, int colonne);                   // La méthode cellule de Grille, qui renvoie la référence d'une Cellule (la vraie, donc modifiable) et qui a comme paramètres ligne et colonne de type int.
    const Cellule& cellule(int ligne, int colonne) const;       // La méthode cellule de Grille en version lecture seule : elle renvoie la référence d'une cellule non modifiable, avec comme paramètres ligne et colonne de type int, et promet de ne pas modifier la grille. Elle sert quand la grille elle-même est non modifiable.
    int compterVoisinesVivantes(int ligne, int colonne) const;  // La méthode compterVoisinesVivantes de Grille, avec comme paramètres ligne et colonne de type int. Elle renvoie le nombre de cellules vivantes parmi les 8 cases autour (de 0 à 8) et promet de ne pas modifier la grille.
    int nombreLignes() const;                                   // La méthode nombreLignes de Grille, sans paramètre, qui renvoie un entier : le nombre de lignes. Elle ne modifie pas la grille.
    int nombreColonnes() const;                                 // La méthode nombreColonnes de Grille, sans paramètre, qui renvoie un entier : le nombre de colonnes. Elle ne modifie pas la grille.
};                                                              // Fin de la classe Grille.
