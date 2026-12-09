#include "Morte.h"                                                        // Pour remplir avec l'unique Morte
#include "Grille.h"                                                       // Pour connaître la classe Grille

Grille::Grille(int lignesVoulues,int colonnesVoulues) {                   // Constructeur de Grille
nbLignes = lignesVoulues;                                                 // Nombre de lignes
nbColonnes = colonnesVoulues;                                             // Nombre de colonnes
cellules = std::vector<std::vector<Cellule>>(lignesVoulues, std::vector<Cellule>(colonnesVoulues, Cellule(Morte::unique())));  // Remplit la grille de cellules mortes

}                                                                         // Fin du constructeur
Cellule& Grille::cellule(int ligne, int colonne) {                        // Renvoie la cellule (modifiable)
    return cellules[ligne][colonne] ;                                     // Ligne puis colonne, à partir de 0
}                                                                         // Fin de cellule
int Grille::compterVoisinesVivantes(int ligne, int colonne) const {       // Compte les voisines vivantes
    int compteur = 0;                                                     // Compteur à 0
    for (int l = -1; l <=1; l++){                                         // Décalage de ligne : -1, 0, 1
        for (int c = -1; c <=1; c++){                                     // Décalage de colonne : -1, 0, 1
            if((l == 0)&&(c == 0)) {                                      // C'est la cellule elle-même
                continue;                                                 // On ne la compte pas
            }                                                             // Fin du if
            int ligneVoisine = ligne + l;                                 // Ligne de la voisine
            int colonneVoisine = colonne + c;                             // Colonne de la voisine
            if ((ligneVoisine < 0) || (ligneVoisine >= nbLignes) || (colonneVoisine < 0) || (colonneVoisine >= nbColonnes)){  // Voisine hors de la grille
                continue;                                                 // On la saute
            }                                                             // Fin du if
            if (cellule(ligneVoisine, colonneVoisine).direEtat().estVivante() )  // Si la voisine est vivante
                compteur++;                                               // On ajoute 1
        }                                                                 // Fin de la boucle des colonnes
    }                                                                     // Fin de la boucle des lignes

    return compteur;                                                      // Entre 0 et 8
}                                                                         // Fin de compterVoisinesVivantes
int Grille::nombreLignes() const {                                        // Renvoie le nombre de lignes
    return nbLignes;                                                      // Attribut privé, lu par cette méthode
}                                                                         // Fin de nombreLignes
int Grille::nombreColonnes() const {                                      // Renvoie le nombre de colonnes
    return nbColonnes;                                                    // Attribut privé, lu par cette méthode
}                                                                         // Fin de nombreColonnes
const Cellule& Grille::cellule(int ligne, int colonne) const {            // Renvoie la cellule (lecture seule)
    return cellules[ligne][colonne] ;                                     // Ligne puis colonne, à partir de 0
}                                                                         // Fin de cellule (lecture seule)
