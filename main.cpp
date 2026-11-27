#include <iostream>
#include "mapa.h"
#include "ai.h"
#include "ui.h"
#include "game.h"

int main() {
    //TEST
UI ui;
    GameSettings settings = ui.showMenuAndGetSettings();

    Game game(settings.rows, settings.cols, settings.winLength, settings.mode);
    game.run();

    return 0;
}