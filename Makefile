CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
SFML = -lsfml-graphics -lsfml-window -lsfml-system

# Tout le code sauf main et l affichage SFML : les tests n en ont pas besoin
SOURCES_TESTS = $(filter-out src/main.cpp src/SortieGraphique.cpp, $(wildcard src/*.cpp))

all: jeu

jeu: $(wildcard src/*.cpp) $(wildcard include/*.h)
	$(CXX) $(CXXFLAGS) src/*.cpp -o jeu $(SFML)

test: test_jeu test_robustesse
	./test_jeu
	./test_robustesse

test_jeu: $(SOURCES_TESTS) tests/test_jeu.cpp $(wildcard include/*.h)
	$(CXX) $(CXXFLAGS) $(SOURCES_TESTS) tests/test_jeu.cpp -o test_jeu

test_robustesse: $(SOURCES_TESTS) tests/test_robustesse.cpp $(wildcard include/*.h)
	$(CXX) $(CXXFLAGS) $(SOURCES_TESTS) tests/test_robustesse.cpp -o test_robustesse

clean:
	rm -f jeu test_jeu test_robustesse
	rm -rf exemples/*_out

.PHONY: all test clean
