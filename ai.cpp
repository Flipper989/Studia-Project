#include "ai.h"
#include <vector>

Move AI::chooseGreedyMove(Map& map, int aiPlayer) const {
    // Wyznaczamy numer przeciwnika: jeśli AI to 1 (O), rywal to 2 (X), i odwrotnie
    int opponent = (aiPlayer == 1) ? 2 : 1;

    // Pobieramy listę wszystkich wolnych pól na planszy
    std::vector<Move> legalMoves = map.getLegalMoves();

    // Zabezpieczenie: jeśli plansza jest pełna i nie ma legalnych ruchów
    if (legalMoves.empty()) {
        return Move{-1, -1};
    }

    // 1. Szukamy ruchu, który od razu daje wygraną AI
    for (const Move& move : legalMoves) {
        if (map.makeMove(move, aiPlayer)) {
            bool wins = (map.checkWinner() == aiPlayer);
            map.undoMove(move); // zawsze cofamy testowy ruch, żeby nie zepsuć planszy
            if (wins) {
                return move;
            }
        }
    }

    // 2. Szukamy ruchu, którym przeciwnik wygrałby w kolejnym ruchu, i go blokujemy
    for (const Move& move : legalMoves) {
        if (map.makeMove(move, opponent)) {
            bool opponentWins = (map.checkWinner() == opponent);
            map.undoMove(move); // cofamy symulację ruchu przeciwnika
            if (opponentWins) {
                return move;
            }
        }
    }

    // 3. Próbujemy zająć środek planszy (zazwyczaj daje najwięcej potencjalnych linii)
    Move center{map.getRows() / 2, map.getCols() / 2};
    for (const Move& move : legalMoves) {
        if (move.row == center.row && move.col == center.col) {
            return move;
        }
    }

    // 4. Gdy żaden z powyższych warunków nie zadziała, bierzemy pierwszy wolny ruch
    return legalMoves.front();
}