#pragma once                           // Permet au compilateur de lire une seule fois ce fichier, sinon la classe Morte serait déclarée deux fois et ça planterait.
#include "Etat.h"                      // On donne accès à Etat.h au compilateur (comme un copier-coller), pour qu'il connaisse la classe Etat dont Morte hérite.

class Morte : public Etat {            // On crée la classe Morte (une cellule morte) qui hérite de la classe Etat. public : tout ce qui était public dans Etat reste public dans Morte.
public:                                // Tout ce qui suit est accessible depuis l'extérieur de la classe Morte.
    bool estVivante() const override;  // On redéfinit la méthode estVivante pour Morte : aucun paramètre, elle renvoie vrai ou faux (ici ce sera faux) et promet de ne pas modifier l'objet sur lequel on l'appelle. override : on vérifie que c'est bien la redéfinition de la méthode de la classe mère Etat.
    static const Morte& unique();      // La méthode unique, sans paramètre, qui appartient à la classe Morte et pas à un objet (static : on l'appelle avec Morte::unique()). Elle renvoie la référence de la seule Morte du programme, la vraie, pas une copie, et non modifiable. Toutes les cellules mortes pointent vers elle.
};                                     // Fermeture de la classe Morte.
