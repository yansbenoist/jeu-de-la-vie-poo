#include "Jeu.h"
#include "LecteurFichier.h"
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

// Test unitaire paramétré par la grille attendue et le nombre d'itérations :
// part du fichier de départ, joue nombreTours tours, compare avec le fichier attendu.
bool verifierFichiers(const std::string& cheminDepart, const std::string& cheminAttendu,
                      int nombreTours) {
    LecteurFichier lecteur;
    Grille depart = lecteur.lireFichier(cheminDepart);
    Grille attendue = lecteur.lireFichier(cheminAttendu);

    RegleConway regle;
    AffichageVide affichage;
    Jeu jeu(depart, regle, affichage);
    for (int tour = 0; tour < nombreTours; ++tour) {
        jeu.avancerTour();
    }

    const Grille& resultat = jeu.lireGrille();
    if (resultat.nombreLignes() != attendue.nombreLignes() ||
        resultat.nombreColonnes() != attendue.nombreColonnes()) {
        return false;
    }
    for (int l = 0; l < resultat.nombreLignes(); ++l) {
        for (int c = 0; c < resultat.nombreColonnes(); ++c) {
            if (resultat.cellule(l, c).direEtat().estVivante() !=
                attendue.cellule(l, c).direEtat().estVivante()) {
                return false;
            }
        }
    }
    return true;
}

int echecs = 0;

void tester(const std::string& nom, bool reussi) {
    std::cout << (reussi ? "OK     " : "ECHEC  ") << nom << "\n";
    if (!reussi) {
        echecs++;
    }
}

int main() {
    const char* horizontal[] = {"00000", "00000", "01110", "00000", "00000"};
    const char* vertical[]   = {"00000", "00100", "00100", "00100", "00000"};
    const char* bloc[]       = {"00000", "01100", "01100", "00000", "00000"};

    tester("clignotant horizontal -> vertical en 1 tour", verifier(horizontal, vertical, 1, true));
    tester("clignotant revient a l'horizontale en 2 tours", verifier(horizontal, horizontal, 2, true));
    tester("bloc stable des le 1er tour", verifier(bloc, bloc, 1, false));
    tester("fichier clignotant apres 1 tour",
           verifierFichiers("exemples/clignotant.txt", "tests/donnees/clignotant_apres_1.txt", 1));
    tester("fichier clignotant apres 2 tours",
           verifierFichiers("exemples/clignotant.txt", "exemples/clignotant.txt", 2));
    tester("fichier planeur de l'enonce apres 4 tours",
           verifierFichiers("exemples/planeur.txt", "tests/donnees/planeur_apres_4.txt", 4));

    if (echecs > 0) {
        std::cerr << echecs << " test(s) en echec.\n";
        return 1;
    }
    std::cout << "Tous les tests passent.\n";
    return 0;
}
