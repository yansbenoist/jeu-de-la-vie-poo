#include <iostream>
#include "Cellule.h"
#include "Vivante.h"
#include "Morte.h"

int main() {
    Vivante v;
    Morte m;

    Cellule c(m);
    std::cout << c.direEtat().estVivante() << "\n";

    c.changerEtat(v);
    std::cout << c.direEtat().estVivante() << "\n";

    c.changerEtat(m);
    std::cout << c.direEtat().estVivante() << "\n";
}
