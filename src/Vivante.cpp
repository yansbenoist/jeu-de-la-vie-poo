#include "Vivante.h"                     // Pour connaître la classe Vivante

bool Vivante::estVivante() const {       // estVivante pour une Vivante
    return true;}                        // Une Vivante est vivante
const Vivante& Vivante::unique(){        // Renvoie l'unique Vivante
    static const Vivante uniqueVivante;  // Créée une seule fois (static)
    return uniqueVivante;                // Renvoie la vraie, pas une copie
}                                        // Fin de unique
