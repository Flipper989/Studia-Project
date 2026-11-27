#include "stats.h"
#include "mapa.h"
#include "ai.h"
#include <fstream>
#include <iostream>
#include <iomanip>

// Zapisuje punkt startowy zegara o wysokiej rozdzielczości
void StatsTracker::startTimer() {
    startTime = std::chrono::high_resolution_clock::now();
}

// Oblicza różnicę czasu od wywołania startTimer() i przelicza na milisekundy
double StatsTracker::stopTimerMs() const {
    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = endTime - startTime;
    return elapsed.count();
}

// Przeprowadza eksperymenty na planszach 3x3, 4x4 i 5x5 dla strategii:
// GREEDY, MINIMAX oraz ALPHA_BETA, wypisuje wyniki i zapisuje je do pliku CSV
void StatsTracker::runExperimentsAndExportCSV(const std::string& filename) const {
    const int sizes[3] = {3, 4, 5};
    const int testDepth = 4; // stała głębokość dla uczciwego porównania Minimax vs Alfa-Beta
    AI ai;
    std::vector<MoveStats> results;

    std::cout << "\nTrwa uruchamianie eksperymentow (3x3, 4x4, 5x5, maxDepth = "
              << testDepth << ")...\n\n";

    for (int size : sizes) {
        std::string sizeLabel = std::to_string(size) + "x" + std::to_string(size);

        // Przygotowujemy identyczną pozycję startową (2 ruchy na planszy) dla każdej strategii
        Map baseMap(size, size, 3);
        baseMap.makeMove(Move{0, 0}, 1);
        baseMap.makeMove(Move{size / 2, size / 2}, 2);

        // 1. Test strategii GREEDY
        {
            Map testMap = baseMap;
            StatsTracker timer;
            timer.startTimer();
            ai.chooseGreedyMove(testMap, 1);
            double ms = timer.stopTimerMs();

            results.push_back(MoveStats{sizeLabel, "GREEDY", 1, 1, ms});
        }

        // 2. Test strategii MINIMAX (bez cięć Alfa-Beta)
        {
            Map testMap = baseMap;
            long long nodes = 0;
            StatsTracker timer;
            timer.startTimer();
            ai.chooseMinimaxMove(testMap, 1, testDepth, false, nodes);
            double ms = timer.stopTimerMs();

            results.push_back(MoveStats{sizeLabel, "MINIMAX", testDepth, nodes, ms});
        }

        // 3. Test strategii ALPHA_BETA (z odcinaniem gałęzi)
        {
            Map testMap = baseMap;
            long long nodes = 0;
            StatsTracker timer;
            timer.startTimer();
            ai.chooseMinimaxMove(testMap, 1, testDepth, true, nodes);
            double ms = timer.stopTimerMs();

            results.push_back(MoveStats{sizeLabel, "ALPHA_BETA", testDepth, nodes, ms});
        }
    }

    // Wypisanie podsumowania w konsoli
    std::cout << std::left << std::setw(10) << "Plansza"
              << std::setw(14) << "Strategia"
              << std::setw(10) << "Depth"
              << std::setw(18) << "Odwiedzone wezly"
              << "Czas [ms]\n";
    std::cout << "------------------------------------------------------------------\n";

    for (const auto& r : results) {
        std::cout << std::left << std::setw(10) << r.boardSize
                  << std::setw(14) << r.strategyName
                  << std::setw(10) << r.maxDepth
                  << std::setw(18) << r.visitedNodes
                  << std::fixed << std::setprecision(4) << r.executionTimeMs << "\n";
    }

    // Zapis wyników do pliku CSV (separator ';' dobrze otwiera się w polskim Excelu)
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "\nBlad: nie udalo sie zapisac pliku " << filename << "!\n";
        return;
    }

    file << "Plansza;Strategia;MaxDepth;VisitedNodes;ExecutionTimeMs\n";
    for (const auto& r : results) {
        file << r.boardSize << ";"
             << r.strategyName << ";"
             << r.maxDepth << ";"
             << r.visitedNodes << ";"
             << std::fixed << std::setprecision(4) << r.executionTimeMs << "\n";
    }
    file.close();

    std::cout << "\nWyniki zostaly wyeksportowane do pliku: " << filename << "\n";
}