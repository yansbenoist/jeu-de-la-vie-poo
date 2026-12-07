#include "RegleConway.h"                                                  // On donne au compilateur RegleConway.h (qui donne aussi Vivante.h et Morte.h), pour qu'il connaisse la classe dont on écrit le code ici.

const Etat& RegleConway::prochainEtat(const Etat& etatActuel, int nbVoisinesVivantes) const {  // La méthode prochainEtat de la classe RegleConway, qui renvoie la référence non modifiable d'un Etat. Paramètres : la référence non modifiable de l'état actuel de la cellule et son nombre de voisines vivantes. Elle ne modifie pas la règle.
    if (etatActuel.estVivante()){                                         // Début d'un if qui demande si l'état actuel de la cellule est vivant.
        if(nbVoisinesVivantes == 2 || nbVoisinesVivantes == 3){           // Si la cellule est vivante, un autre if imbriqué demande si le nombre de voisines vivantes est de 2 ou 3 (|| = ou).
            return Vivante::unique();                                     // Alors elle survit : on renvoie l'unique Vivante.
        }                                                                 // Fin du if « vivante avec 2 ou 3 voisines ».
        else {                                                            // Sinon (cellule vivante qui n'a ni 2 ni 3 voisines vivantes).
            return Morte::unique();                                       // Elle meurt : on renvoie l'unique Morte.
        }                                                                 // Fin du else « vivante qui meurt ».

    }                                                                     // Fin du premier if (cellule vivante).
    else{                                                                 // Sinon (donc si l'état actuel est mort).
        if (nbVoisinesVivantes ==3){                                      // Alors si le nombre de voisines vivantes est exactement de 3.
            return Vivante::unique();                                     // Elle naît : on renvoie l'unique Vivante.
        }                                                                 // Fin du if « morte avec exactement 3 voisines ».
        else{                                                             // Sinon (cellule morte qui n'a pas exactement 3 voisines vivantes).
            return Morte::unique();                                       // Elle reste morte : on renvoie l'unique Morte.
        }                                                                 // Fin du else imbriqué « morte qui reste morte ».
    }                                                                     // Fin du else (cellule morte).
}                                                                         // Fin de la méthode prochainEtat de RegleConway.

