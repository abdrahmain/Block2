#pragma once

#include <vector>

#include "Cell.h"

// Couche "composant" : Grid est un simple conteneur de donnees (le plateau
// de Cell). Il sait seulement stocker et donner acces aux cellules --
// les regles du Jeu de la Vie n'habitent plus ici, mais dans le service.
class Grid {
public:
    Grid(int width, int height);

    int getWidth() const;
    int getHeight() const;

    bool isAlive(int x, int y) const;
    void setAlive(int x, int y, bool alive);
    void toggle(int x, int y);

private:
    bool inBounds(int x, int y) const;

    int width_;
    int height_;
    std::vector<std::vector<Cell>> cells_; // cells_[x][y]
};
