#pragma once                              // Lu une seule fois par le compilateur

class Etat {                              // Classe mère abstraite : Vivante ou Morte
public:                                   // Accessible de l'extérieur
    virtual bool estVivante() const = 0;  // Virtuelle pure : chaque fille répond à sa façon
    virtual ~Etat() = default;            // Destructeur virtuel
};                                        // Fin de la classe Etat
