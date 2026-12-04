#include "Jeu.h"
#include "RegleConway.h"
#include "Vivante.h"

#include <iostream>

// Affichage qui ne fait rien : le test regarde seulement la grille.
class AffichageVide : public Affichage {
public:
    void afficher(const Grille&) override {}
};

bool verifier(const char* const depart[], const char* const attendu[],
              int nombreTours, bool changementAttendu) {
    Grille grille(5, 5);
    for (int l = 0; l < 5; ++l) {
        for (int c = 0; c < 5; ++c) {
            if (depart[l][c] == '1') {
                grille.cellule(l, c).changerEtat(Vivante::unique());
            }
        }
    }

    RegleConway regle;
    AffichageVide affichage;
    Jeu jeu(grille, regle, affichage);
    bool changement = false;
    for (int tour = 0; tour < nombreTours; ++tour) {
        changement = jeu.avancerTour();
    }

    const Grille& resultat = jeu.lireGrille();
    for (int l = 0; l < 5; ++l) {
        for (int c = 0; c < 5; ++c) {
            bool vivante = resultat.cellule(l, c).direEtat().estVivante();
            if (vivante != (attendu[l][c] == '1')) {
                return false;
            }
        }
    }

    return changement == changementAttendu;
}

int main() {
    const char* horizontal[] = {"00000", "00000", "01110", "00000", "00000"};
    const char* vertical[]   = {"00000", "00100", "00100", "00100", "00000"};
    const char* bloc[]       = {"00000", "01100", "01100", "00000", "00000"};

    if (!verifier(horizontal, vertical, 1, true) ||
        !verifier(horizontal, horizontal, 2, true) ||
        !verifier(bloc, bloc, 1, false)) {
        std::cerr << "Un test a echoue.\n";
        return 1;
    }

    std::cout << "Tous les tests passent.\n";
    return 0;
}
