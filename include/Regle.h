#pragma once                                                              // Fichier lu une seule fois par le compilateur, sinon la classe Regle serait déclarée deux fois et ça planterait.
#include "Etat.h"                                                         // On donne Etat.h au compilateur, parce qu'une règle reçoit un état et en renvoie un.

class Regle{                                                              // On crée la classe Regle : la classe mère abstraite des règles du jeu. Grâce à elle, on pourrait changer de règle sans toucher au reste du programme.
public:                                                                   // Ce qui suit est accessible depuis l'extérieur de la classe Regle.
    virtual const Etat& prochainEtat(const Etat& etatActuel, int nbVoisinesVivantes) const = 0;  // La méthode prochainEtat de Regle, qui reçoit la référence non modifiable de l'état actuel d'une cellule et l'entier nbVoisinesVivantes, et qui renvoie la référence non modifiable de son état au tour suivant. virtual : on va chercher le code dans la classe fille. = 0 : pas de code ici, Regle est abstraite. const : ne modifie pas la règle.
    virtual ~Regle() = default;                                           // Le destructeur de la classe Regle, qui détruit normalement. virtual : si on détruit une règle fille en passant par Regle, c'est le destructeur de sa vraie classe qui est lancé.
};                                                                        // Fin de la classe Regle.
