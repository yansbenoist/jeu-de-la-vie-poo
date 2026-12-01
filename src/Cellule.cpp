#include "Cellule.h"

Cellule::Cellule(const Etat& etatDepart) {
    etat = &etatDepart;}
void Cellule::changerEtat(const Etat& nouvelEtat) {
    etat = &nouvelEtat;}
const Etat& Cellule::direEtat()const{
    return *etat;
}

