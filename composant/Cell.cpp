#include "Cell.h"

Cell::Cell(bool alive) : alive_(alive) {}

bool Cell::isAlive() const {
    return alive_;
}

void Cell::setAlive(bool alive) {
    alive_ = alive;
}

void Cell::toggle() {
    alive_ = !alive_;
}
