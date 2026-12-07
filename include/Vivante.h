#pragma once                           // Permet au compilateur de lire une seule fois ce fichier, sinon la classe Vivante serait déclarée deux fois et ça planterait.
#include "Etat.h"                      // C'est comme si on faisait un copier-coller de Etat.h ici, pour que le compilateur connaisse la classe Etat dont Vivante hérite.

class Vivante : public Etat {          // On crée la classe Vivante (une cellule vivante) qui hérite de la classe Etat. public : tout ce qui était public dans Etat reste public dans Vivante.
public:                                // Tout ce qui suit est accessible depuis l'extérieur de la classe Vivante.
    bool estVivante() const override;  // La méthode estVivante de Vivante, qui renvoie vrai ou faux (ici ce sera vrai) et qui promet de ne pas modifier l'objet sur lequel on l'appelle. override : on vérifie qu'on est bien en train de redéfinir la méthode estVivante de la classe mère Etat, sinon le compilateur donne une erreur.
    static const Vivante& unique();    // La méthode unique, qui appartient à la classe Vivante et pas à un objet (static : on l'appelle avec Vivante::unique()). Elle renvoie la référence de la seule Vivante du programme, la vraie, pas une copie, et non modifiable. Toutes les cellules vivantes pointent vers elle.
};                                     // Fermeture de la classe Vivante.
