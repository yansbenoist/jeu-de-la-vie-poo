#pragma once                                          // On lit le fichier une seule fois, sinon la classe Affichage serait déclarée deux fois et ça planterait.
#include "Grille.h"                                   // On donne accès à Grille.h au compilateur, parce qu'un affichage reçoit une grille à montrer.

class Affichage {                                     // On crée la classe Affichage : la classe mère abstraite des façons de montrer la grille (fichiers texte ou fenêtre). Le Jeu connaît seulement cette classe, donc il marche avec les deux.
public:                                               // Ce qui suit est accessible depuis l'extérieur de la classe Affichage.
    virtual void afficher(const Grille& grille) = 0;  // La méthode afficher, qui ne renvoie rien (void). Elle est virtuelle pure (= 0) : Affichage n'a pas de code pour elle, chaque classe fille doit écrire le sien, et c'est le code de la vraie classe de l'objet qui est lancé. Elle reçoit en paramètre la grille à afficher, sans copie et sans pouvoir la modifier.
    virtual ~Affichage() = default;                   // Le destructeur de la classe Affichage, qui détruit normalement. virtual : il détruit aussi l'objet avec le destructeur de sa vraie classe (SortieConsole ou SortieGraphique).
};                                                    // Fin de la classe Affichage.
