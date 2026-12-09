CXX = g++                                                                 # Compilateur
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude                             # C++17, tous les avertissements, .h dans include
SFML = -lsfml-graphics -lsfml-window -lsfml-system                        # Bibliothèques SFML (mode graphique)

# Tests : tout le code sauf main et SFML
SOURCES_TESTS = $(filter-out src/main.cpp src/SortieGraphique.cpp, $(wildcard src/*.cpp))  # Liste des .cpp des tests

all: jeu                                                                  # make : construit le jeu

jeu: $(wildcard src/*.cpp) $(wildcard include/*.h)                        # Recompile si un .cpp ou un .h change
	$(CXX) $(CXXFLAGS) src/*.cpp -o jeu $(SFML)                           # Compile le jeu avec SFML

test: test_jeu test_robustesse                                            # make test : construit les tests
	./test_jeu                                                            # Lance les tests du jeu
	./test_robustesse                                                     # Lance les tests de robustesse

test_jeu: $(SOURCES_TESTS) tests/test_jeu.cpp $(wildcard include/*.h)     # Programme des tests du jeu
	$(CXX) $(CXXFLAGS) $(SOURCES_TESTS) tests/test_jeu.cpp -o test_jeu    # Compile test_jeu

test_robustesse: $(SOURCES_TESTS) tests/test_robustesse.cpp $(wildcard include/*.h)  # Programme des tests de robustesse
	$(CXX) $(CXXFLAGS) $(SOURCES_TESTS) tests/test_robustesse.cpp -o test_robustesse  # Compile test_robustesse

clean:                                                                    # make clean : fait le ménage
	rm -f jeu test_jeu test_robustesse                                    # Supprime les programmes compilés
	rm -rf exemples/*_out                                                 # Supprime les dossiers _out

.PHONY: all test clean                                                    # Noms d'actions, pas de fichiers
