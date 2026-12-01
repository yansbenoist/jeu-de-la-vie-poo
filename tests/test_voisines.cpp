#include <iostream>
#include "Grille.h"
#include "Vivante.h"

int main() {
    Grille g(3, 3);
    // Motif :  X . X
    //          . X .
    //          . . .
    g.cellule(0, 0).changerEtat(Vivante::unique());
    g.cellule(0, 2).changerEtat(Vivante::unique());
    g.cellule(1, 1).changerEtat(Vivante::unique());

    std::cout << "centre (1,1)  attendu 2 : " << g.compterVoisinesVivantes(1, 1) << "\n";
    std::cout << "coin (0,0)    attendu 1 : " << g.compterVoisinesVivantes(0, 0) << "\n";
    std::cout << "coin (2,2)    attendu 1 : " << g.compterVoisinesVivantes(2, 2) << "\n";
    std::cout << "bord (0,1)    attendu 3 : " << g.compterVoisinesVivantes(0, 1) << "\n";
    std::cout << "bord (2,1)    attendu 1 : " << g.compterVoisinesVivantes(2, 1) << "\n";
}
