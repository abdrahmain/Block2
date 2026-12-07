#include "ConsoleGame.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

ConsoleGame::ConsoleGame(int width, int height) : service_(width, height) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void ConsoleGame::printGrid() const {
    const Grid &grid = service_.getGrid();
    for (int y = 0; y < grid.getHeight(); ++y) {
        for (int x = 0; x < grid.getWidth(); ++x) {
            std::cout << (grid.isAlive(x, y) ? '#' : '.');
        }
        std::cout << '\n';
    }
}

void ConsoleGame::printMenu() const {
    std::cout << "\n[Entree] generation suivante   [r] plateau aleatoire   "
                 "[c] effacer\n[f] charger un fichier          [q] quitter\n> ";
}

void ConsoleGame::run() {
    std::cout << "=== Jeu de la Vie (version console) ===\n";
    printGrid();

    std::string command;
    while (true) {
        printMenu();
        if (!std::getline(std::cin, command)) {
            break; 
        }

        if (command == "q") {
            break;
        } else if (command == "r") {
            service_.randomize();
        } else if (command == "c") {
            service_.clear();
        } else if (command == "f") {
            std::cout << "Chemin du fichier a charger : ";
            std::string path;
            std::getline(std::cin, path);
            try {
                service_.loadFromFile(path);
                std::cout << "Fichier charge avec succes.\n";

                std::cout << "Erreur : " << error.what() << '\n';
            }
        } else {

            service_.step();
        }

        printGrid();
    }

    std::cout << "Fin.\n";
}
