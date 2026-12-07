#include "Morte.h"                   // On donne Morte.h au compilateur, pour qu'il connaisse la classe Morte dont on écrit le code ici.

bool Morte::estVivante() const {     // La méthode estVivante de la classe Morte, qui renvoie vrai ou faux et qui ne modifie pas l'objet.
    return false;                    // On renvoie faux, car une Morte n'est pas vivante.
}                                    // Fin de la méthode estVivante de Morte.
const Morte& Morte::unique() {       // La méthode unique de la classe Morte, sans paramètre, qui renvoie la référence non modifiable d'une Morte.
    static const Morte uniqueMorte;  // On crée une seule fois (static) la variable uniqueMorte, qui reste jusqu'à la fin du programme. Elle est de type Morte et non modifiable. Les appels suivants retrouvent la même.
    return uniqueMorte;              // On renvoie cette variable par référence : la vraie uniqueMorte, pas une copie.
}                                    // Fin de la méthode unique de Morte.
