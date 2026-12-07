CXX = g++                                                                 # On dit que le compilateur C++ à utiliser est g++ (on le réutilise ensuite avec $(CXX)).
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude                             # Les options de compilation : -std=c++17 = version C++17 du langage, -Wall -Wextra = afficher tous les avertissements, -Iinclude = chercher les .h dans le dossier include.
SFML = -lsfml-graphics -lsfml-window -lsfml-system                        # Les bibliothèques SFML à relier au programme (dessin, fenêtre, système), utiles seulement pour le mode graphique.

# Tout le code sauf main et l affichage SFML : les tests n en ont pas besoin
SOURCES_TESTS = $(filter-out src/main.cpp src/SortieGraphique.cpp, $(wildcard src/*.cpp))  # La liste des .cpp pour les tests : tous les .cpp du dossier src (wildcard), sauf main.cpp et SortieGraphique.cpp (filter-out). Les tests ont leur propre main et n'ont pas besoin de SFML.

all: jeu                                                                  # La cible all (lancée par make tout court) : elle construit le programme jeu.

jeu: $(wildcard src/*.cpp) $(wildcard include/*.h)                        # La cible jeu dépend de tous les .cpp et .h : si l'un d'eux change, make recompile le jeu, sinon il ne refait rien.
	$(CXX) $(CXXFLAGS) src/*.cpp -o jeu $(SFML)                           # La commande : g++ compile tous les .cpp de src avec les options, crée le programme jeu (-o jeu) et le relie à SFML.

test: test_jeu test_robustesse                                            # La cible test (make test) : elle construit d'abord les deux programmes de tests.
	./test_jeu                                                            # Puis elle lance le programme des tests du jeu.
	./test_robustesse                                                     # Puis elle lance le programme des tests de robustesse (lecture des mauvais fichiers).

test_jeu: $(SOURCES_TESTS) tests/test_jeu.cpp $(wildcard include/*.h)     # La cible test_jeu dépend du code du jeu sans main ni SFML, de tests/test_jeu.cpp et des .h : recompilé seulement si l'un d'eux change.
	$(CXX) $(CXXFLAGS) $(SOURCES_TESTS) tests/test_jeu.cpp -o test_jeu    # La commande : g++ compile le code du jeu avec test_jeu.cpp et crée le programme test_jeu.

test_robustesse: $(SOURCES_TESTS) tests/test_robustesse.cpp $(wildcard include/*.h)  # La cible test_robustesse dépend du code du jeu sans main ni SFML, de tests/test_robustesse.cpp et des .h.
	$(CXX) $(CXXFLAGS) $(SOURCES_TESTS) tests/test_robustesse.cpp -o test_robustesse  # La commande : g++ compile le code du jeu avec test_robustesse.cpp et crée le programme test_robustesse.

clean:                                                                    # La cible clean (make clean) : elle fait le ménage.
	rm -f jeu test_jeu test_robustesse                                    # On supprime les programmes compilés (jeu et les deux tests). -f = pas d'erreur s'ils n'existent pas.
	rm -rf exemples/*_out                                                 # On supprime les dossiers de sortie créés par le mode console (ceux qui finissent par _out dans exemples).

.PHONY: all test clean                                                    # On dit à make que all, test et clean sont des noms d'actions, pas des fichiers : elles se lancent même si un fichier porte ce nom.
