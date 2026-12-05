#include "Grid.h"

Grid::Grid(int width, int height)
    : width_(width),
      height_(height),
      cells_(width, std::vector<Cell>(height)) {}

int Grid::getWidth() const {
    return width_;
}

int Grid::getHeight() const {
    return height_;
}

bool Grid::inBounds(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

bool Grid::isAlive(int x, int y) const {
    if (!inBounds(x, y)) {
        return false; // en dehors du plateau = toujours "morte"
    }
    return cells_[x][y].isAlive();
}

void Grid::setAlive(int x, int y, bool alive) {
    if (!inBounds(x, y)) {
        return;
    }
    cells_[x][y].setAlive(alive);
}

void Grid::toggle(int x, int y) {
    if (!inBounds(x, y)) {
        return;
    }
    cells_[x][y].toggle();
}
