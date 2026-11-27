#include "mapa.h"
#include <iostream>

// Konstruktor: zapisuje wymiary planszy, długość linii wygrywającej
// i wypełnia dynamiczną planszę (wektor wektorów) zerami (0 = puste pole)
Map::Map(int row, int col, int winLength) {
    this->row = row;
    this->col = col;
    this->winLength = winLength;
    board.assign(row, std::vector<int>(col, 0));
}

// Rysuje planszę w konsoli wraz z ramkami oraz numeracją kolumn i wierszy
void Map::paintMap() const {
    // Górna ramka nad nagłówkiem kolumn
    printf(" ");
    for (int z = 0; z < col; z++) {
        printf("===");
    }
    printf("\n");

    // Numeracja kolumn (1..col)
    printf(" ");
    for (int z = 0; z < col; z++) {
        printf(" %d ", z + 1);
    }
    printf("\n");

    // Kolejne wiersze planszy wraz z etykietą wiersza i separatorami
    for (int r = 0; r < row; r++) {
        printf("%d", r + 1);

        // Zawartość komórek w bieżącym wierszu: 0 = puste, 1 = O, 2 = X
        for (int c = 0; c < col; c++) {
            if (board[r][c] == 0) {
                printf("| |");
            } else if (board[r][c] == 1) {
                printf("|O|");
            } else if (board[r][c] == 2) {
                printf("|X|");
            }
        }
        printf("\n");

        // Poziomy separator między wierszami
        printf(" ");
        for (int z = 0; z < col; z++) {
            printf("---");
        }
        printf("\n");
    }

    // Dolna ramka zamykająca planszę i przejście do nowej linii
    printf(" ");
    for (int x = 0; x < col; x++) {
        printf("===");
    }
    printf("\n");
}

// Stawia znak gracza (1 lub 2) na wskazanym polu, jeśli ruch jest poprawny
bool Map::makeMove(const Move& move, int player) {
    if (player != 1 && player != 2) {
        return false;
    }
    if (move.row < 0 || move.row >= row || move.col < 0 || move.col >= col) {
        return false;
    }
    if (board[move.row][move.col] != 0) {
        return false;
    }

    board[move.row][move.col] = player;
    return true;
}

// Cofa ruch (zeruje pole), przydatne przy symulacjach ruchów przez AI
bool Map::undoMove(const Move& move) {
    if (move.row < 0 || move.row >= row || move.col < 0 || move.col >= col) {
        return false;
    }
    if (board[move.row][move.col] == 0) {
        return false;
    }

    board[move.row][move.col] = 0;
    return true;
}

// Zwraca listę wszystkich wolnych pól na planszy
std::vector<Move> Map::getLegalMoves() const {
    std::vector<Move> moves;
    for (int r = 0; r < row; r++) {
        for (int c = 0; c < col; c++) {
            if (board[r][c] == 0) {
                moves.push_back(Move{r, c});
            }
        }
    }
    return moves;
}

// Sprawdza, czy na planszy nie zostało już żadne wolne pole (0)
bool Map::isFull() const {
    for (int r = 0; r < row; r++) {
        for (int c = 0; c < col; c++) {
            if (board[r][c] == 0) {
                return false;
            }
        }
    }
    return true;
}

// Sprawdza, czy któryś gracz ma winLength znaków pod rząd:
// w poziomie, w pionie lub na jednej z dwóch przekątnych. Zwraca 1, 2 lub 0.
int Map::checkWinner() const {
    const int dRow[4] = {0, 1, 1, 1};
    const int dCol[4] = {1, 0, 1, -1};

    for (int r = 0; r < row; r++) {
        for (int c = 0; c < col; c++) {
            int player = board[r][c];
            if (player == 0) {
                continue;
            }

            for (int dir = 0; dir < 4; dir++) {
                int count = 1;
                int nr = r + dRow[dir];
                int nc = c + dCol[dir];

                while (count < winLength &&
                       nr >= 0 && nr < row &&
                       nc >= 0 && nc < col &&
                       board[nr][nc] == player) {
                    count++;
                    nr += dRow[dir];
                    nc += dCol[dir];
                }

                if (count == winLength) {
                    return player;
                }
            }
        }
    }

    return 0;
}

// Zwraca wartość pola na planszy (0 = puste, 1 = O, 2 = X)
int Map::getCell(int r, int c) const {
    if (r < 0 || r >= row || c < 0 || c >= col) {
        return 0;
    }
    return board[r][c];
}

// Gettery odczytujące prywatne parametry planszy bez modyfikacji obiektu
int Map::getRows() const {
    return row;
}

int Map::getCols() const {
    return col;
}

int Map::getWinLength() const {
    return winLength;
}