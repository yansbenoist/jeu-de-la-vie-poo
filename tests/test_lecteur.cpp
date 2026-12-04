#include "LecteurFichier.h"
#include <iostream>
#include "Vivante.h"
#include "Grille.h"

int main()
{
    LecteurFichier lecteur;
    Grille grille = lecteur.lireFichier("exemples/test1.txt");
    if ((grille.nombreLignes() == 3) && (grille.nombreColonnes() == 4))
    {
        std::cout << "OK" << std::endl;
    }
    else
    {
        std::cout << "ERREUR" << std::endl;
    }
    for (int l = 0; l < grille.nombreLignes(); l++)
    {
        for (int c = 0; c < grille.nombreColonnes(); c++)
        {
            std::cout << grille.cellule(l, c).direEtat().estVivante() << " ";
            bool doitEtreVivante = (l == 1 && c == 2);
            bool estVraimentVivante = grille.cellule(l, c).direEtat().estVivante();
            if (doitEtreVivante != estVraimentVivante)
            {
                std::cout << "ERREUR";
            }
        }

        std::cout << std::endl;
    }
}
