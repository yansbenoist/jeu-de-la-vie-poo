#pragma once                                   // Lu une seule fois par le compilateur
#include "Etat.h"                              // Pour connaître la classe Etat

class Cellule {                                // Une case de la grille, qui connaît son état
public:                                        // Accessible de l'extérieur
    Cellule(const Etat& etatDepart);           // Constructeur : une cellule a toujours un état
    const Etat& direEtat() const;              // Renvoie l'état, sans modifier la cellule
    void changerEtat(const Etat& nouvelEtat);  // Change l'état de la cellule
private:                                       // Accessible seulement dans Cellule
    const Etat* etat;                          // Pointeur vers l'unique Vivante ou Morte

};                                             // Fin de la classe Cellule
