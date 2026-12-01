#include <iostream>
#include "Grille.h"
#include "Vivante.h"

int main() {
    Grille g(3, 4);

    int vivantes = 0;
    for (int l = 0; l < 3; l++)
        for (int c = 0; c < 4; c++)
            if (g.cellule(l, c).direEtat().estVivante()) vivantes++;
    std::cout << "vivantes au depart : " << vivantes << "\n";

    g.cellule(1, 2).changerEtat(Vivante::unique());
    std::cout << "case (1,2) vivante : " << g.cellule(1, 2).direEtat().estVivante() << "\n";
    std::cout << "case (0,0) vivante : " << g.cellule(0, 0).direEtat().estVivante() << "\n";
}
