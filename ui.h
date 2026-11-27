#pragma once
#include "game.h"

struct GameSettings {
    int rows = 3;
    int cols = 3;
    int winLength = 3;
    GameMode mode = GameMode::HUMAN_VS_AI;
    AIStrategy strategy = AIStrategy::ALPHA_BETA;
    int maxDepth = 4;
    bool runBenchmarks = false; // true, gdy użytkownik wybierze opcję 4 (eksperymenty CSV)
};

class UI {
private:
    int readIntInRange(const char* prompt, int minVal, int maxVal) const;

public:
    GameSettings showMenuAndGetSettings() const;
};