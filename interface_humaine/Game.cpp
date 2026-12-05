#include "Game.h"

#include <cstdlib>
#include <ctime>
#include <optional>

Game::Game()
    : window_(sf::VideoMode({static_cast<unsigned int>(GridWidth * CellSize),
                              static_cast<unsigned int>(GridHeight * CellSize)}),
              "Game of Life"),
      service_(GridWidth, GridHeight),
      renderer_(CellSize),
      updateInterval_(sf::milliseconds(100)),
      isPaused_(true) {

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    window_.setFramerateLimit(60);
}

void Game::run() {
    while (window_.isOpen()) {
        processEvents();

        if (!isPaused_ && clock_.getElapsedTime() >= updateInterval_) {
            service_.step();
            clock_.restart();
        }

        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
        } else if (const auto *keyPressed =
                       event->getIf<sf::Event::KeyPressed>()) {
            switch (keyPressed->code) {
                case sf::Keyboard::Key::Space:
                    isPaused_ = !isPaused_;
                    break;
                case sf::Keyboard::Key::R:
                    service_.randomize();
                    break;
                case sf::Keyboard::Key::C:
                    service_.clear();
                    break;
                default:
                    break;
            }
        } else if (const auto *mousePressed =
                       event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mousePressed->button == sf::Mouse::Button::Left) {
                handleMouseClick(mousePressed->position.x,
                                  mousePressed->position.y);
            }
        }
    }
}

void Game::handleMouseClick(int pixelX, int pixelY) {
    int x = pixelX / CellSize;
    int y = pixelY / CellSize;
    service_.toggleCell(x, y); // le service ignore les coordonnees hors plateau
}

void Game::render() {
    window_.clear(sf::Color::Black);
    renderer_.draw(window_, service_.getGrid());
    window_.display();
}
