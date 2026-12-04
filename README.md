# Jeu de la vie (projet POO, CESI)

Implémentation en C++ du jeu de la vie de Conway, en programmation orientée objet.

## Compiler et lancer (mode console)

```bash
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o jeu
./jeu exemples/clignotant.txt 10
```

Le deuxième paramètre (nombre de tours maximum) est facultatif, 100 par défaut. La partie s'arrête aussi dès que la grille ne bouge plus. Chaque génération est écrite dans `exemples/clignotant.txt_out/generation_N.txt`.

## Tests

```bash
g++ -std=c++17 -Wall -Iinclude $(ls src/*.cpp | grep -v main.cpp) tests/test_jeu.cpp -o test_jeu && ./test_jeu
```
