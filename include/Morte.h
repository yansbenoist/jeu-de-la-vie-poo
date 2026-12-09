#pragma once                           // Lu une seule fois par le compilateur
#include "Etat.h"                      // Pour connaître la classe Etat

class Morte : public Etat {            // Morte hérite de Etat
public:                                // Accessible de l'extérieur
    bool estVivante() const override;  // Redéfinition : renvoie faux
    static const Morte& unique();      // Renvoie l'unique Morte du programme
};                                     // Fin de la classe Morte
