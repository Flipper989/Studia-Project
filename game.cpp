#include "game.h"
#include <iostream>

// Konstruktor: tworzy planszę o zadanych wymiarach i ustawia tryb oraz gracza startowego
Game::Game(int rows, int cols, int winLength, GameMode mode, int startPlayer)
    : map(rows, cols, winLength), mode(mode), currentPlayer(startPlayer) {
}

// Pobiera współrzędne w formacie [kolumna]|[rzad], np. 1|2 (numerowane od 1)
Move Game::askHumanMove() const {
    int c = 0, r = 0;
    char sep = '\0';

    while (true) {
        std::cout << "Podaj [kolumna]|[rzad], np. 1|2 (kolumny 1.." << map.getCols()
                  << ", rzedy 1.." << map.getRows() << "): ";

        // Wczytujemy: liczba (kolumna), znak '|', liczba (rzad)
        if (std::cin >> c >> sep >> r && sep == '|') {
            return Move{r - 1, c - 1};
        }

        // Czyszczenie bufora wejścia przy błędnym formacie (np. brak '|' lub litery)
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Niepoprawny format! Wpisz wspolrzedne jako kolumna|rzad, np. 1|2.\n";
    }
}

// Wypisuje końcowy stan planszy oraz informację o zwycięzcy lub remisie
void Game::printResult(int winner) const {
    map.paintMap();
    if (winner != 0) {
        std::cout << "\nKoniec gry! Wygrywa gracz " << winner
                  << (winner == 1 ? " (O)" : " (X)") << "!\n";
    } else {
        std::cout << "\nKoniec gry! Remis.\n";
    }
}

// Główna pętla gry: trwa dopóki nie ma zwycięzcy i są jeszcze wolne pola
void Game::run() {
    while (true) {
        map.paintMap();
        std::cout << "\nTura gracza " << currentPlayer
                  << (currentPlayer == 1 ? " (O)" : " (X)") << "\n";

        bool isAiTurn = (mode == GameMode::AI_VS_AI) ||
                        (mode == GameMode::HUMAN_VS_AI && currentPlayer == 2);

        Move move{-1, -1};
        if (isAiTurn) {
            move = ai.chooseGreedyMove(map, currentPlayer);
            // Wypisujemy ruch AI w tym samym formacie [kolumna]|[rzad]
            std::cout << "AI wybiera pole: " << (move.col + 1)
                      << "|" << (move.row + 1) << "\n";
        } else {
            move = askHumanMove();
        }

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