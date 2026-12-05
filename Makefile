all: main

# g++ avec SFML 3 (necessite C++17 minimum)
CXX = g++
override CXXFLAGS += -std=c++17 -Wall -Wextra -g
override LDFLAGS += -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-network -lsfml-system

# Fichiers du programme (console + graphique) : tout sauf tests/
SRCS = $(shell find . \( -name '.ccls-cache' -o -path './tests' \) -type d -prune -o -type f -name '*.cpp' -print | sed -e 's/ /\\ /g')
HEADERS = $(shell find . \( -name '.ccls-cache' -o -path './tests' \) -type d -prune -o -type f -name '*.h' -print)

# Fichiers des tests unitaires : composant + service + tests/.
# Ne touche jamais a interface_humaine/ ni a SFML -- la couche service
# se teste entierement seule.
TEST_SRCS = $(shell find ./composant ./service ./tests -type f -name '*.cpp' -print | sed -e 's/ /\\ /g')

# NOTE: avec g++/GNU ld, les bibliotheques -l doivent venir APRES les
# fichiers sources dans la commande, sinon erreurs "undefined reference".
main: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o "$@" $(LDFLAGS)

main-debug: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -U_FORTIFY_SOURCE -O0 $(SRCS) -o "$@" $(LDFLAGS)

# Compile et lance directement les tests unitaires (aucune dependance a
# SFML : fonctionne meme si SFML n'est pas encore installe).
tests: $(TEST_SRCS)
	$(CXX) $(CXXFLAGS) $(TEST_SRCS) -o "$@"
	./tests

clean:
	rm -f main main-debug tests
