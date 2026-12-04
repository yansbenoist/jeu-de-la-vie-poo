#include "LecteurFichier.h"
#include "SortieConsole.h"
#include <iostream>

int main()
{
    LecteurFichier lecteur;
    Grille grille = lecteur.lireFichier("exemples/clignotant.txt");

    SortieConsole sortie("exemples/clignotant.txt_out");
    sortie.afficher(grille);
    sortie.afficher(grille);

    Grille relue = lecteur.lireFichier("exemples/clignotant.txt_out/generation_2.txt");
    bool ok = (relue.nombreLignes() == 5) && (relue.nombreColonnes() == 5);
    for (int l = 0; l < 5; l++)
    {
        for (int c = 0; c < 5; c++)
        {
            if (relue.cellule(l, c).direEtat().estVivante() != grille.cellule(l, c).direEtat().estVivante())
            {
                ok = false;
            }
        }
    }

    if (ok)
    {
        std::cout << "OK" << std::endl;
    }
    else
    {
        std::cout << "ERREUR" << std::endl;
    }
}
