#include "Cellule.h"                                 // Pour connaître la classe Cellule

Cellule::Cellule(const Etat& etatDepart) {           // Constructeur de Cellule
    etat = &etatDepart;}                             // Pointe vers l'état de départ
void Cellule::changerEtat(const Etat& nouvelEtat) {  // Change l'état de la cellule
    etat = &nouvelEtat;}                             // Pointe vers le nouvel état
const Etat& Cellule::direEtat()const{                // Renvoie l'état de la cellule
    return *etat;                                    // Renvoie l'état pointé (* = ce qui est pointé)
}                                                    // Fin de direEtat

