#include "Jeu.h"                                                          // On donne accès au compilateur à Jeu.h, pour faire tourner le jeu dans les tests.
#include "LecteurFichier.h"                                               // On donne accès au compilateur à LecteurFichier.h, pour lire les fichiers de départ et les fichiers attendus.
#include "RegleConway.h"                                                  // On donne accès au compilateur à RegleConway.h, pour jouer avec la règle du jeu de la vie.
#include "Vivante.h"                                                      // On donne accès au compilateur à Vivante.h, pour rendre des cellules vivantes à la main.

#include <iostream>                                                       // On donne accès à la bibliothèque iostream, pour écrire les résultats des tests dans la console.

// Affichage qui ne fait rien : le test regarde seulement la grille.
class AffichageVide : public Affichage {                                  // On crée la classe AffichageVide, qui hérite de la classe Affichage. Le Jeu a besoin d'un affichage, mais dans un test on ne veut rien montrer.
public:                                                                   // Ce qui suit est accessible depuis l'extérieur de la classe AffichageVide.
    void afficher(const Grille&) override {}                              // La méthode afficher de AffichageVide, qui reçoit une grille par référence non modifiable et ne fait rien ({} vide). override : c'est la redéfinition de la méthode de la classe mère Affichage.
};                                                                        // Fin de la classe AffichageVide.

bool verifier(const char* const depart[], const char* const attendu[],    // La fonction verifier, qui renvoie vrai si le test réussit. Paramètres : la grille de départ et la grille attendue, écrites comme 5 textes de 5 caractères '0' ou '1' (un texte par ligne)...
              int nombreTours, bool changementAttendu) {                  // ... le nombre de tours à jouer, et si on s'attend à ce que le dernier tour ait changé quelque chose.
    Grille grille(5, 5);                                                  // On crée une grille de 5 lignes et 5 colonnes, toute morte au départ.
    for (int l = 0; l < 5; ++l) {                                         // On initialise l à 0, puis tant que l est inférieur à 5, on ajoute 1 : on passe sur chaque ligne.
        for (int c = 0; c < 5; ++c) {                                     // On initialise c à 0, puis tant que c est inférieur à 5, on ajoute 1 : on passe sur chaque case de la ligne.
            if (depart[l][c] == '1') {                                    // Si dans la grille de départ, le caractère à la ligne l, colonne c est un '1'.
                grille.cellule(l, c).changerEtat(Vivante::unique());      // On rend la cellule à cette position vivante (l'unique Vivante).
            }                                                             // Fin du if « case à 1 ».
        }                                                                 // Fin de la boucle for imbriquée (colonnes).
    }                                                                     // Fin de la boucle for (lignes).

    RegleConway regle;                                                    // On crée un objet regle de la classe RegleConway.
    AffichageVide affichage;                                              // On crée un objet affichage de la classe AffichageVide, qui n'affiche rien.
    Jeu jeu(grille, regle, affichage);                                    // On crée un objet jeu de la classe Jeu, avec la grille, la règle et l'affichage vide.
    bool changement = false;                                              // On crée la variable changement à faux : elle gardera le résultat du dernier tour.
    for (int tour = 0; tour < nombreTours; ++tour) {                      // On initialise tour à 0, puis tant que tour est inférieur au nombre de tours demandé, on ajoute 1.
        changement = jeu.avancerTour();                                   // On joue un tour et on range dans changement si la grille a bougé.
    }                                                                     // Fin de la boucle for des tours.

    const Grille& resultat = jeu.lireGrille();                            // On récupère la référence non modifiable de la grille obtenue après les tours, sous le nom resultat.
    for (int l = 0; l < 5; ++l) {                                         // On initialise l à 0, puis tant que l est inférieur à 5, on ajoute 1 : on passe sur chaque ligne.
        for (int c = 0; c < 5; ++c) {                                     // On initialise c à 0, puis tant que c est inférieur à 5, on ajoute 1 : on passe sur chaque case de la ligne.
            bool vivante = resultat.cellule(l, c).direEtat().estVivante();  // On range dans vivante si la cellule obtenue à cette position est vivante.
            if (vivante != (attendu[l][c] == '1')) {                      // Si ce qu'on a obtenu est différent de ce qui était attendu ('1' attendu = vivante attendue).
                return false;                                             // On renvoie faux : le test a échoué.
            }                                                             // Fin du if « case différente ».
        }                                                                 // Fin de la boucle for imbriquée (colonnes).
    }                                                                     // Fin de la boucle for (lignes).

    return changement == changementAttendu;                               // Toutes les cases sont bonnes : on renvoie vrai seulement si le changement du dernier tour est aussi celui attendu.
}                                                                         // Fin de la fonction verifier.

