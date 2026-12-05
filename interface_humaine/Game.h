#pragma once

#include <SFML/Graphics.hpp>

#include "../service/GameOfLifeService.h"
#include "GridRenderer.h"


class Game {
public:
    Game();

    void run();

private:
    void processEvents();
    void render();
    void handleMouseClick(int pixelX, int pixelY);

    static const int CellSize = 10;
    static const int GridWidth = 80;
    static const int GridHeight = 80;

    sf::RenderWindow window_;
    GameOfLifeService service_;
    GridRenderer renderer_;

    sf::Clock clock_;
    sf::Time updateInterval_;
    bool isPaused_;
};
