# Jeu de la vie (projet POO, CESI)

Implémentation en C++ du jeu de la vie de Conway, en programmation orientée objet.

## Installer SFML

Le mode graphique utilise SFML (version 2 ou 3, les deux sont gérées). Il faut l'installer une fois, même pour compiler le mode console :

```bash
sudo apt-get install libsfml-dev
```

## Compiler

```bash
make
```

(Sans `make` : `g++ -std=c++17 -Wall -Iinclude src/*.cpp -o jeu -lsfml-graphics -lsfml-window -lsfml-system`.)

## Lancer

```bash
./jeu <fichier> [nombre de tours] [console|graphique] [delai en ms]
```

- **Mode console** (par défaut) : `./jeu exemples/clignotant.txt 10`. Chaque génération est écrite dans `exemples/clignotant.txt_out/generation_N.txt`.
- **Mode graphique** : `./jeu exemples/planeur.txt 20 graphique 500`. La grille s'affiche dans une fenêtre, avec 500 ms entre deux générations (300 ms par défaut). La fenêtre reste ouverte à la fin, jusqu'au clic sur la croix.

Le nombre de tours maximum est facultatif (100 par défaut). La partie s'arrête aussi dès que la grille ne bouge plus.

Le programme refuse avec un message clair : un fichier introuvable, une première ligne qui n'est pas deux nombres positifs, une case manquante ou différente de 0 et 1, un nombre de tours ou un délai qui n'est pas un entier positif, un mode inconnu.

Exemples fournis dans `exemples/` : `clignotant.txt` (oscille), `bloc.txt` (stable), `planeur.txt` (la grille de l'énoncé, qui se déplace).

## Tests

```bash
make test
```

- `tests/test_jeu.cpp` : tests unitaires du jeu, paramétrés par la grille attendue et le nombre d'itérations (en mémoire et depuis des fichiers, grilles attendues dans `tests/donnees/`).
- `tests/test_robustesse.cpp` : vérifie que les fichiers invalides sont refusés.

Les tests n'ont pas besoin de SFML.

`make clean` supprime le programme compilé, les tests compilés et les dossiers `_out`.
