#pragma once

#include <SFML/Graphics.hpp>

#include "../composant/Grid.h"

// IHM : seule classe qui connait a la fois SFML et Grid. Elle transforme
// les cellules vivantes/mortes d'un Grid en rectangles dessines.
class GridRenderer {
public:
    explicit GridRenderer(int cellSize);

    void draw(sf::RenderWindow &window, const Grid &grid) const;

private:
    int cellSize_;
};
