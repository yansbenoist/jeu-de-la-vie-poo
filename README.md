# Jeu de la vie (projet POO, CESI)

Implémentation en C++ du jeu de la vie de Conway, en programmation orientée objet.

## Installer SFML

Le mode graphique utilise SFML (version 2 ou 3, les deux sont gérées). Il faut l'installer une fois, même pour compiler le mode console :

```bash
sudo apt-get install libsfml-dev
```

## Compiler

```bash
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o jeu -lsfml-graphics -lsfml-window -lsfml-system
```

## Lancer

```bash
./jeu <fichier> [nombre de tours] [console|graphique] [delai en ms]
```

- **Mode console** (par défaut) : `./jeu exemples/clignotant.txt 10`. Chaque génération est écrite dans `exemples/clignotant.txt_out/generation_N.txt`.
- **Mode graphique** : `./jeu exemples/clignotant.txt 10 graphique 500`. La grille s'affiche dans une fenêtre, avec 500 ms entre deux générations (300 ms par défaut). La fenêtre reste ouverte à la fin, jusqu'au clic sur la croix.

Le nombre de tours maximum est facultatif (100 par défaut). La partie s'arrête aussi dès que la grille ne bouge plus.

## Tests

Les tests n'ont pas besoin de SFML : on compile tout sauf `main.cpp` et `SortieGraphique.cpp`.

```bash
g++ -std=c++17 -Wall -Iinclude $(ls src/*.cpp | grep -v -e main.cpp -e SortieGraphique.cpp) tests/test_jeu.cpp -o test_jeu && ./test_jeu
```
