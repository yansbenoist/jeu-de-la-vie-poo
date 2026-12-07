#include "Jeu.h"                                                          // On donne accès au compilateur à Jeu.h, pour créer le jeu.
#include "LecteurFichier.h"                                               // On donne accès au compilateur à LecteurFichier.h, pour lire le fichier de départ.
#include "RegleConway.h"                                                  // On donne accès au compilateur à RegleConway.h, pour la règle du jeu de la vie.
#include "SortieConsole.h"                                                // On donne accès au compilateur à SortieConsole.h, pour le mode console (fichiers texte).
#include "SortieGraphique.h"                                              // On donne accès au compilateur à SortieGraphique.h, pour le mode graphique (fenêtre SFML).

#include <iostream>                                                       // On donne accès à la bibliothèque iostream, pour écrire dans la console (std::cout et std::cerr).
#include <stdexcept>                                                      // On donne accès à la bibliothèque stdexcept, pour attraper les erreurs (runtime_error, exception).
#include <string>                                                         // On donne accès à la bibliothèque string (le texte en C++).

bool lireEntier(const std::string& texte, int minimum, int& resultat) {   // La fonction lireEntier (hors de toute classe), qui renvoie vrai ou faux. Elle reçoit le texte à transformer en nombre, le minimum autorisé, et resultat par référence : la boîte où ranger le nombre trouvé.
    try {                                                                 // On essaie le code qui suit. S'il lance une erreur, on saute directement au catch.
        std::size_t caracteresLus = 0;                                    // On crée la variable caracteresLus à 0 : elle va contenir combien de caractères du texte ont été lus comme un nombre. size_t = entier jamais négatif, fait pour les tailles.
        int valeur = std::stoi(texte, &caracteresLus);                    // stoi transforme le texte en entier et le range dans valeur. Il note aussi combien de caractères il a lus dans caracteresLus. Si le texte ne commence pas par un nombre, il lance une erreur.
        if (caracteresLus != texte.size() || valeur < minimum) {          // Si tout le texte n'a pas été lu (par exemple « 12abc ») ou si la valeur est plus petite que le minimum.
            return false;                                                 // On renvoie faux : le texte n'est pas un entier valable.
        }                                                                 // Fin du if « texte invalide ».
        resultat = valeur;                                                // On range la valeur dans resultat. Comme c'est une référence, ça modifie la vraie variable de celui qui a appelé la fonction.
        return true;                                                      // On renvoie vrai : le texte était un entier valable.
    } catch (const std::exception&) {                                     // Si stoi a lancé une erreur (le texte n'est pas un nombre ou il est trop grand), on arrive ici.
        return false;                                                     // On renvoie faux : le texte n'est pas un entier valable.
    }                                                                     // Fin du try/catch.
}                                                                         // Fin de la fonction lireEntier.

