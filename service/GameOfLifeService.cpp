#include "GameOfLifeService.h"

#include <cstdlib>

#include "GridFileLoader.h"

GameOfLifeService::GameOfLifeService(int width, int height)
    : grid_(width, height) {}

const Grid &GameOfLifeService::getGrid() const {
    return grid_;
}

void GameOfLifeService::randomize(double probabilityAlive) {
    int threshold = static_cast<int>(probabilityAlive * 100.0);
    for (int x = 0; x < grid_.getWidth(); ++x) {
        for (int y = 0; y < grid_.getHeight(); ++y) {
            bool alive = (std::rand() % 100) < threshold;
            grid_.setAlive(x, y, alive);
        }
    }
}

void GameOfLifeService::clear() {
    for (int x = 0; x < grid_.getWidth(); ++x) {
        for (int y = 0; y < grid_.getHeight(); ++y) {
            grid_.setAlive(x, y, false);
        }
    }
}

void GameOfLifeService::toggleCell(int x, int y) {
    grid_.toggle(x, y);
}

void GameOfLifeService::loadFromFile(const std::string &path) {

    std::vector<std::vector<bool>> pattern = GridFileLoader::load(path);

    clear();

    int patternHeight = static_cast<int>(pattern.size());
    for (int y = 0; y < patternHeight; ++y) {
        int patternWidth = static_cast<int>(pattern[y].size());
        for (int x = 0; x < patternWidth; ++x) {
            grid_.setAlive(x, y, pattern[y][x]); 
        }
    }
}

int GameOfLifeService::countAliveNeighbors(int x, int y) const {
    int count = 0;
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx == 0 && dy == 0) {
                continue; 
            }
            if (grid_.isAlive(x + dx, y + dy)) {
                ++count;
            }
        }
    }
    return count;
}

void GameOfLifeService::step() {
    Grid next(grid_.getWidth(), grid_.getHeight());

    for (int x = 0; x < grid_.getWidth(); ++x) {
        for (int y = 0; y < grid_.getHeight(); ++y) {
            int neighbors = countAliveNeighbors(x, y);
            bool alive = grid_.isAlive(x, y);

            bool willBeAlive = alive ? (neighbors == 2 || neighbors == 3)
                                      : (neighbors == 3);
            next.setAlive(x, y, willBeAlive);
        }
    }

    grid_ = next;
}
