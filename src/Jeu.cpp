#include "Jeu.h"                                                          // On donne accès au compilateur à Jeu.h, pour qu'il connaisse la classe Jeu dont on écrit le code ici.

#include <vector>                                                         // On donne accès à la bibliothèque vector, pour le tableau temporaire des prochains états.

#include "Morte.h"                                                        // On donne accès au compilateur à Morte.h, parce qu'on remet des cellules à l'unique Morte.
#include "Vivante.h"                                                      // On donne accès au compilateur à Vivante.h, parce qu'on met des cellules à l'unique Vivante.

Jeu::Jeu(const Grille& grilleInitiale, const Regle& regleChoisie, Affichage& affichageChoisi)  // Le constructeur de la classe Jeu, avec comme paramètres la référence non modifiable de la grille de départ, celle de la règle, et la référence de l'affichage.
    : grille(grilleInitiale), regle(regleChoisie), affichage(affichageChoisi) {}  // Liste d'initialisation : on remplit les attributs avant d'entrer dans le constructeur. grille reçoit une copie de la grille de départ, regle et affichage sont reliés aux objets reçus. Obligatoire pour les références, qui doivent être reliées dès leur création. {} = le constructeur n'a rien d'autre à faire.

bool Jeu::avancerTour() {                                                 // La méthode avancerTour de la classe Jeu, qui renvoie vrai ou faux (vrai si au moins une cellule a changé) et qui calcule la génération suivante.
    const int lignes = grille.nombreLignes();                             // On range le nombre de lignes de la grille dans la constante lignes.
    const int colonnes = grille.nombreColonnes();                         // On range le nombre de colonnes de la grille dans la constante colonnes.

    std::vector<std::vector<bool>> prochainesCellulesVivantes(            // On crée un tableau 2D temporaire de vrai/faux qui va noter, pour chaque case, si elle sera vivante au tour suivant...
        lignes, std::vector<bool>(colonnes));                             // ... avec lignes lignes de colonnes cases. On note d'abord tout, puis on applique, sinon on changerait des cellules pendant que les voisines comptent encore.

    for (int ligne = 0; ligne < lignes; ++ligne) {                        // Premier passage. On initialise ligne à 0, puis tant que ligne est inférieur au nombre de lignes, on ajoute 1 : on passe sur chaque ligne.
        for (int colonne = 0; colonne < colonnes; ++colonne) {            // On initialise colonne à 0, puis tant que colonne est inférieur au nombre de colonnes, on ajoute 1 : on passe sur chaque case.
            const Etat& etatActuel = grille.cellule(ligne, colonne).direEtat();  // On récupère la référence non modifiable de l'état actuel de la cellule (sa vraie Vivante ou Morte).
            const int voisines = grille.compterVoisinesVivantes(ligne, colonne);  // On compte ses voisines vivantes et on range le nombre dans la constante voisines.

            prochainesCellulesVivantes[ligne][colonne] =                  // On note dans le tableau temporaire, à cette position...
                regle.prochainEtat(etatActuel, voisines).estVivante();    // ... si la règle dit que la cellule sera vivante au tour suivant (la règle renvoie un état, on lui demande s'il est vivant).
        }                                                                 // Fin de la boucle for imbriquée du premier passage (colonnes).
    }                                                                     // Fin de la boucle for du premier passage (lignes).

    bool changement = false;                                              // On crée la variable changement qui vaut faux au départ : elle passera à vrai si une cellule change.

    for (int ligne = 0; ligne < lignes; ++ligne) {                        // Deuxième passage, pour appliquer les nouveaux états. On initialise ligne à 0, puis tant que ligne est inférieur au nombre de lignes, on ajoute 1.
        for (int colonne = 0; colonne < colonnes; ++colonne) {            // On initialise colonne à 0, puis tant que colonne est inférieur au nombre de colonnes, on ajoute 1 : on passe sur chaque case.
            Cellule& cellule = grille.cellule(ligne, colonne);            // On récupère la référence de la vraie cellule de la grille à cette position (modifiable).
            const bool seraVivante = prochainesCellulesVivantes[ligne][colonne];  // On lit dans le tableau temporaire si cette cellule sera vivante, et on le range dans seraVivante.

            if (cellule.direEtat().estVivante() != seraVivante) {         // Si l'état actuel de la cellule est différent de son état futur (!= = différent de).
                changement = true;                                        // Alors il y a eu un changement : on met changement à vrai.
            }                                                             // Fin du if « la cellule change ».

            if (seraVivante) {                                            // Si la cellule doit être vivante.
                cellule.changerEtat(Vivante::unique());                   // On change son état en l'unique Vivante.
            } else {                                                      // Sinon (elle doit être morte).
                cellule.changerEtat(Morte::unique());                     // On change son état en l'unique Morte.
            }                                                             // Fin du if/else qui applique le nouvel état.
        }                                                                 // Fin de la boucle for imbriquée du deuxième passage (colonnes).
    }                                                                     // Fin de la boucle for du deuxième passage (lignes).

    return changement;                                                    // On renvoie changement : vrai si au moins une cellule a changé, faux si la grille n'a pas bougé.
}                                                                         // Fin de la méthode avancerTour de Jeu.

int Jeu::lancerPartie(int nombreToursMax) {                               // La méthode lancerPartie de la classe Jeu, qui renvoie un entier (le nombre de tours joués) et qui a comme paramètre le nombre de tours maximum.
    int tour = 0;                                                         // On initialise le compteur de tours à 0.
    bool changement = true;                                               // On met changement à vrai au départ, pour entrer au moins une fois dans la boucle.

    while (tour < nombreToursMax && changement) {                         // Tant qu'on n'a pas atteint le nombre de tours maximum et que la grille a encore changé au dernier tour (&& = et).
        changement = avancerTour();                                       // On calcule la génération suivante et on range dans changement si quelque chose a bougé.
        tour++;                                                           // On augmente le compteur de tours de 1.
        affichage.afficher(grille);                                       // On affiche la nouvelle génération. affichage est une référence vers Affichage : c'est le afficher de sa vraie classe (SortieConsole ou SortieGraphique) qui est lancé.
    }                                                                     // Fin de la boucle while des tours.

    return tour;                                                          // On renvoie le nombre de tours joués.
}                                                                         // Fin de la méthode lancerPartie de Jeu.

const Grille& Jeu::lireGrille() const {                                   // La méthode lireGrille de la classe Jeu, qui renvoie la référence non modifiable de la grille et promet de ne pas modifier le jeu.
    return grille;                                                        // On renvoie la grille actuelle du jeu (la vraie, pas une copie, mais en lecture seule).
}                                                                         // Fin de la méthode lireGrille de Jeu.
