#pragma once                                                              // Lu une seule fois par le compilateur
#include "Etat.h"                                                         // Pour connaître la classe Etat

class Regle{                                                              // Classe mère abstraite des règles
public:                                                                   // Accessible de l'extérieur
    virtual const Etat& prochainEtat(const Etat& etatActuel, int nbVoisinesVivantes) const = 0;  // Virtuelle pure : état au tour suivant
    virtual ~Regle() = default;                                           // Destructeur virtuel
};                                                                        // Fin de la classe Regle
