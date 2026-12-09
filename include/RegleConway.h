#pragma once                                                              // Lu une seule fois par le compilateur
#include "Regle.h"                                                        // RegleConway hérite de Regle
#include "Morte.h"                                                        // Pour renvoyer Morte::unique()
#include "Vivante.h"                                                      // Pour renvoyer Vivante::unique()

class RegleConway : public Regle {                                        // La règle classique du jeu de la vie
public:                                                                   // Accessible de l'extérieur
    const Etat& prochainEtat(const Etat& etatActuel, int nbVoisinesVivantes) const override;  // Redéfinition de prochainEtat
};                                                                        // Fin de la classe RegleConway
