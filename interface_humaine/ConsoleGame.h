#pragma once

#include "../service/GameOfLifeService.h"

class ConsoleGame {
public:
    ConsoleGame(int width, int height);

    void run();

private:
    void printGrid() const;
    void printMenu() const;

    GameOfLifeService service_;
};