int main(int argc, char* argv[]) {                                        // La fonction main, là où le programme démarre. argc = le nombre de mots tapés dans la commande (le nom du programme compte). argv = ces mots, argv[0] étant le nom du programme.
    if (argc < 2) {                                                       // Si on n'a pas donné au moins le fichier de départ dans la commande.
        std::cerr << "Utilisation : " << argv[0]                          // On écrit dans la console des erreurs « Utilisation : » suivi du nom du programme...
                  << " <fichier> [nombre de tours] [console|graphique] [delai en ms]" << std::endl;  // ... puis la liste des arguments à donner (ceux entre crochets sont facultatifs), et on va à la ligne.
        return 1;                                                         // On arrête le programme avec le code 1, qui veut dire « erreur ».
    }                                                                     // Fin du if « pas de fichier donné ».

    std::string chemin = argv[1];                                         // On range le premier argument (le chemin du fichier de départ) dans la variable chemin.

    int nombreToursMax = 100;                                             // On crée la variable nombreToursMax qui vaut 100 par défaut, si l'utilisateur ne donne pas de nombre de tours.
    if (argc >= 3 && !lireEntier(argv[2], 1, nombreToursMax)) {           // Si un nombre de tours a été donné (au moins 3 mots) et que lireEntier n'arrive pas à en faire un entier de 1 ou plus. Si ça marche, lireEntier range le nombre dans nombreToursMax.
        std::cerr << "Nombre de tours invalide : " << argv[2] << " (entier de 1 ou plus)" << std::endl;  // On écrit dans la console des erreurs que le nombre de tours est invalide, avec ce qui a été tapé.
        return 1;                                                         // On arrête le programme avec le code 1, qui veut dire « erreur ».
    }                                                                     // Fin du if « nombre de tours invalide ».

    std::string mode = "console";                                         // On crée la variable mode qui vaut « console » par défaut.
    if (argc >= 4) {                                                      // Si un mode a été donné dans la commande (au moins 4 mots).
        mode = argv[3];                                                   // On range le mode tapé dans la variable mode.
    }                                                                     // Fin du if « mode donné ».
    if (mode != "console" && mode != "graphique") {                       // Si le mode n'est ni « console » ni « graphique ».
        std::cerr << "Mode inconnu : " << mode << " (console ou graphique)" << std::endl;  // On écrit dans la console des erreurs que le mode est inconnu, avec les deux modes possibles.
        return 1;                                                         // On arrête le programme avec le code 1, qui veut dire « erreur ».
    }                                                                     // Fin du if « mode inconnu ».

    int delaiMs = 300;                                                    // On crée la variable delaiMs qui vaut 300 millisecondes par défaut : le temps entre deux générations en mode graphique.
    if (argc >= 5 && !lireEntier(argv[4], 0, delaiMs)) {                  // Si un délai a été donné (au moins 5 mots) et que lireEntier n'arrive pas à en faire un entier de 0 ou plus. Si ça marche, il range le nombre dans delaiMs.
        std::cerr << "Delai invalide : " << argv[4] << " (entier de 0 ou plus, en ms)" << std::endl;  // On écrit dans la console des erreurs que le délai est invalide, avec ce qui a été tapé.
        return 1;                                                         // On arrête le programme avec le code 1, qui veut dire « erreur ».
    }                                                                     // Fin du if « délai invalide ».

    LecteurFichier lecteur;                                               // On crée un objet lecteur de la classe LecteurFichier, qui va lire le fichier de départ.
    Grille grille(1, 1);                                                  // On crée une grille provisoire de 1 sur 1, parce qu'on ne peut pas créer une Grille sans taille. Elle sera remplacée par celle du fichier juste après.
    try {                                                                 // On essaie de lire le fichier. Si lireFichier lance une erreur, on saute au catch.
        grille = lecteur.lireFichier(chemin);                             // On lit le fichier de départ et on range la grille obtenue dans grille, à la place de la grille provisoire.
    } catch (const std::runtime_error& erreur) {                          // Si la lecture a lancé une erreur (fichier absent ou mal écrit), on la récupère ici sous le nom erreur.
        std::cerr << erreur.what() << std::endl;                          // On écrit dans la console des erreurs le message de l'erreur (what() donne le texte de l'erreur).
        return 1;                                                         // On arrête le programme avec le code 1, qui veut dire « erreur ».
    }                                                                     // Fin du try/catch de la lecture.

    RegleConway regle;                                                    // On crée un objet regle de la classe RegleConway : la règle du jeu de la vie.

    if (mode == "graphique") {                                            // Si le mode choisi est « graphique ».
        SortieGraphique sortie(grille.nombreLignes(), grille.nombreColonnes(), delaiMs);  // On crée un objet sortie de la classe SortieGraphique, avec la taille de la grille et le délai : la fenêtre s'ouvre.
        Jeu jeu(grille, regle, sortie);                                   // On crée un objet jeu de la classe Jeu, avec la grille, la règle et la sortie graphique (passée comme un Affichage).

        sortie.afficher(jeu.lireGrille());                                // On affiche d'abord la grille de départ dans la fenêtre, avant le premier tour.
        int toursJoues = jeu.lancerPartie(nombreToursMax);                // On lance la partie et on range le nombre de tours joués dans toursJoues.
        std::cout << toursJoues << " generation(s) affichee(s)" << std::endl;  // On écrit dans la console combien de générations ont été affichées.
        sortie.attendreFermeture();                                       // On garde la fenêtre ouverte jusqu'à ce que l'utilisateur la ferme avec la croix.
        return 0;                                                         // On arrête le programme avec le code 0, qui veut dire « tout s'est bien passé ».
    }                                                                     // Fin du if « mode graphique ». Si on arrive après, c'est qu'on est en mode console.

    SortieConsole sortie(chemin + "_out");                                // On crée un objet sortie de la classe SortieConsole, qui écrira les générations dans le dossier « chemin du fichier + _out ».
    Jeu jeu(grille, regle, sortie);                                       // On crée un objet jeu de la classe Jeu, avec la grille, la règle et la sortie console (passée comme un Affichage).

    int toursJoues = jeu.lancerPartie(nombreToursMax);                    // On lance la partie et on range le nombre de tours joués dans toursJoues.
    std::cout << toursJoues << " generation(s) ecrite(s) dans " << chemin << "_out" << std::endl;  // On écrit dans la console combien de générations ont été écrites et dans quel dossier.
    return 0;                                                             // On arrête le programme avec le code 0, qui veut dire « tout s'est bien passé ».
}                                                                         // Fin de la fonction main.
