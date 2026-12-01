#include "RegleConway.h"

const Etat& RegleConway::prochainEtat(const Etat& etatActuel, int nbVoisinesVivantes) const {
    if (etatActuel.estVivante()){
        if(nbVoisinesVivantes == 2 || nbVoisinesVivantes == 3){
            return etatVivant;
        }
        else {
            return etatMort;
        }

    }
    else{
        if (nbVoisinesVivantes ==3){
            return etatVivant;
        }
        else{
            return etatMort;
        }
    }
}

