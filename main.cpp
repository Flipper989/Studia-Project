#include <iostream>
#include "ui.h"
#include "game.h"
#include "stats.h"

int main() {
    UI ui;
    char playAgain = 't';

    while (playAgain == 't' || playAgain == 'T') {
        GameSettings settings = ui.showMenuAndGetSettings();

        if (settings.runBenchmarks) {
            StatsTracker stats;
            stats.runExperimentsAndExportCSV("wyniki.csv");
        } else {
            Game game(settings.rows, settings.cols, settings.winLength,
                      settings.mode, settings.strategy, settings.maxDepth);
            game.run();
        }

        std::cout << "\nCzy chcesz wrocic do menu? (t/n): ";
        std::cin >> playAgain;
        std::cin.ignore(10000, '\n');
        std::cout << "\n";
    }

    std::cout << "Nacisnij Enter, aby zamknac program...";
    std::cin.get();
    return 0;
}