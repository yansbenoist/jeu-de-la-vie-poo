#include "SortieGraphique.h"
#include <algorithm>

SortieGraphique::SortieGraphique(int lignes, int colonnes, int delaiChoisiMs) {
    delaiMs = delaiChoisiMs;

    // Cases de 18 pixels, plus petites si la fenetre depasse 900 pixels
    const int plusGrandCote = std::max(lignes, colonnes);
    tailleCase = std::max(2, std::min(18, 900 / plusGrandCote));

    const unsigned int largeur = colonnes * tailleCase;
    const unsigned int hauteur = lignes * tailleCase;
#if SFML_VERSION_MAJOR >= 3
    fenetre.create(sf::VideoMode({largeur, hauteur}), "Jeu de la vie");
#else
    fenetre.create(sf::VideoMode(largeur, hauteur), "Jeu de la vie");
#endif
}

void SortieGraphique::traiterEvenements() {
#if SFML_VERSION_MAJOR >= 3
    while (const std::optional<sf::Event> evenement = fenetre.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre.close();
        }
    }
#else
    sf::Event evenement;
    while (fenetre.pollEvent(evenement)) {
        if (evenement.type == sf::Event::Closed) {
            fenetre.close();
        }
    }
#endif
}

void SortieGraphique::afficher(const Grille& grille) {
    if (!fenetre.isOpen()) {
        return;
    }

    fenetre.clear(sf::Color(15, 15, 15));
    sf::RectangleShape carre(sf::Vector2f(tailleCase - 1.f, tailleCase - 1.f));

    for (int ligne = 0; ligne < grille.nombreLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.nombreColonnes(); ++colonne) {
            const float x = colonne * tailleCase;
            const float y = ligne * tailleCase;
            carre.setPosition(sf::Vector2f(x, y));

            if (grille.cellule(ligne, colonne).direEtat().estVivante()) {
                carre.setFillColor(sf::Color::White);
            } else {
                carre.setFillColor(sf::Color::Black);
            }

            fenetre.draw(carre);
        }
    }

    fenetre.display();

    sf::Clock chrono;
    while (fenetre.isOpen() && chrono.getElapsedTime() < sf::milliseconds(delaiMs)) {
        traiterEvenements();
        sf::sleep(sf::milliseconds(10));
    }
}

void SortieGraphique::attendreFermeture() {
    while (fenetre.isOpen()) {
        traiterEvenements();
        sf::sleep(sf::milliseconds(10));
    }
}
