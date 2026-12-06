#pragma once

#include <vector>

#include "Cell.h"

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
    std::vector<std::vector<Cell>> cells_; 
};
