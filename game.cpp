#include "game.h"
#include "stats.h"
#include <iostream>
#include <iomanip>

Game::Game(int rows, int cols, int winLength, GameMode mode,
           AIStrategy strategy, int maxDepth, int startPlayer)
    : map(rows, cols, winLength),
      mode(mode),
      strategy(strategy),
      maxDepth(maxDepth),
      currentPlayer(startPlayer) {
}

Move Game::askHumanMove() const {
    int c = 0, r = 0;
    char sep = '\0';

    while (true) {
        std::cout << "Podaj [kolumna]|[rzad], np. 1|2 (kolumny 1.." << map.getCols()
                  << ", rzedy 1.." << map.getRows() << "): ";

        if (std::cin >> c >> sep >> r && sep == '|') {
            return Move{r - 1, c - 1};
        }

        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Niepoprawny format! Wpisz wspolrzedne jako kolumna|rzad, np. 1|2.\n";
    }
}

// Wybiera ruch AI i mierzy zarówno visitedNodes, jak i executionTimeMs
Move Game::chooseAiMove() {
    long long visitedNodes = 1;
    Move move{-1, -1};

    StatsTracker timer;
    timer.startTimer();

    if (strategy == AIStrategy::GREEDY) {
        move = ai.chooseGreedyMove(map, currentPlayer);
    } else if (strategy == AIStrategy::MINIMAX) {
        move = ai.chooseMinimaxMove(map, currentPlayer, maxDepth, false, visitedNodes);
    } else {
        move = ai.chooseMinimaxMove(map, currentPlayer, maxDepth, true, visitedNodes);
    }

    double elapsedMs = timer.stopTimerMs();

    std::cout << "AI wybiera pole: " << (move.col + 1) << "|" << (move.row + 1)
              << " (wezly: " << visitedNodes
              << ", czas: " << std::fixed << std::setprecision(3) << elapsedMs << " ms)\n";

    return move;
}

void Game::printResult(int winner) const {
    map.paintMap();
    if (winner != 0) {
        std::cout << "\nKoniec gry! Wygrywa gracz " << winner
                  << (winner == 1 ? " (O)" : " (X)") << "!\n";
    } else {
        std::cout << "\nKoniec gry! Remis.\n";
    }
}

void Game::run() {
    while (true) {
        map.paintMap();
        std::cout << "\nTura gracza " << currentPlayer
                  << (currentPlayer == 1 ? " (O)" : " (X)") << "\n";

        bool isAiTurn = (mode == GameMode::AI_VS_AI) ||
                        (mode == GameMode::HUMAN_VS_AI && currentPlayer == 2);

        Move move = isAiTurn ? chooseAiMove() : askHumanMove();

        if (!map.makeMove(move, currentPlayer)) {
            std::cout << "Ruch odrzucony (pole zajete lub poza zakresem). Sprobuj ponownie.\n";
            continue;
        }

        int winner = map.checkWinner();
        if (winner != 0 || map.isFull()) {
            printResult(winner);
            break;
        }

        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }
}