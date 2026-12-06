#pragma once

#include <string>

#include "../composant/Grid.h"


class GameOfLifeService {
public:
    GameOfLifeService(int width, int height);

    const Grid &getGrid() const;

    void randomize(double probabilityAlive = 0.2);
    void clear();
    void toggleCell(int x, int y);


    void loadFromFile(const std::string &path);

    void step();

private:
    int countAliveNeighbors(int x, int y) const;

    Grid grid_;
};
