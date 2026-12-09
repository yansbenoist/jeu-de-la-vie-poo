#pragma once                           // Lu une seule fois par le compilateur
#include "Etat.h"                      // Pour connaître la classe Etat

class Vivante : public Etat {          // Vivante hérite de Etat
public:                                // Accessible de l'extérieur
    bool estVivante() const override;  // Redéfinition : renvoie vrai
    static const Vivante& unique();    // Renvoie l'unique Vivante du programme
};                                     // Fin de la classe Vivante
