#pragma once

// Represents a single cell of the grid: alive or dead.
// Kept intentionally small -- its only job is to own and expose that state.
class Cell {
public:
    explicit Cell(bool alive = false);

    bool isAlive() const;
    void setAlive(bool alive);
    void toggle();

private:
    bool alive_;
};
