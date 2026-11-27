#pragma once
#include <chrono>
#include <string>
#include <vector>

// Pojedynczy rekord pomiarowy z ruchu lub z eksperymentu
struct MoveStats {
    std::string boardSize;     // np. "3x3", "4x4", "5x5"
    std::string strategyName;  // np. "GREEDY", "MINIMAX", "ALPHA_BETA"
    int maxDepth = 0;          // limit głębokości przeszukiwania
    long long visitedNodes = 0;// liczba odwiedzonych stanów drzewa gry
    double executionTimeMs = 0.0; // czas wykonania w milisekundach
};

// Moduł pomiaru czasu (std::chrono) oraz eksportu statystyk do pliku CSV (#6 i #5)
class StatsTracker {
private:
    std::chrono::high_resolution_clock::time_point startTime;

public:
    // Uruchamia stoper przed wywołaniem algorytmu AI
    void startTimer();

    // Zatrzymuje stoper i zwraca czas wykonania w milisekundach (z dokładnością ułamkową)
    double stopTimerMs() const;

    // Uruchamia serię eksperymentów (3x3, 4x4, 5x5) dla wszystkich strategii AI
    // i zapisuje wyniki do pliku CSV (domyślnie "wyniki.csv")
    void runExperimentsAndExportCSV(const std::string& filename = "wyniki.csv") const;
};