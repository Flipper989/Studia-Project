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