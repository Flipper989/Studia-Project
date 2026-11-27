#include "ui.h"
#include <iostream>

int UI::readIntInRange(const char* prompt, int minVal, int maxVal) const {
    int value = 0;
    while (true) {
        std::cout << prompt << " (" << minVal << ".." << maxVal << "): ";
        if (std::cin >> value && value >= minVal && value <= maxVal) {
            return value;
        }

        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
        std::cout << "Niepoprawna wartosc! Podaj liczbe z zakresu "
                  << minVal << ".." << maxVal << ".\n";
    }
}

GameSettings UI::showMenuAndGetSettings() const {
    GameSettings settings;

    std::cout << "==========================================\n";
    std::cout << "          KOLKO I KRZYZYK - MENU\n";
    std::cout << "==========================================\n";
    std::cout << "1. Czlowiek vs Czlowiek\n";
    std::cout << "2. Czlowiek vs AI\n";
    std::cout << "3. AI vs AI (symulacja)\n";
    std::cout << "4. Eksperymenty (3x3, 4x4, 5x5) -> CSV\n";

    int modeChoice = readIntInRange("Wybierz opcje", 1, 4);
    if (modeChoice == 4) {
        settings.runBenchmarks = true;
        return settings;
    }

    if (modeChoice == 1) {
        settings.mode = GameMode::HUMAN_VS_HUMAN;
    } else if (modeChoice == 2) {
        settings.mode = GameMode::HUMAN_VS_AI;
    } else {
        settings.mode = GameMode::AI_VS_AI;
    }

    if (settings.mode != GameMode::HUMAN_VS_HUMAN) {
        std::cout << "\nStrategia AI:\n";
        std::cout << "1. Zachlanna (szybka, lokalne priorytety)\n";
        std::cout << "2. Minimax (pelne drzewo do maxDepth)\n";
        std::cout << "3. Alfa-Beta (Minimax z odcinaniem galezi)\n";

        int stratChoice = readIntInRange("Wybierz strategie AI", 1, 3);
        if (stratChoice == 1) {
            settings.strategy = AIStrategy::GREEDY;
        } else if (stratChoice == 2) {
            settings.strategy = AIStrategy::MINIMAX;
        } else {
            settings.strategy = AIStrategy::ALPHA_BETA;
        }

        if (settings.strategy != AIStrategy::GREEDY) {
            settings.maxDepth = readIntInRange("Maksymalna glebokosc (maxDepth)", 1, 6);
        }
    }

    settings.rows = readIntInRange("Liczba wierszy", 3, 10);
    settings.cols = readIntInRange("Liczba kolumn", 3, 10);

    int maxWin = (settings.rows > settings.cols) ? settings.rows : settings.cols;
    settings.winLength = readIntInRange("Dlugosc linii do wygranej", 3, maxWin);

    return settings;
}