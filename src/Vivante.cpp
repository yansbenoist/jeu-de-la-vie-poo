#include "Vivante.h"

bool Vivante::estVivante() const {
    return true;}
const Vivante& Vivante::unique(){
    static const Vivante uniqueVivante;
    return uniqueVivante;
}
