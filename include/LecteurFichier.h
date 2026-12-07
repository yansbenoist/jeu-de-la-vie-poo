#pragma once                                        // Fichier lu une seule fois par le compilateur, sinon la classe LecteurFichier serait déclarée deux fois et ça planterait.
#include"Grille.h"                                  // On donne accès à Grille.h au compilateur, parce que le lecteur fabrique et renvoie une grille.
#include <string>                                   // On donne accès à la bibliothèque string au compilateur (le texte en C++), pour le chemin du fichier.

class LecteurFichier{                               // On crée la classe LecteurFichier : elle lit le fichier texte de départ (la taille, puis des 0 et des 1) et en fait une Grille.
public:                                             // Ce qui suit est accessible depuis l'extérieur de la classe LecteurFichier.
    Grille lireFichier(const std::string& chemin);  // La méthode lireFichier de LecteurFichier, qui renvoie une Grille et qui a comme paramètre la référence du chemin du fichier qu'elle doit lire, sans pouvoir le modifier. Si le fichier est absent ou mal écrit, elle lance une erreur.
};                                                  // Fin de la classe LecteurFichier.
