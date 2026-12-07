#include"LecteurFichier.h"                                                // On donne accès au compilateur à LecteurFichier.h, pour qu'il connaisse la classe dont on écrit le code ici.
#include <fstream>                                                        // On lui donne la bibliothèque fstream, qui sert à lire et écrire dans des fichiers.
#include <stdexcept>                                                      // On lui donne la bibliothèque stdexcept, qui contient runtime_error : l'erreur qu'on lance quand le fichier ne va pas.
#include"Vivante.h"                                                       // On donne accès au compilateur à Vivante.h, parce qu'on met les cellules à 1 en Vivante.

Grille LecteurFichier::lireFichier(const std::string& chemin) {           // La méthode lireFichier de la classe LecteurFichier, qui renvoie une Grille, avec comme paramètre la référence non modifiable du chemin du fichier.
    std::ifstream fichier(chemin);                                        // On ouvre en lecture le fichier dont le chemin est chemin. fichier est le nom qu'on donne à ce flux de lecture.
    if (!fichier) {                                                       // Si l'ouverture a raté (le fichier n'existe pas ou ne peut pas être lu).
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);  // On lance une erreur avec le message « Impossible d'ouvrir le fichier » suivi du chemin. La méthode s'arrête et c'est le main qui attrape l'erreur.
    }                                                                     // Fin du if « ouverture ratée ».

    int nbLignes;                                                         // Variable de type int qui sert à noter le nombre de lignes lu dans le fichier.
    int nbColonnes;                                                       // Variable de type int qui sert à noter le nombre de colonnes lu dans le fichier.
    fichier >> nbLignes;                                                  // On lit le prochain nombre du fichier et on le range dans la boîte nbLignes.
    fichier >> nbColonnes;                                                // On lit le prochain nombre du fichier et on le range dans la boîte nbColonnes.
    if (!fichier || nbLignes <= 0 || nbColonnes <= 0) {                   // Si la lecture a raté (ce n'était pas des nombres) ou si le nombre de lignes ou de colonnes est inférieur ou égal à 0.
        throw std::runtime_error("Premiere ligne invalide : il faut deux nombres positifs (lignes colonnes)");  // On lance une erreur qui explique que la première ligne du fichier doit contenir deux nombres positifs.
    }                                                                     // Fin du if « première ligne invalide ».

    Grille grille(nbLignes, nbColonnes);                                  // On crée une Grille qui se nomme grille, avec le nombre de lignes et de colonnes qu'on a trouvé. Toutes ses cellules sont mortes au départ.

    for (int l = 0; l < nbLignes; l++) {                                  // On initialise l à 0 et tant que l est inférieur au nombre de lignes, on ajoute 1 à l : on passe sur chaque ligne.
        for (int c = 0; c < nbColonnes; c++) {                            // On initialise c à 0 et tant que c est inférieur au nombre de colonnes, on ajoute 1 à c : on passe sur chaque case de la ligne.
            int valeur;                                                   // Variable de type int qui sert à noter le chiffre de la case (0 ou 1).
            fichier >> valeur;                                            // On lit le chiffre suivant dans le fichier et on le range dans la boîte valeur.
            if (!fichier || (valeur != 0 && valeur != 1)) {               // Si la lecture a raté (il manque des chiffres) ou si la valeur n'est ni 0 ni 1.
                throw std::runtime_error("Case (" + std::to_string(l) + ", " + std::to_string(c)  // On lance une erreur qui donne la position de la case fautive (to_string transforme le nombre en texte)...
                                         + ") manquante ou invalide : il faut un 0 ou un 1");  // ... suivie du message « manquante ou invalide : il faut un 0 ou un 1 ».
            }                                                             // Fin du if « case invalide ».
            if (valeur == 1) {                                            // Si la valeur vaut 1.
                grille.cellule(l, c).changerEtat(Vivante::unique());      // On change l'état de la cellule de la grille à cette position en l'unique Vivante.
            }                                                             // Fin du if « valeur à 1 ».
        }                                                                 // Fin de la boucle for imbriquée (sur c, les colonnes).
    }                                                                     // Fin de la boucle for (sur l, les lignes).
    return grille;                                                        // On retourne la grille avec les cellules qu'on a changées.
}                                                                         // Fin de la méthode lireFichier de LecteurFichier.
