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
    AIStrategy strategy;
    int maxDepth;
    int currentPlayer; // 1 = O, 2 = X

    Move askHumanMove() const;
    Move chooseAiMove();
    void printResult(int winner) const;

public:
    Game(int rows, int cols, int winLength, GameMode mode,
         AIStrategy strategy = AIStrategy::GREEDY, int maxDepth = 4, int startPlayer = 1);
    void run();
};