// Test unitaire paramétré par la grille attendue et le nombre d'itérations :
// part du fichier de départ, joue nombreTours tours, compare avec le fichier attendu.
bool verifierFichiers(const std::string& cheminDepart, const std::string& cheminAttendu,  // La fonction verifierFichiers, qui renvoie vrai si le test réussit. Paramètres : le chemin du fichier de départ et celui du fichier attendu (références non modifiables)...
                      int nombreTours) {                                  // ... et le nombre de tours à jouer.
    LecteurFichier lecteur;                                               // On crée un objet lecteur de la classe LecteurFichier.
    Grille depart = lecteur.lireFichier(cheminDepart);                    // On lit le fichier de départ et on range la grille obtenue dans depart.
    Grille attendue = lecteur.lireFichier(cheminAttendu);                 // On lit le fichier attendu et on range la grille obtenue dans attendue.

    RegleConway regle;                                                    // On crée un objet regle de la classe RegleConway.
    AffichageVide affichage;                                              // On crée un objet affichage de la classe AffichageVide, qui n'affiche rien.
    Jeu jeu(depart, regle, affichage);                                    // On crée un objet jeu de la classe Jeu, avec la grille de départ, la règle et l'affichage vide.
    for (int tour = 0; tour < nombreTours; ++tour) {                      // On initialise tour à 0, puis tant que tour est inférieur au nombre de tours demandé, on ajoute 1.
        jeu.avancerTour();                                                // On joue un tour.
    }                                                                     // Fin de la boucle for des tours.

    const Grille& resultat = jeu.lireGrille();                            // On récupère la référence non modifiable de la grille obtenue après les tours, sous le nom resultat.
    if (resultat.nombreLignes() != attendue.nombreLignes() ||             // Si le nombre de lignes obtenu est différent de celui attendu...
        resultat.nombreColonnes() != attendue.nombreColonnes()) {         // ... ou si le nombre de colonnes obtenu est différent de celui attendu.
        return false;                                                     // On renvoie faux : les grilles n'ont même pas la même taille.
    }                                                                     // Fin du if « tailles différentes ».
    for (int l = 0; l < resultat.nombreLignes(); ++l) {                   // On initialise l à 0, puis tant que l est inférieur au nombre de lignes, on ajoute 1 : on passe sur chaque ligne.
        for (int c = 0; c < resultat.nombreColonnes(); ++c) {             // On initialise c à 0, puis tant que c est inférieur au nombre de colonnes, on ajoute 1 : on passe sur chaque case.
            if (resultat.cellule(l, c).direEtat().estVivante() !=         // Si l'état (vivante ou non) de la case obtenue...
                attendue.cellule(l, c).direEtat().estVivante()) {         // ... est différent de l'état de la même case dans la grille attendue.
                return false;                                             // On renvoie faux : le test a échoué.
            }                                                             // Fin du if « case différente ».
        }                                                                 // Fin de la boucle for imbriquée (colonnes).
    }                                                                     // Fin de la boucle for (lignes).
    return true;                                                          // Toutes les cases sont identiques : on renvoie vrai, le test a réussi.
}                                                                         // Fin de la fonction verifierFichiers.

int echecs = 0;                                                           // Variable globale (visible dans tout le fichier) qui compte le nombre de tests ratés. Elle démarre à 0.

void tester(const std::string& nom, bool reussi) {                        // La fonction tester, qui renvoie un void. Elle reçoit le nom du test et s'il a réussi, et écrit le résultat.
    std::cout << (reussi ? "OK     " : "ECHEC  ") << nom << "\n";         // On écrit dans la console « OK » si le test a réussi, sinon « ECHEC » (condition ? si vrai : si faux), puis le nom du test et un retour à la ligne.
    if (!reussi) {                                                        // Si le test n'a pas réussi.
        echecs++;                                                         // On augmente de 1 le nombre de tests ratés.
    }                                                                     // Fin du if « test raté ».
}                                                                         // Fin de la fonction tester.

int main() {                                                              // La fonction main du programme de tests, là où il démarre.
    const char* horizontal[] = {"00000", "00000", "01110", "00000", "00000"};  // Une grille de 5 x 5 avec 3 cellules vivantes à l'horizontale au milieu (le clignotant couché).
    const char* vertical[]   = {"00000", "00100", "00100", "00100", "00000"};  // Une grille de 5 x 5 avec 3 cellules vivantes à la verticale au milieu (le clignotant debout).
    const char* bloc[]       = {"00000", "01100", "01100", "00000", "00000"};  // Une grille de 5 x 5 avec un carré de 4 cellules vivantes (le bloc, qui ne bouge jamais).

    tester("clignotant horizontal -> vertical en 1 tour", verifier(horizontal, vertical, 1, true));  // Test : le clignotant horizontal doit devenir vertical en 1 tour, avec un changement.
    tester("clignotant revient a l'horizontale en 2 tours", verifier(horizontal, horizontal, 2, true));  // Test : après 2 tours, le clignotant doit être revenu à l'horizontale, avec un changement au dernier tour.
    tester("bloc stable des le 1er tour", verifier(bloc, bloc, 1, false));  // Test : le bloc ne doit pas bouger, donc aucun changement dès le 1er tour.
    tester("fichier clignotant apres 1 tour",                             // Test avec des fichiers : le clignotant du fichier d'exemple après 1 tour...
           verifierFichiers("exemples/clignotant.txt", "tests/donnees/clignotant_apres_1.txt", 1));  // ... doit être égal à la grille du fichier clignotant_apres_1.txt.
    tester("fichier clignotant apres 2 tours",                            // Test avec des fichiers : le clignotant du fichier d'exemple après 2 tours...
           verifierFichiers("exemples/clignotant.txt", "exemples/clignotant.txt", 2));  // ... doit être revenu à son état de départ.
    tester("fichier planeur de l'enonce apres 4 tours",                   // Test avec des fichiers : le planeur de l'énoncé après 4 tours...
           verifierFichiers("exemples/planeur.txt", "tests/donnees/planeur_apres_4.txt", 4));  // ... doit être égal à la grille du fichier planeur_apres_4.txt (le même planeur décalé d'une case).

    if (echecs > 0) {                                                     // Si au moins un test a raté.
        std::cerr << echecs << " test(s) en echec.\n";                    // On écrit dans la console des erreurs combien de tests ont raté.
        return 1;                                                         // On arrête le programme avec le code 1, qui veut dire « erreur ».
    }                                                                     // Fin du if « tests ratés ».
    std::cout << "Tous les tests passent.\n";                             // On écrit dans la console que tous les tests passent.
    return 0;                                                             // On arrête le programme avec le code 0, qui veut dire « tout s'est bien passé ».
}                                                                         // Fin de la fonction main des tests.
