#include <iostream>
#include "mapa.h"

int main() {
    //TEST
    Map gra(3, 3, 3);
    gra.makeMove({0, 0}, 1); // O
    gra.makeMove({1, 1}, 2); // X
    gra.makeMove({0, 1}, 1); // O
    gra.makeMove({1, 0}, 2); // X
    gra.makeMove({0, 2}, 1); // O -> wygrywa gracz 1

    gra.paintMap();
    std::cout << "\nZwyciezca: " << gra.checkWinner();
    std::cout << "\nCzy pelna: " << gra.isFull();
    std::cout << "\nWolne ruchy: " << gra.getLegalMoves().size() << "\n";

    gra.undoMove({0, 2});
    std::cout << "Po cofnieciu zwyciezca: " << gra.checkWinner() << "\n";

    return 0;
}