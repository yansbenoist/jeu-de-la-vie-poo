#include <iostream>
#include "Vivante.h"
#include "Morte.h"
#include "Cellule.h"

int main() {
    std::cout << (&Vivante::unique() == &Vivante::unique()) << "\n";
    std::cout << (&Morte::unique() == &Morte::unique()) << "\n";
    std::cout << (&Vivante::unique() == &Vivante::unique()) << "\n";

    Cellule a(Vivante::unique());
    Cellule b(Vivante::unique());
    std::cout << (&a.direEtat() == &b.direEtat()) << "\n";
    std::cout << a.direEtat().estVivante() << Morte::unique().estVivante() << "\n";
}
