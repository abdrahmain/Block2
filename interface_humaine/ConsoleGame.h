#pragma once

#include "../service/GameOfLifeService.h"

// IHM console : meme logique (GameOfLifeService) que la version
// graphique (Game), mais affichage texte dans le terminal. Prouve que
// la couche service ne depend d'aucune IHM particuliere.
class ConsoleGame {
public:
    ConsoleGame(int width, int height);

    void run();

private:
    void printGrid() const;
    void printMenu() const;

    GameOfLifeService service_;
};
