#pragma once                                                              // Lu une seule fois par le compilateur
#include "Affichage.h"                                                    // Pour connaître la classe Affichage
#include "Grille.h"                                                       // Pour connaître la classe Grille
#include "Regle.h"                                                        // Pour connaître la classe Regle

class Jeu {                                                               // Fait avancer la grille et l'affiche
private:                                                                  // Accessible seulement dans Jeu
    Grille grille;                                                        // Copie de la grille de départ
    const Regle& regle;                                                   // Règle choisie (référence vers la mère)
    Affichage& affichage;                                                 // Affichage choisi (console ou graphique)
public:                                                                   // Accessible de l'extérieur
    Jeu(const Grille& grilleInitiale, const Regle& regleChoisie, Affichage& affichageChoisi);  // Constructeur : grille, règle, affichage
    bool avancerTour();                                                   // Calcule un tour, vrai si la grille a changé
    int lancerPartie(int nombreToursMax);                                 // Joue jusqu'au max ou jusqu'à une grille stable
    const Grille& lireGrille() const;                                     // Renvoie la grille (lecture seule)
};                                                                        // Fin de la classe Jeu
