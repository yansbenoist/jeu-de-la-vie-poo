#pragma once                                          // On lit le fichier une seule fois, sinon la classe SortieConsole serait déclarée deux fois et ça planterait.
#include "Affichage.h"                                // On donne accès à Affichage.h au compilateur, parce que SortieConsole hérite d'Affichage.
#include <string>                                     // On donne accès à la bibliothèque string (le texte en C++), pour le nom du dossier.

class SortieConsole : public Affichage {              // On crée la classe SortieConsole (le mode console, qui écrit chaque génération dans un fichier texte) qui hérite de la classe Affichage. Ce qui était public reste public.
private:                                              // Ce qui suit appartient seulement à la classe SortieConsole.
    std::string dossier;                              // L'attribut dossier, de type string : le nom du dossier où on écrit les fichiers des générations.
    int generation;                                   // Attribut generation de type int : le numéro de la prochaine génération, qui sert à nommer les fichiers generation_1.txt, generation_2.txt, etc.
public:                                               // Ce qui suit est accessible depuis l'extérieur de la classe SortieConsole.
    SortieConsole(const std::string& dossierSortie);  // Constructeur de SortieConsole qui a comme paramètre la référence du dossier de sortie, non modifiable.
    void afficher(const Grille& grille) override;     // La méthode afficher de SortieConsole, qui renvoie un void et qui a comme paramètre une grille reçue par référence et non modifiable. override : c'est une redéfinition de la méthode de la classe mère Affichage.
};                                                    // Fin de la classe SortieConsole.
