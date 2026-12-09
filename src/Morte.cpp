#include "Morte.h"                   // Pour connaître la classe Morte

bool Morte::estVivante() const {     // estVivante pour une Morte
    return false;                    // Une Morte n'est pas vivante
}                                    // Fin de estVivante
const Morte& Morte::unique() {       // Renvoie l'unique Morte
    static const Morte uniqueMorte;  // Créée une seule fois (static)
    return uniqueMorte;              // Renvoie la vraie, pas une copie
}                                    // Fin de unique
