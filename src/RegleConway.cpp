#include "RegleConway.h"

const Etat& RegleConway::prochainEtat(const Etat& etat, int voisines) const {
    if (etat.estVivante()){
        if(voisines == 2 || voisines == 3){
            return vivante;
        }
        else {
            return morte;
        }

    }
    else{
        if (voisines ==3){
            return vivante;
        }
        else{
            return morte;
        }
    }
}

