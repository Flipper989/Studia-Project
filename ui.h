#pragma once
#include "game.h"

// Parametry rozgrywki zebrane od użytkownika w menu startowym
struct GameSettings {
    int rows = 3;
    int cols = 3;
    int winLength = 3;
    GameMode mode = GameMode::HUMAN_VS_AI;
};

// Moduł interfejsu konsolowego: menu wyboru parametrów i bezpieczna walidacja wejścia
class UI {
private:
    int readIntInRange(const char* prompt, int minVal, int maxVal) const;

public:
    GameSettings showMenuAndGetSettings() const;
};