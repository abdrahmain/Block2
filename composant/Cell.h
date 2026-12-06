#pragma once

class Cell {
public:
    explicit Cell(bool alive = false);

    bool isAlive() const;
    void setAlive(bool alive);
    void toggle();

private:
    bool alive_;
};
