#include "Cellule.h"                                 // On donne accès au compilateur à Cellule.h, pour qu'il connaisse la classe Cellule dont on écrit le code ici.

Cellule::Cellule(const Etat& etatDepart) {           // Le constructeur de la classe Cellule, qui a comme paramètre la référence non modifiable de l'état de départ et qui ne renvoie rien du tout.
    etat = &etatDepart;}                             // On range l'adresse de etatDepart dans la boîte du pointeur etat, afin qu'il pointe dessus (& = « l'adresse de »). L'accolade ferme le constructeur de Cellule.
void Cellule::changerEtat(const Etat& nouvelEtat) {  // La méthode changerEtat de la classe Cellule, qui renvoie un void et qui a comme paramètre la référence non modifiable du nouvel état.
    etat = &nouvelEtat;}                             // On range l'adresse de nouvelEtat dans la boîte du pointeur etat, afin qu'il pointe dessus. Rien n'est copié. L'accolade ferme la méthode changerEtat.
const Etat& Cellule::direEtat()const{                // La méthode direEtat de la classe Cellule, qui renvoie la référence de l'état non modifiable et qui promet de ne pas modifier la cellule qui l'appelle.
    return *etat;                                    // On renvoie ce qu'il y a à l'adresse rangée dans la boîte du pointeur etat (* = « ce qui est pointé ») : la vraie Vivante ou Morte, pas une copie.
}                                                    // Fin de la méthode direEtat de Cellule.

