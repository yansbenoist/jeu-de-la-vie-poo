#include "SortieConsole.h"                                                // On donne accès au compilateur à SortieConsole.h, pour qu'il connaisse la classe dont on écrit le code ici.
#include <filesystem>                                                     // On donne accès à la bibliothèque filesystem, qui sert à gérer les fichiers et les dossiers (ici créer le dossier de sortie).
#include <fstream>                                                        // On donne accès à la bibliothèque fstream, qui sert à écrire dans des fichiers.
#include <iostream>                                                       // On donne accès à la bibliothèque iostream, qui sert à écrire dans la console (std::cerr pour les erreurs).

SortieConsole::SortieConsole(const std::string& dossierSortie) {          // Le constructeur de la classe SortieConsole, qui a comme paramètre la référence du dossier de sortie, non modifiable.
    dossier = dossierSortie;                                              // L'attribut dossier reçoit le nom du dossier de sortie.
    generation = 1;                                                       // L'attribut generation reçoit 1, car la première génération écrite sera la numéro 1.
    std::filesystem::create_directories(dossier);                         // On crée le dossier de sortie (avec la bibliothèque des fichiers et dossiers). S'il existe déjà, on ne fait rien et on ne plante pas.
}                                                                         // Fin du constructeur de SortieConsole.

void SortieConsole::afficher(const Grille& grille) {                      // La méthode afficher de la classe SortieConsole, qui renvoie un void. grille est le nom de son paramètre : une Grille reçue par référence et non modifiable.
    std::string chemin = dossier + "/generation_" + std::to_string(generation) + ".txt";  // On crée une variable chemin qui contient le chemin du fichier à écrire : le dossier, puis /generation_, puis le numéro de la génération en texte, puis .txt.
    std::ofstream fichier(chemin);                                        // On ouvre en écriture le fichier dont le chemin est chemin. fichier est le nom qu'on donne à ce flux. Si le fichier n'existe pas, il est créé.
    if (!fichier) {                                                       // Si l'ouverture du fichier a raté.
        std::cerr << "Impossible d'ecrire " << chemin << std::endl;       // On écrit dans la console des erreurs « Impossible d'écrire » suivi du chemin, puis on retourne à la ligne.
        return;                                                           // On arrête la méthode afficher ici, sans rien écrire.
    }                                                                     // Fin du if « ouverture ratée ».

    fichier << grille.nombreLignes() << " " << grille.nombreColonnes() << std::endl;  // On écrit dans le fichier le nombre de lignes, un espace, puis le nombre de colonnes, et on passe à la ligne. C'est la première ligne du fichier : la taille de la grille, au même format que le fichier de départ qu'on donne au programme.
    for (int l = 0; l < grille.nombreLignes(); l++) {                     // On initialise l à 0, puis tant que l est inférieur au nombre de lignes, on ajoute 1 à l : on passe sur chaque ligne de la grille.
        for (int c = 0; c < grille.nombreColonnes(); c++) {               // On initialise c à 0, puis tant que c est inférieur au nombre de colonnes, on ajoute 1 à c : on passe sur chaque case de la ligne.
            fichier << grille.cellule(l, c).direEtat().estVivante();      // On demande à la cellule de la ligne l, colonne c si elle est vivante, et on écrit la réponse dans le fichier : 1 si elle est vivante, 0 si elle est morte.
            if (c < grille.nombreColonnes() - 1) {                        // Si ce n'est pas la dernière colonne de la ligne.
                fichier << " ";                                           // On écrit un espace dans le fichier, pour séparer les chiffres.
            }                                                             // Fin du if « pas la dernière colonne ».
        }                                                                 // Fin de la boucle for imbriquée (sur c, les colonnes).
        fichier << std::endl;                                             // On va à la ligne dans le fichier, à la fin de chaque ligne de la grille.
    }                                                                     // Fin de la boucle for (sur l, les lignes).

    generation++;                                                         // On augmente de 1 l'attribut generation, pour que le prochain fichier ait le numéro suivant.
}                                                                         // Fin de la méthode afficher de SortieConsole. Le fichier se ferme tout seul ici.
