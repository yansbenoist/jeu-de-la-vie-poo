#include "Jeu.h"

#include <vector>

#include "Morte.h"
#include "Vivante.h"

Jeu::Jeu(const Grille& grilleInitiale, const Regle& regleChoisie, Affichage& affichageChoisi)
    : grille(grilleInitiale), regle(regleChoisie), affichage(affichageChoisi) {}

bool Jeu::avancerTour() {
    const int lignes = grille.nombreLignes();
    const int colonnes = grille.nombreColonnes();

    std::vector<std::vector<bool>> prochainesCellulesVivantes(
        lignes, std::vector<bool>(colonnes));

    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            const Etat& etatActuel = grille.cellule(ligne, colonne).direEtat();
            const int voisines = grille.compterVoisinesVivantes(ligne, colonne);

            prochainesCellulesVivantes[ligne][colonne] =
                regle.prochainEtat(etatActuel, voisines).estVivante();
        }
    }

    bool changement = false;

    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            Cellule& cellule = grille.cellule(ligne, colonne);
            const bool seraVivante = prochainesCellulesVivantes[ligne][colonne];

            if (cellule.direEtat().estVivante() != seraVivante) {
                changement = true;
            }

            if (seraVivante) {
                cellule.changerEtat(Vivante::unique());
            } else {
                cellule.changerEtat(Morte::unique());
            }
        }
    }

    return changement;
}

int Jeu::lancerPartie(int nombreToursMax) {
    int tour = 0;
    bool changement = true;

    while (tour < nombreToursMax && changement) {
        changement = avancerTour();
        tour++;
        affichage.afficher(grille);
    }

    return tour;
}

const Grille& Jeu::lireGrille() const {
    return grille;
}