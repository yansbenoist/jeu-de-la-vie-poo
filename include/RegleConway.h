#pragma once                                                              // Fichier lu une seule fois par le compilateur, sinon la classe RegleConway serait déclarée deux fois et ça planterait.
#include "Regle.h"                                                        // On donne Regle.h au compilateur, parce que RegleConway hérite de Regle.
#include "Morte.h"                                                        // On donne Morte.h au compilateur, parce que la règle renvoie Morte::unique() quand une cellule meurt ou reste morte.
#include "Vivante.h"                                                      // On donne Vivante.h au compilateur, parce que la règle renvoie Vivante::unique() quand une cellule naît ou survit.

class RegleConway : public Regle {                                        // On crée la classe RegleConway (la règle classique du jeu de la vie) qui hérite de la classe Regle. public : ce qui est public dans Regle reste public.
public:                                                                   // Ce qui suit est accessible depuis l'extérieur de la classe RegleConway.
    const Etat& prochainEtat(const Etat& etatActuel, int nbVoisinesVivantes) const override;  // La méthode prochainEtat de RegleConway, qui reçoit la référence non modifiable de l'état actuel et l'entier nbVoisinesVivantes, et renvoie l'état au tour suivant. Elle ne modifie pas la règle. override : on vérifie que c'est bien la redéfinition de la méthode de la classe mère Regle.
};                                                                        // Fin de la classe RegleConway.
