#pragma once                                   // Fichier lu une seule fois par le compilateur, sinon la classe Cellule serait déclarée deux fois et ça planterait.
#include "Etat.h"                              // On donne accès au fichier Etat.h au compilateur, parce qu'une cellule garde un état (Vivante ou Morte).

class Cellule {                                // On crée la classe Cellule : une case de la grille du jeu de la vie, qui connaît seulement son état.
public:                                        // Tout ce qui suit sera accessible depuis l'extérieur de la classe Cellule.
    Cellule(const Etat& etatDepart);           // Constructeur de Cellule : il ne renvoie rien du tout, même pas void. Il a comme paramètre le vrai état de départ (référence, pas une copie) et non modifiable. On ne peut pas créer une cellule sans lui donner son état.
    const Etat& direEtat() const;              // La méthode direEtat de Cellule, qui renvoie la référence non modifiable de son état (la vraie Vivante ou Morte) et qui promet de ne pas modifier la cellule qui l'appelle.
    void changerEtat(const Etat& nouvelEtat);  // La méthode changerEtat de Cellule, qui renvoie un void (rien) et qui a comme paramètre le vrai nouvel état, pas une copie, et non modifiable.
private:                                       // Ce qui suit est accessible uniquement dans la classe Cellule.
    const Etat* etat;                          // L'attribut etat de la cellule : un pointeur, une boîte qui contient l'adresse de son état (Vivante::unique() ou Morte::unique()). const : on ne peut pas modifier l'état pointé, mais on peut faire pointer la boîte ailleurs.

};                                             // Fin de la classe Cellule.
