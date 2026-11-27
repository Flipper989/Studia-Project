#include "mapa.h"
#include <iostream>

//Konstruktor wykorzystujący schemat z mapa.h
Map::Map(int row,int col,int winLength){
    this->row = row;
    this->col = col;
    this->winLength = winLength;
    board.assign(row, std::vector<int>(col, 0));
}

//System Rysowania GUI
void Map::paintMap() const{
    printf(" ");
    for(int z = 0;z < col;z++){
        printf("===");
    }
    printf("\n");
    printf(" ");
    int wynik;
    for(int z = 0;z < col;z++){
        wynik = z;
        printf(" %d ",wynik+1);
    }
    printf("\n");
    
    //Rysowanie numeracji wierszy.
for(int r = 0; r < row;r++){
    int wynik;
    wynik = r;
    printf("%d",wynik+1);

    //Rysowanie rozgrywki.
 for(int c = 0;c < col;c++){
    if(board[r][c] == 0){
        printf("| |");
    }
    if(board[r][c] == 1){
        printf("|O|");
    }
    if(board[r][c] == 2){
        printf("|X|");
    }
 }
 printf("\n");
 printf(" ");
    for(int z = 0;z < col;z++){
        printf("---");
    }
 printf("\n");
}
printf(" ");
for(int x = 0;x < col;x++){
    printf("===");
}
printf("\n");
}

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