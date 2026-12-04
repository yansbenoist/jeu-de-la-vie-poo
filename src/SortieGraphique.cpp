#include "SortieGraphique.h"

const int tailleCase = 18;

SortieGraphique::SortieGraphique(int lignes, int colonnes) {
    const unsigned int largeur = colonnes * tailleCase;
    const unsigned int hauteur = lignes * tailleCase;
    fenetre.create(sf::VideoMode({largeur, hauteur}), "Jeu de la vie");
}

void SortieGraphique::afficher(const Grille& grille) {
    fenetre.clear(sf::Color(120, 120, 120));
    sf::RectangleShape carre({tailleCase - 1.f, tailleCase - 1.f});

    for (int ligne = 0; ligne < grille.nombreLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.nombreColonnes(); ++colonne) {
            const float x = colonne * tailleCase;
            const float y = ligne * tailleCase;
            carre.setPosition({x, y});

            if (grille.cellule(ligne, colonne).direEtat().estVivante()) {
                carre.setFillColor(sf::Color::Black);
            } else {
                carre.setFillColor(sf::Color::White);
            }

            fenetre.draw(carre);
        }
    }

    fenetre.display();
}

bool SortieGraphique::traiterEvenements() {
    while (const std::optional<sf::Event> evenement = fenetre.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre.close();
            return false;
        }
    }

    return fenetre.isOpen();
}