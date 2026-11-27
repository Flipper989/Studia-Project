#pragma once
#include "mapa.h"
#include "ai.h"

// Dostępne tryby rozgrywki
enum class GameMode {
    HUMAN_VS_HUMAN,
    HUMAN_VS_AI,
    AI_VS_AI
};

// Klasa sterująca przebiegiem całej partii (pętla tur, ruchy, koniec gry)
class Game {
private:
    Map map;
    AI ai;
    GameMode mode;
    int currentPlayer; // 1 = O, 2 = X

    Move askHumanMove() const;
    void printResult(int winner) const;

public:
    Game(int rows, int cols, int winLength, GameMode mode, int startPlayer = 1);
    void run();
};