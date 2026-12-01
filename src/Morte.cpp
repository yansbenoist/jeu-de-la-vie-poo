#include "Morte.h"

bool Morte::estVivante() const {
    return false;
}
const Morte& Morte:: unique() {
    static const Morte uniqueMorte;
    return uniqueMorte;
}