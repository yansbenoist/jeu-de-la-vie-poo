#include "Jeu.h"                                                          // Pour connaître la classe Jeu

#include <vector>                                                         // Pour le tableau temporaire

#include "Morte.h"                                                        // Pour Morte::unique()
#include "Vivante.h"                                                      // Pour Vivante::unique()

Jeu::Jeu(const Grille& grilleInitiale, const Regle& regleChoisie, Affichage& affichageChoisi)  // Constructeur de Jeu
    : grille(grilleInitiale), regle(regleChoisie), affichage(affichageChoisi) {}  // Remplit les attributs (obligatoire pour les références)

bool Jeu::avancerTour() {                                                 // Calcule la génération suivante
    const int lignes = grille.nombreLignes();                             // Nombre de lignes
    const int colonnes = grille.nombreColonnes();                         // Nombre de colonnes

    std::vector<std::vector<bool>> prochainesCellulesVivantes(            // Tableau temporaire des futurs états...
        lignes, std::vector<bool>(colonnes));                             // ... rempli avant de changer la grille

    for (int ligne = 0; ligne < lignes; ++ligne) {                        // 1er passage : pour chaque ligne
        for (int colonne = 0; colonne < colonnes; ++colonne) {            // Pour chaque case
            const Etat& etatActuel = grille.cellule(ligne, colonne).direEtat();  // État actuel de la cellule
            const int voisines = grille.compterVoisinesVivantes(ligne, colonne);  // Nombre de voisines vivantes

            prochainesCellulesVivantes[ligne][colonne] =                  // On note dans le tableau...
                regle.prochainEtat(etatActuel, voisines).estVivante();    // ... si la règle la rend vivante
        }                                                                 // Fin de la boucle des colonnes
    }                                                                     // Fin de la boucle des lignes

    bool changement = false;                                              // Passe à vrai si une cellule change

    for (int ligne = 0; ligne < lignes; ++ligne) {                        // 2e passage : on applique les états
        for (int colonne = 0; colonne < colonnes; ++colonne) {            // Pour chaque case
            Cellule& cellule = grille.cellule(ligne, colonne);            // La vraie cellule de la grille
            const bool seraVivante = prochainesCellulesVivantes[ligne][colonne];  // Son état futur

            if (cellule.direEtat().estVivante() != seraVivante) {         // Si l'état change
                changement = true;                                        // Il y a eu un changement
            }                                                             // Fin du if

            if (seraVivante) {                                            // Si elle doit être vivante
                cellule.changerEtat(Vivante::unique());                   // Elle devient vivante
            } else {                                                      // Sinon
                cellule.changerEtat(Morte::unique());                     // Elle devient morte
            }                                                             // Fin du if/else
        }                                                                 // Fin de la boucle des colonnes
    }                                                                     // Fin de la boucle des lignes

    return changement;                                                    // Vrai si la grille a bougé
}                                                                         // Fin de avancerTour

int Jeu::lancerPartie(int nombreToursMax) {                               // Joue la partie, renvoie le nombre de tours
    int tour = 0;                                                         // Compteur de tours
    bool changement = true;                                               // Vrai pour entrer dans la boucle

    while (tour < nombreToursMax && changement) {                         // Jusqu'au max ou jusqu'à une grille stable
        changement = avancerTour();                                       // Joue un tour
        tour++;                                                           // Un tour de plus
        affichage.afficher(grille);                                       // Polymorphisme : console ou graphique
    }                                                                     // Fin du while

    return tour;                                                          // Nombre de tours joués
}                                                                         // Fin de lancerPartie

const Grille& Jeu::lireGrille() const {                                   // Renvoie la grille (lecture seule)
    return grille;                                                        // La vraie grille, pas une copie
}                                                                         // Fin de lireGrille
