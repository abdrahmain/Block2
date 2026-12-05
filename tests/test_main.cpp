// Tests unitaires du projet Game of Life.
// Ne teste QUE composant/ et service/ -- aucune dependance a SFML,
// donc ce test compile et s'execute meme sans SFML installe.
//
// Compilation : make tests   (voir Makefile)
// Execution   : ./tests  (ou tests.exe sous Windows)

#include <cstdio>
#include <fstream>
#include <iostream>

#include "../composant/Cell.h"
#include "../composant/Grid.h"
#include "../service/GameOfLifeService.h"
#include "../service/GridFileLoader.h"
#include "TestRunner.h"

namespace {

void testCell() {
    std::cout << "Cell...\n";

    Cell cell; // par defaut : morte
    CHECK(!cell.isAlive());

    cell.setAlive(true);
    CHECK(cell.isAlive());

    cell.toggle();
    CHECK(!cell.isAlive());

    cell.toggle();
    CHECK(cell.isAlive());

    Cell aliveFromStart(true);
    CHECK(aliveFromStart.isAlive());
}

void testGrid() {
    std::cout << "Grid...\n";

    Grid grid(5, 5);
    CHECK(grid.getWidth() == 5);
    CHECK(grid.getHeight() == 5);

    // Toutes les cellules sont mortes a la construction.
    CHECK(!grid.isAlive(2, 2));

    grid.setAlive(2, 2, true);
    CHECK(grid.isAlive(2, 2));

    grid.toggle(2, 2);
    CHECK(!grid.isAlive(2, 2));

    // Coordonnees hors limites : ne doit jamais planter, et doit
    // toujours etre considere comme "mort".
    CHECK(!grid.isAlive(-1, 0));
    CHECK(!grid.isAlive(0, -1));
    CHECK(!grid.isAlive(5, 0));
    CHECK(!grid.isAlive(0, 5));
    grid.setAlive(-1, -1, true);  // ne doit pas planter (no-op silencieux)
    grid.toggle(100, 100);        // idem
}

void testServiceRandomizeAndClear() {
    std::cout << "GameOfLifeService: randomize / clear...\n";

    GameOfLifeService service(10, 10);

    service.clear();
    bool allDead = true;
    for (int x = 0; x < service.getGrid().getWidth(); ++x) {
        for (int y = 0; y < service.getGrid().getHeight(); ++y) {
            if (service.getGrid().isAlive(x, y)) {
                allDead = false;
            }
        }
    }
    CHECK(allDead);

    service.randomize(1.0); // 100% de chances -> tout doit etre vivant
    bool allAlive = true;
    for (int x = 0; x < service.getGrid().getWidth(); ++x) {
        for (int y = 0; y < service.getGrid().getHeight(); ++y) {
            if (!service.getGrid().isAlive(x, y)) {
                allAlive = false;
            }
        }
    }
    CHECK(allAlive);
}

void testServiceToggleCell() {
    std::cout << "GameOfLifeService: toggleCell...\n";

    GameOfLifeService service(10, 10);
    service.clear();

    CHECK(!service.getGrid().isAlive(3, 3));
    service.toggleCell(3, 3);
    CHECK(service.getGrid().isAlive(3, 3));
    service.toggleCell(3, 3);
    CHECK(!service.getGrid().isAlive(3, 3));
}

void testServiceConwayRules_Blinker() {
    std::cout << "GameOfLifeService: regles de Conway (oscillateur "
                 "'blinker')...\n";

    // Un blinker est une ligne verticale de 3 cellules qui devient une
    // ligne horizontale apres une generation, et inversement.
    //   .#.      ...
    //   .#.  ->  ###
    //   .#.      ...
    GameOfLifeService service(5, 5);
    service.clear();
    service.toggleCell(2, 1);
    service.toggleCell(2, 2);
    service.toggleCell(2, 3);

    service.step();

    CHECK(!service.getGrid().isAlive(2, 1));
    CHECK(service.getGrid().isAlive(1, 2));
    CHECK(service.getGrid().isAlive(2, 2));
    CHECK(service.getGrid().isAlive(3, 2));
    CHECK(!service.getGrid().isAlive(2, 3));

    service.step(); // doit revenir a la forme verticale de depart
    CHECK(service.getGrid().isAlive(2, 1));
    CHECK(service.getGrid().isAlive(2, 2));
    CHECK(service.getGrid().isAlive(2, 3));
    CHECK(!service.getGrid().isAlive(1, 2));
    CHECK(!service.getGrid().isAlive(3, 2));
}

void testServiceConwayRules_Death() {
    std::cout << "GameOfLifeService: regles de Conway (sous/sur-"
                 "population)...\n";

    GameOfLifeService service(5, 5);
    service.clear();

    // Cellule vivante isolee (0 voisin) -> doit mourir (sous-population).
    service.toggleCell(2, 2);
    service.step();
    CHECK(!service.getGrid().isAlive(2, 2));

    // Cellule vivante entouree de 4 voisines vivantes -> doit mourir
    // (sur-population).
    service.clear();
    service.toggleCell(2, 2);
    service.toggleCell(1, 1);
    service.toggleCell(1, 3);
    service.toggleCell(3, 1);
    service.toggleCell(3, 3);
    service.step();
    CHECK(!service.getGrid().isAlive(2, 2));
}

void testGridFileLoader_ValidFile() {
    std::cout << "GridFileLoader: fichier valide...\n";

    const std::string path = "test_pattern_valid.tmp.txt";
    {
        std::ofstream out(path);
        out << "...\n"
            << ".#.\n"
            << "...\n";
    }

    try {
        std::vector<std::vector<bool>> pattern = GridFileLoader::load(path);
        CHECK(pattern.size() == 3);
        CHECK(pattern[0].size() == 3);
        CHECK(!pattern[0][1]);
        CHECK(pattern[1][1]);
        CHECK(!pattern[2][1]);
    } catch (const std::exception &error) {
        std::cout << "  ECHEC inattendu : " << error.what() << "\n";
        ++g_testsFailed;
        ++g_testsRun;
    }

    std::remove(path.c_str());
}

void testGridFileLoader_MissingFile() {
    std::cout << "GridFileLoader: fichier introuvable -> erreur attendue...\n";

    bool threw = false;
    try {
        GridFileLoader::load("ce_fichier_n_existe_vraiment_pas.txt");
    } catch (const GridFileLoadError &) {
        threw = true;
    }
    CHECK(threw);
}

void testGridFileLoader_MalformedFile() {
    std::cout << "GridFileLoader: lignes de largeurs differentes -> erreur "
                 "attendue...\n";

    const std::string path = "test_pattern_malformed.tmp.txt";
    {
        std::ofstream out(path);
        out << "...\n"
            << ".#\n";  // largeur incoherente avec la ligne precedente
    }

    bool threw = false;
    try {
        GridFileLoader::load(path);
    } catch (const GridFileLoadError &) {
        threw = true;
    }
    CHECK(threw);

    std::remove(path.c_str());
}

void testGridFileLoader_InvalidCharacter() {
    std::cout << "GridFileLoader: caractere invalide -> erreur attendue...\n";

    const std::string path = "test_pattern_invalid_char.tmp.txt";
    {
        std::ofstream out(path);
        out << "..X\n";
    }

    bool threw = false;
    try {
        GridFileLoader::load(path);
    } catch (const GridFileLoadError &) {
        threw = true;
    }
    CHECK(threw);

    std::remove(path.c_str());
}

void testServiceLoadFromFile() {
    std::cout << "GameOfLifeService: loadFromFile...\n";

    const std::string path = "test_pattern_service.tmp.txt";
    {
        std::ofstream out(path);
        out << "###\n";
    }

    GameOfLifeService service(5, 5);
    service.loadFromFile(path);
    CHECK(service.getGrid().isAlive(0, 0));
    CHECK(service.getGrid().isAlive(1, 0));
    CHECK(service.getGrid().isAlive(2, 0));
    CHECK(!service.getGrid().isAlive(0, 1)); // reste du plateau efface

    std::remove(path.c_str());
}
}  // namespace

int main() {
   std::cout << "=== Tests unitaires : Jeu de la Vie ===\n\n";

    testCell();
    testGrid();
    testServiceRandomizeAndClear();
    testServiceToggleCell();
    testServiceConwayRules_Blinker();
    testServiceConwayRules_Death();
    testGridFileLoader_ValidFile();
    testGridFileLoader_MissingFile();
    testGridFileLoader_MalformedFile();
    testGridFileLoader_InvalidCharacter();
    testServiceLoadFromFile();

    std::cout << "\n" << g_testsRun << " verifications, " << g_testsFailed
               << " echec(s)\n";

    return g_testsFailed == 0 ? 0 : 1;
    
}
