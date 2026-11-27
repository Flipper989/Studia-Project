#pragma once
#include "mapa.h"

// Dostępne strategie sztucznej inteligencji
enum class AIStrategy {
    GREEDY,     // Strategia A: algorytm zachłanny
    MINIMAX,    // Strategia B: Minimax z limitem głębokości
    ALPHA_BETA  // Strategia B + optymalizacja cięciami Alfa-Beta
};

// Klasa odpowiedzialna za wybór ruchu przez komputer (AI)
class AI {
private:
    // Heurystyka oceniająca stan planszy z perspektywy aiPlayer (#7)
    int evaluateBoard(const Map& map, int aiPlayer) const;

    // Rekurencyjny Minimax z limitem maxDepth (#9)
    int minimax(Map& map, int depth, int maxDepth, bool isMaximizing,
                int aiPlayer, long long& visitedNodes) const;

    // Rekurencyjny Minimax z cięciami Alfa-Beta (#8)
    int alphaBeta(Map& map, int depth, int maxDepth, int alpha, int beta,
                  bool isMaximizing, int aiPlayer, long long& visitedNodes) const;

public:
    // Strategia zachłanna:
    // 1) wygrywa od razu, jeśli ma ruch dający wygraną,
    // 2) blokuje przeciwnika, jeśli ten wygrywa w kolejnym ruchu,
    // 3) zajmuje środek planszy, jeśli jest wolny,
    // 4) w przeciwnym razie wybiera pierwszy dostępny legalny ruch.
    Move chooseGreedyMove(Map& map, int aiPlayer) const;

    // Wybiera najlepszy ruch algorytmem Minimax lub Alfa-Beta i zlicza odwiedzone węzły
    Move chooseMinimaxMove(Map& map, int aiPlayer, int maxDepth,
                           bool useAlphaBeta, long long& visitedNodes) const;
};