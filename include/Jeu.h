#pragma once                                                              // Fichier lu une seule fois par le compilateur, sinon la classe Jeu serait déclarée deux fois et ça planterait.
#include "Affichage.h"                                                    // On donne accès à Affichage.h au compilateur, parce que le jeu garde un affichage pour montrer chaque génération.
#include "Grille.h"                                                       // On donne accès à Grille.h au compilateur, parce que le jeu contient la grille.
#include "Regle.h"                                                        // On donne accès à Regle.h au compilateur, parce que le jeu garde la règle qui décide de l'état suivant de chaque cellule.

class Jeu {                                                               // On crée la classe Jeu : le chef d'orchestre, qui fait avancer la grille tour par tour avec une règle et montre chaque génération avec un affichage.
private:                                                                  // Ce qui suit est accessible uniquement dans la classe Jeu.
    Grille grille;                                                        // L'attribut grille, de type Grille : la grille à lui (une copie de celle de départ), qu'il modifie à chaque tour.
    const Regle& regle;                                                   // L'attribut regle : la référence de la règle choisie (une RegleConway), non modifiable. Comme c'est une référence vers la classe mère Regle, le jeu marche avec n'importe quelle règle.
    Affichage& affichage;                                                 // L'attribut affichage : la référence de l'affichage choisi (SortieConsole ou SortieGraphique). Le jeu ne sait pas lequel des deux c'est, il appelle juste afficher().
public:                                                                   // Ce qui suit est accessible depuis l'extérieur de la classe Jeu.
    Jeu(const Grille& grilleInitiale, const Regle& regleChoisie, Affichage& affichageChoisi);  // Le constructeur de Jeu, avec comme paramètres la référence non modifiable de la grille de départ, celle de la règle, et la référence de l'affichage.
    bool avancerTour();                                                   // La méthode avancerTour de Jeu, sans paramètre, qui calcule la génération suivante et renvoie vrai si au moins une cellule a changé, faux si la grille n'a pas bougé.
    int lancerPartie(int nombreToursMax);                                 // La méthode lancerPartie de Jeu, avec comme paramètre le nombre de tours maximum. Elle joue les tours et affiche chaque génération jusqu'au maximum ou jusqu'à ce que la grille ne bouge plus, puis renvoie le nombre de tours joués.
    const Grille& lireGrille() const;                                     // La méthode lireGrille de Jeu, qui renvoie la référence non modifiable de la grille actuelle et promet de ne pas modifier le jeu.
};                                                                        // Fin de la classe Jeu.
