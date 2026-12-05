#include <cstring>

#include "interface_humaine/ConsoleGame.h"
#include "interface_humaine/Game.h"

namespace {
const int ConsoleGridWidth = 80;
const int ConsoleGridHeight = 40; // plus petit : tient dans un terminal
}  // namespace

int main(int argc, char *argv[]) {
    bool consoleMode = false;
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--console") == 0) {
            consoleMode = true;
        }
    }

    if (consoleMode) {
        ConsoleGame console(ConsoleGridWidth, ConsoleGridHeight);
        console.run();
    } else {
        Game game;
        game.run();
    }

    return 0;
}
