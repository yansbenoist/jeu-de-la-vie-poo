#include "Jeu.h"                                                          // Pour faire tourner le jeu
#include "LecteurFichier.h"                                               // Pour lire les fichiers
#include "RegleConway.h"                                                  // La règle du jeu de la vie
#include "Vivante.h"                                                      // Pour rendre des cellules vivantes

#include <iostream>                                                       // Écrire les résultats

// Affichage qui ne fait rien : le test regarde seulement la grille.
class AffichageVide : public Affichage {                                  // Hérite d'Affichage, n'affiche rien
public:                                                                   // Accessible de l'extérieur
    void afficher(const Grille&) override {}                              // Redéfinition vide
};                                                                        // Fin de la classe AffichageVide

bool verifier(const char* const depart[], const char* const attendu[],    // Grilles de départ et attendue en texte...
              int nombreTours, bool changementAttendu) {                  // ... nombre de tours et changement attendu
    Grille grille(5, 5);                                                  // Grille 5 x 5 toute morte
    for (int l = 0; l < 5; ++l) {                                         // Pour chaque ligne
        for (int c = 0; c < 5; ++c) {                                     // Pour chaque case
            if (depart[l][c] == '1') {                                    // Si la case vaut '1'
                grille.cellule(l, c).changerEtat(Vivante::unique());      // La cellule devient vivante
            }                                                             // Fin du if
        }                                                                 // Fin de la boucle des colonnes
    }                                                                     // Fin de la boucle des lignes

    RegleConway regle;                                                    // La règle
    AffichageVide affichage;                                              // L'affichage vide
    Jeu jeu(grille, regle, affichage);                                    // Le jeu
    bool changement = false;                                              // Résultat du dernier tour
    for (int tour = 0; tour < nombreTours; ++tour) {                      // On joue nombreTours tours
        changement = jeu.avancerTour();                                   // Vrai si la grille a bougé
    }                                                                     // Fin de la boucle

    const Grille& resultat = jeu.lireGrille();                            // Grille obtenue
    for (int l = 0; l < 5; ++l) {                                         // Pour chaque ligne
        for (int c = 0; c < 5; ++c) {                                     // Pour chaque case
            bool vivante = resultat.cellule(l, c).direEtat().estVivante();  // Case obtenue vivante ?
            if (vivante != (attendu[l][c] == '1')) {                      // Différente de l'attendue ?
                return false;                                             // Test raté
            }                                                             // Fin du if
        }                                                                 // Fin de la boucle des colonnes
    }                                                                     // Fin de la boucle des lignes

    return changement == changementAttendu;                               // Réussi si le changement est aussi le bon
}                                                                         // Fin de verifier

// Test paramétré par la grille attendue et le nombre d'itérations :
// lit le départ, joue les tours, compare avec le fichier attendu.
bool verifierFichiers(const std::string& cheminDepart, const std::string& cheminAttendu,  // Chemins des fichiers de départ et attendu...
                      int nombreTours) {                                  // ... et nombre de tours
    LecteurFichier lecteur;                                               // Lecteur de fichiers
    Grille depart = lecteur.lireFichier(cheminDepart);                    // Grille de départ
    Grille attendue = lecteur.lireFichier(cheminAttendu);                 // Grille attendue

    RegleConway regle;                                                    // La règle
    AffichageVide affichage;                                              // L'affichage vide
    Jeu jeu(depart, regle, affichage);                                    // Le jeu
    for (int tour = 0; tour < nombreTours; ++tour) {                      // On joue nombreTours tours
        jeu.avancerTour();                                                // Un tour
    }                                                                     // Fin de la boucle

    const Grille& resultat = jeu.lireGrille();                            // Grille obtenue
    if (resultat.nombreLignes() != attendue.nombreLignes() ||             // Pas le même nombre de lignes...
        resultat.nombreColonnes() != attendue.nombreColonnes()) {         // ... ou de colonnes
        return false;                                                     // Test raté
    }                                                                     // Fin du if
    for (int l = 0; l < resultat.nombreLignes(); ++l) {                   // Pour chaque ligne
        for (int c = 0; c < resultat.nombreColonnes(); ++c) {             // Pour chaque case
            if (resultat.cellule(l, c).direEtat().estVivante() !=         // Case obtenue...
                attendue.cellule(l, c).direEtat().estVivante()) {         // ... différente de l'attendue
                return false;                                             // Test raté
            }                                                             // Fin du if
        }                                                                 // Fin de la boucle des colonnes
    }                                                                     // Fin de la boucle des lignes
    return true;                                                          // Tout est identique : test réussi
}                                                                         // Fin de verifierFichiers

int echecs = 0;                                                           // Nombre de tests ratés

void tester(const std::string& nom, bool reussi) {                        // Affiche le résultat d'un test
    std::cout << (reussi ? "OK     " : "ECHEC  ") << nom << "\n";         // OK ou ECHEC, puis le nom
    if (!reussi) {                                                        // Si le test a raté
        echecs++;                                                         // Un échec de plus
    }                                                                     // Fin du if
}                                                                         // Fin de tester

int main() {                                                              // Programme des tests
    const char* horizontal[] = {"00000", "00000", "01110", "00000", "00000"};  // Clignotant couché
    const char* vertical[]   = {"00000", "00100", "00100", "00100", "00000"};  // Clignotant debout
    const char* bloc[]       = {"00000", "01100", "01100", "00000", "00000"};  // Bloc (ne bouge jamais)

    tester("clignotant horizontal -> vertical en 1 tour", verifier(horizontal, vertical, 1, true));  // Horizontal -> vertical en 1 tour
    tester("clignotant revient a l'horizontale en 2 tours", verifier(horizontal, horizontal, 2, true));  // Revient à l'horizontale en 2 tours
    tester("bloc stable des le 1er tour", verifier(bloc, bloc, 1, false));  // Le bloc ne bouge pas
    tester("fichier clignotant apres 1 tour",                             // Fichier clignotant après 1 tour...
           verifierFichiers("exemples/clignotant.txt", "tests/donnees/clignotant_apres_1.txt", 1));  // ... comparé à clignotant_apres_1.txt
    tester("fichier clignotant apres 2 tours",                            // Fichier clignotant après 2 tours...
           verifierFichiers("exemples/clignotant.txt", "exemples/clignotant.txt", 2));  // ... revenu au départ
    tester("fichier planeur de l'enonce apres 4 tours",                   // Planeur de l'énoncé après 4 tours...
           verifierFichiers("exemples/planeur.txt", "tests/donnees/planeur_apres_4.txt", 4));  // ... décalé d'une case

    if (echecs > 0) {                                                     // Si un test a raté
        std::cerr << echecs << " test(s) en echec.\n";                    // Nombre d'échecs
        return 1;                                                         // Arrêt avec erreur
    }                                                                     // Fin du if
    std::cout << "Tous les tests passent.\n";                             // Tout est bon
    return 0;                                                             // Fin sans erreur
}                                                                         // Fin du main
