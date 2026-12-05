#include "GridRenderer.h"

GridRenderer::GridRenderer(int cellSize) : cellSize_(cellSize) {}

void GridRenderer::draw(sf::RenderWindow &window, const Grid &grid) const {
    // Une seule forme, reutilisee pour chaque cellule vivante.
    sf::RectangleShape cellShape(
        {static_cast<float>(cellSize_ - 1), static_cast<float>(cellSize_ - 1)});
    cellShape.setFillColor(sf::Color::White);

    for (int x = 0; x < grid.getWidth(); ++x) {
        for (int y = 0; y < grid.getHeight(); ++y) {
            if (grid.isAlive(x, y)) {
                cellShape.setPosition({static_cast<float>(x * cellSize_),
                                        static_cast<float>(y * cellSize_)});
                window.draw(cellShape);
            }
        }
    }
}
