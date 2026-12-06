#pragma once

#include <SFML/Graphics.hpp>

#include "../composant/Grid.h"

class GridRenderer {
public:
    explicit GridRenderer(int cellSize);

    void draw(sf::RenderWindow &window, const Grid &grid) const;

private:
    int cellSize_;
};
