#include "ai.h"
#include <vector>
#include <algorithm>

// Strategia A: algorytm zachłanny (wygrana -> blokada -> środek -> pierwszy wolny)
Move AI::chooseGreedyMove(Map& map, int aiPlayer) const {
    int opponent = (aiPlayer == 1) ? 2 : 1;
    std::vector<Move> legalMoves = map.getLegalMoves();

    if (legalMoves.empty()) {
        return Move{-1, -1};
    }

    // 1. Natychmiastowa wygrana
    for (const Move& move : legalMoves) {
        if (map.makeMove(move, aiPlayer)) {
            bool wins = (map.checkWinner() == aiPlayer);
            map.undoMove(move);
            if (wins) return move;
        }
    }

    // 2. Blokada wygranej przeciwnika
    for (const Move& move : legalMoves) {
        if (map.makeMove(move, opponent)) {
            bool opponentWins = (map.checkWinner() == opponent);
            map.undoMove(move);
            if (opponentWins) return move;
        }
    }

    // 3. Środek planszy
    Move center{map.getRows() / 2, map.getCols() / 2};
    for (const Move& move : legalMoves) {
        if (move.row == center.row && move.col == center.col) {
            return move;
        }
    }

    return legalMoves.front();
}

// #7: Funkcja heurystyczna oceniająca niepełne układy na planszy
// Zwraca dodatnie punkty, gdy przewagę ma aiPlayer, a ujemne, gdy przewagę ma przeciwnik
int AI::evaluateBoard(const Map& map, int aiPlayer) const {
    int opponent = (aiPlayer == 1) ? 2 : 1;
    int winner = map.checkWinner();

    if (winner == aiPlayer) return 10000;
    if (winner == opponent) return -10000;

    int rows = map.getRows();
    int cols = map.getCols();
    int winLen = map.getWinLength();
    int score = 0;

    const int dRow[4] = {0, 1, 1, 1};
    const int dCol[4] = {1, 0, 1, -1};

    // Sprawdzamy każde możliwe "okno" o długości winLength w 4 kierunkach
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            for (int dir = 0; dir < 4; dir++) {
                int endR = r + (winLen - 1) * dRow[dir];
                int endC = c + (winLen - 1) * dCol[dir];

                if (endR < 0 || endR >= rows || endC < 0 || endC >= cols) {
                    continue;
                }

                int aiCount = 0;
                int oppCount = 0;

                for (int k = 0; k < winLen; k++) {
                    int cell = map.getCell(r + k * dRow[dir], c + k * dCol[dir]);
                    if (cell == aiPlayer) aiCount++;
                    else if (cell == opponent) oppCount++;
                }

                // Linia ma wartość tylko wtedy, gdy nie jest zablokowana przez drugiego gracza
                if (aiCount > 0 && oppCount == 0) {
                    score += aiCount * aiCount * 10;
                } else if (oppCount > 0 && aiCount == 0) {
                    score -= oppCount * oppCount * 10;
                }
            }
        }
    }

    return score;
}

// #9: Klasyczny Minimax z limitem głębokości maxDepth
int AI::minimax(Map& map, int depth, int maxDepth, bool isMaximizing,
                int aiPlayer, long long& visitedNodes) const {
    visitedNodes++;
    int opponent = (aiPlayer == 1) ? 2 : 1;
    int winner = map.checkWinner();

    // Warunki stopu rekurencji: ktoś wygrał, remis albo osiągnięto limit głębokości
    if (winner == aiPlayer) return 10000 - depth; // szybsza wygrana jest lepsza
    if (winner == opponent) return -10000 + depth;
    if (map.isFull() || depth >= maxDepth) {
        return evaluateBoard(map, aiPlayer);
    }

    std::vector<Move> moves = map.getLegalMoves();

    if (isMaximizing) {
        int bestScore = -1000000;
        for (const Move& move : moves) {
            map.makeMove(move, aiPlayer);
            int score = minimax(map, depth + 1, maxDepth, false, aiPlayer, visitedNodes);
            map.undoMove(move);
            bestScore = std::max(bestScore, score);
        }
        return bestScore;
    } else {
        int bestScore = 1000000;
        for (const Move& move : moves) {
            map.makeMove(move, opponent);
            int score = minimax(map, depth + 1, maxDepth, true, aiPlayer, visitedNodes);
            map.undoMove(move);
            bestScore = std::min(bestScore, score);
        }
        return bestScore;
    }
}

// #8: Minimax z odcinaniem gałęzi Alfa-Beta (ten sam wynik, ale znacznie mniej węzłów)
int AI::alphaBeta(Map& map, int depth, int maxDepth, int alpha, int beta,
                  bool isMaximizing, int aiPlayer, long long& visitedNodes) const {
    visitedNodes++;
    int opponent = (aiPlayer == 1) ? 2 : 1;
    int winner = map.checkWinner();

    if (winner == aiPlayer) return 10000 - depth;
    if (winner == opponent) return -10000 + depth;
    if (map.isFull() || depth >= maxDepth) {
        return evaluateBoard(map, aiPlayer);
    }

    std::vector<Move> moves = map.getLegalMoves();

    if (isMaximizing) {
        int bestScore = -1000000;
        for (const Move& move : moves) {
            map.makeMove(move, aiPlayer);
            int score = alphaBeta(map, depth + 1, maxDepth, alpha, beta, false, aiPlayer, visitedNodes);
            map.undoMove(move);

            bestScore = std::max(bestScore, score);
            alpha = std::max(alpha, bestScore);
            if (beta <= alpha) {
                break; // Odcięcie beta: przeciwnik nigdy nie dopuści do tej gałęzi
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000000;
        for (const Move& move : moves) {
            map.makeMove(move, opponent);
            int score = alphaBeta(map, depth + 1, maxDepth, alpha, beta, true, aiPlayer, visitedNodes);
            map.undoMove(move);

            bestScore = std::min(bestScore, score);
            beta = std::min(beta, bestScore);
            if (beta <= alpha) {
                break; // Odcięcie alfa: maksymalizujący gracz ma już lepszą opcję
            }
        }
        return bestScore;
    }
}

// Wybiera najlepszy ruch za pomocą Minimax lub Alfa-Beta
Move AI::chooseMinimaxMove(Map& map, int aiPlayer, int maxDepth, bool useAlphaBeta, long long& visitedNodes) const {
    visitedNodes = 0;
    std::vector<Move> moves = map.getLegalMoves();
    if (moves.empty()) {
        return Move{-1, -1};
    }

    Move bestMove = moves.front();
    int bestScore = -1000000;

    for (const Move& move : moves) {
        map.makeMove(move, aiPlayer);
        int score = useAlphaBeta
            ? alphaBeta(map, 1, maxDepth, -1000000, 1000000, false, aiPlayer, visitedNodes)
            : minimax(map, 1, maxDepth, false, aiPlayer, visitedNodes);
        map.undoMove(move);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}