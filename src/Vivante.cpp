#include "Vivante.h"                     // On donne accès à Vivante.h au compilateur, pour qu'il connaisse la classe Vivante dont on écrit le code ici.

bool Vivante::estVivante() const {       // La méthode estVivante de la classe Vivante, qui renvoie vrai ou faux et qui ne modifie pas l'objet sur lequel on l'appelle.
    return true;}                        // On renvoie vrai, car une Vivante est vivante. L'accolade ferme la méthode estVivante de Vivante.
const Vivante& Vivante::unique(){        // La méthode unique de la classe Vivante, qui renvoie la référence d'une Vivante ; ce qui se trouve à cette référence ne peut pas être modifié.
    static const Vivante uniqueVivante;  // La variable uniqueVivante, de type Vivante et non modifiable, est créée une seule fois (static) au premier appel et gardée jusqu'à la fin du programme. Les appels suivants retrouvent la même.
    return uniqueVivante;                // On renvoie la référence, donc la vraie uniqueVivante, pas une copie.
}                                        // Fin de la méthode unique de Vivante.
