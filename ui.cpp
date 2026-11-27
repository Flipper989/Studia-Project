#include "ui.h"
#include <iostream>

// Wczytuje liczbę całkowitą w przedziale [minVal, maxVal] i odrzuca błędne dane
int UI::readIntInRange(const char* prompt, int minVal, int maxVal) const {
    int value = 0;
    while (true) {
        std::cout << prompt << " (" << minVal << ".." << maxVal << "): ";
        if (std::cin >> value && value >= minVal && value <= maxVal) {
            return value;
        }

        // Gdy wejście jest nieliczbowe, resetujemy flagę błędu i czyścimy resztę linii
        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
        std::cout << "Niepoprawna wartosc! Podaj liczbe z zakresu "
                  << minVal << ".." << maxVal << ".\n";
    }
}

// Wyświetla menu główne i zwraca skonfigurowane parametry gry
GameSettings UI::showMenuAndGetSettings() const {
    GameSettings settings;

    std::cout << "==============================\n";
    std::cout << "     KOLKO I KRZYZYK - MENU\n";
    std::cout << "==============================\n";
    std::cout << "1. Czlowiek vs Czlowiek\n";
    std::cout << "2. Czlowiek vs AI (zachlanny)\n";
    std::cout << "3. AI vs AI (symulacja)\n";

    int modeChoice = readIntInRange("Wybierz tryb gry", 1, 3);
    if (modeChoice == 1) {
        settings.mode = GameMode::HUMAN_VS_HUMAN;
    } else if (modeChoice == 2) {
        settings.mode = GameMode::HUMAN_VS_AI;
    } else {
        settings.mode = GameMode::AI_VS_AI;
    }

    // Ograniczamy rozmiar np. do 3..10, żeby konsola była czytelna i nie zacięła się na wielkiej planszy
    settings.rows = readIntInRange("Liczba wierszy", 3, 10);
    settings.cols = readIntInRange("Liczba kolumn", 3, 10);

    // Długość linii wygrywającej nie może być większa niż dłuższy bok planszy
    int maxWin = (settings.rows > settings.cols) ? settings.rows : settings.cols;
    settings.winLength = readIntInRange("Dlugosc linii do wygranej", 3, maxWin);

    return settings;
}