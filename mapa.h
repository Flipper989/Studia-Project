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
};