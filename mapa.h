#pragma once
#include <vector>

struct Move
{
    int row,col;
};

class Map{
    private:
    int row,col,winLength;
    std::vector<std::vector<int>> board;

    public:
    Map(int row,int col,int winLength);
        void paintMap() const;
    bool makeMove(const Move& move, int player);
    bool undoMove(const Move& move);
    std::vector<Move> getLegalMoves() const;
    int getCell(int r, int c) const;

    int checkWinner() const;
    bool isFull() const;
    int getRows() const;
    int getCols() const;
    int getWinLength() const;
};