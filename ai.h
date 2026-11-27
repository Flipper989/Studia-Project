#pragma once
#include "mapa.h"

// Klasa odpowiedzialna za wybór ruchu przez komputer (AI)
class AI {
public:
    // Strategia zachłanna:
    // 1) wygrywa od razu, jeśli ma ruch dający wygraną,
    // 2) blokuje przeciwnika, jeśli ten wygrywa w kolejnym ruchu,
    // 3) zajmuje środek planszy, jeśli jest wolny,
    // 4) w przeciwnym razie wybiera pierwszy dostępny legalny ruch.
    Move chooseGreedyMove(Map& map, int aiPlayer) const;
};