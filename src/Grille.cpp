#include "Morte.h"
#include "Grille.h"

Grille::Grille(int lignesVoulues,int colonnesVoulues) {
nbLignes = lignesVoulues;
nbColonnes = colonnesVoulues;
cellules = std::vector<std::vector<Cellule>>(lignesVoulues, std::vector<Cellule>(colonnesVoulues, Cellule(Morte::unique())));

}
Cellule& Grille::cellule(int ligne, int colonne) { 
    return cellules[ligne][colonne] ; 
}
int Grille::compterVoisinesVivantes(int ligne, int colonne) const {
    int compteur = 0;
    for (int l = -1; l <=1; l++){
        for (int c = -1; c <=1; c++){
            if((l == 0)&&(c == 0)) {
                continue;
            }
            int ligneVoisine = ligne + l;
            int colonneVoisine = colonne + c;
            if ((ligneVoisine < 0) || (ligneVoisine >= nbLignes) || (colonneVoisine < 0) || (colonneVoisine >= nbColonnes)){
                continue;
            }
            if (cellule(ligneVoisine, colonneVoisine).direEtat().estVivante() )
                compteur++;
        }
    }

    return compteur;
}
int Grille::nombreLignes() const {
    return nbLignes;
}
int Grille::nombreColonnes() const {
    return nbColonnes;
}
const Cellule& Grille::cellule(int ligne, int colonne) const { 
    return cellules[ligne][colonne] ; 
}
