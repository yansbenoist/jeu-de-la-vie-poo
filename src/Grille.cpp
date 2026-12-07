#include "Morte.h"                                                        // On donne accès au compilateur à Morte.h, parce que le constructeur remplit la grille avec l'unique Morte.
#include "Grille.h"                                                       // On donne accès au compilateur à Grille.h, pour qu'il connaisse la classe Grille dont on écrit le code ici.

Grille::Grille(int lignesVoulues,int colonnesVoulues) {                   // Le constructeur de la classe Grille, avec comme paramètres le nombre de lignes voulues et de colonnes voulues (type int).
nbLignes = lignesVoulues;                                                 // On range le nombre de lignes voulues dans l'attribut nbLignes.
nbColonnes = colonnesVoulues;                                             // On range le nombre de colonnes voulues dans l'attribut nbColonnes.
cellules = std::vector<std::vector<Cellule>>(lignesVoulues, std::vector<Cellule>(colonnesVoulues, Cellule(Morte::unique())));  // On remplit la grille de cellules mortes. On lit de l'intérieur : une cellule morte modèle, copiée colonnesVoulues fois pour faire une ligne, et cette ligne copiée lignesVoulues fois. Le modèle est obligatoire car on ne peut pas créer une Cellule sans état.

}                                                                         // Fin du constructeur de Grille.
Cellule& Grille::cellule(int ligne, int colonne) {                        // La méthode cellule de la classe Grille, qui renvoie la référence d'une Cellule (la vraie, donc modifiable) à la position ligne, colonne.
    return cellules[ligne][colonne] ;                                     // On retourne la cellule à cette position : d'abord la ligne, puis la colonne dans cette ligne (on compte à partir de 0).
}                                                                         // Fin de la méthode cellule (version modifiable) de Grille.
int Grille::compterVoisinesVivantes(int ligne, int colonne) const {       // La méthode compterVoisinesVivantes de la classe Grille, qui renvoie un entier, avec comme paramètres ligne et colonne de type int, et qui promet de ne pas modifier la grille.
    int compteur = 0;                                                     // On initialise un compteur de voisines vivantes à 0.
    for (int l = -1; l <=1; l++){                                         // On démarre avec l = -1, puis tant que l est inférieur ou égal à 1, on ajoute 1 à l. l = décalage de ligne : -1 au-dessus, 0 même ligne, 1 en dessous.
        for (int c = -1; c <=1; c++){                                     // On démarre avec c = -1, puis tant que c est inférieur ou égal à 1, on ajoute 1 à c. c = décalage de colonne : -1 à gauche, 0 même colonne, 1 à droite. Avec l, on fait le tour des 9 cases du carré 3 x 3.
            if((l == 0)&&(c == 0)) {                                      // Si l vaut 0 et que c vaut aussi 0 : on est sur la cellule elle-même, pas sur une voisine.
                continue;                                                 // Alors on saute au tour de boucle suivant : la cellule ne se compte pas elle-même.
            }                                                             // Fin du if « c'est la cellule elle-même ».
            int ligneVoisine = ligne + l;                                 // On dit que ligneVoisine vaut ligne + l : la ligne de la case voisine qu'on regarde.
            int colonneVoisine = colonne + c;                             // On dit que colonneVoisine vaut colonne + c : la colonne de la case voisine qu'on regarde.
            if ((ligneVoisine < 0) || (ligneVoisine >= nbLignes) || (colonneVoisine < 0) || (colonneVoisine >= nbColonnes)){  // Si ligneVoisine est inférieure à 0 ou supérieure ou égale à nbLignes, ou pareil avec la colonne : la case voisine est en dehors de la grille.
                continue;                                                 // Alors on saute cette case et on passe à la suivante, sinon on lirait une case qui n'existe pas.
            }                                                             // Fin du if « case en dehors de la grille ».
            if (cellule(ligneVoisine, colonneVoisine).direEtat().estVivante() )  // Si la cellule voisine est à l'état vivante : on prend la cellule, on lui demande son état, puis si cet état est vivant.
                compteur++;                                               // On augmente le compteur de 1 (cette ligne seule dépend du if, il n'y a pas d'accolades).
        }                                                                 // Fin de la boucle for imbriquée (sur c, les colonnes).
    }                                                                     // Fin de la boucle for (sur l, les lignes).

    return compteur;                                                      // On renvoie la valeur de compteur : le nombre de voisines vivantes, entre 0 et 8.
}                                                                         // Fin de la méthode compterVoisinesVivantes de Grille.
int Grille::nombreLignes() const {                                        // La méthode nombreLignes de la classe Grille, qui renvoie un entier et qui ne modifie pas la grille.
    return nbLignes;                                                      // On renvoie le nombre de lignes (l'attribut nbLignes est privé, donc on passe par cette méthode pour le lire).
}                                                                         // Fin de la méthode nombreLignes de Grille.
int Grille::nombreColonnes() const {                                      // La méthode nombreColonnes de la classe Grille, qui renvoie un entier et qui ne modifie pas la grille.
    return nbColonnes;                                                    // On renvoie le nombre de colonnes (l'attribut nbColonnes est privé, donc on passe par cette méthode pour le lire).
}                                                                         // Fin de la méthode nombreColonnes de Grille.
const Cellule& Grille::cellule(int ligne, int colonne) const {            // La méthode cellule de la classe Grille en version non modifiable : elle renvoie la référence d'une cellule non modifiable, avec comme paramètres ligne et colonne de type int, et promet de ne pas modifier la grille.
    return cellules[ligne][colonne] ;                                     // On renvoie la cellule à cette position : d'abord la ligne, puis la colonne dans cette ligne (on compte à partir de 0).
}                                                                         // Fin de la méthode cellule (version non modifiable) de Grille.
