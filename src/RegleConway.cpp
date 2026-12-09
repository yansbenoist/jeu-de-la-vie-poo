#include "RegleConway.h"                                                  // Donne aussi Vivante.h et Morte.h

const Etat& RegleConway::prochainEtat(const Etat& etatActuel, int nbVoisinesVivantes) const {  // État de la cellule au tour suivant
    if (etatActuel.estVivante()){                                         // Si la cellule est vivante
        if(nbVoisinesVivantes == 2 || nbVoisinesVivantes == 3){           // Avec 2 ou 3 voisines vivantes
            return Vivante::unique();                                     // Elle survit
        }                                                                 // Fin du if
        else {                                                            // Sinon
            return Morte::unique();                                       // Elle meurt
        }                                                                 // Fin du else

    }                                                                     // Fin du if vivante
    else{                                                                 // Sinon, la cellule est morte
        if (nbVoisinesVivantes ==3){                                      // Avec exactement 3 voisines vivantes
            return Vivante::unique();                                     // Elle naît
        }                                                                 // Fin du if
        else{                                                             // Sinon
            return Morte::unique();                                       // Elle reste morte
        }                                                                 // Fin du else
    }                                                                     // Fin du else morte
}                                                                         // Fin de prochainEtat

