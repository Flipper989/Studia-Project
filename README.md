# Studia-Project

# Projekt Zaliczeniowy P2 – Kółko i Krzyżyk (AI & Przeszukiwanie Przestrzeni Stanów)

## 📋 Tablica zadań (Kanban)
👉 **[Kliknij tutaj, aby otworzyć tablicę projektu (Todo / In progress / Done)](https://github.com/users/Flipper989/projects/1/views/2)**

Projekt realizowany w języku **C++**, którego celem jest praktyczne zastosowanie algorytmów przeszukiwania przestrzeni stanów gry (Minimax, cięcia Alfa-Beta) oraz analiza ich złożoności obliczeniowej na przykładzie zmodyfikowanej gry w kółko i krzyżyk.

---

## Podział prac w zespole (3 osoby)

* **Moduł 1 – Rdzeń gry, GUI konsoli i tryby rozgrywki:** dynamiczna plansza (`3x3`, `4x4`, `5x5`), logika ruchów i warunków wygranej, interfejs tekstowy, walidacja danych wejściowych, tryby gry (`Human vs AI`, `AI vs AI`).
* **Moduł 2 – Sztuczna Inteligencja (AI):** implementacja strategii podstawowej (zachłannej/losowej) oraz zaawansowanej (Minimax + cięcia Alfa-Beta, funkcja heurystyczna).
* **Moduł 3 – Statystyki, testy i sprawozdanie:** pomiar czasu generowania ruchu, zliczanie odwiedzonych węzłów drzewa gry, eksport wyników do CSV, wykresy oraz analiza złożoności.

---

## Wymagania na oceny i plan implementacji

| Ocena | Wymagania z instrukcji | Nasza możliwość implementacji |
| :--- | :--- | :--- |
| **3.0** | Kompilujący się program w C++, poprawna logika gry, 2 strategie AI (zachłanna + podstawowy Minimax), podstawowe statystyki (np. `3x3`) i analiza teoretyczna. | Klasa `Map` dla `3x3`, prosta strategia blokująco-losowa + czysty Minimax, podstawowy pomiar czasu i wyników gier. |
| **3.5** | Podział obiektowy na pliki `.h`/`.cpp`, odporność na błędne dane gracza, testy dla min. 2 konfiguracji (np. różne głębokości lub `4x4`), tabele porównawcze. | Rozdzielenie na `mapa.h/.cpp`, `ai.h/.cpp`, `game.h/.cpp`; bezpieczny parser wejścia (np. `B2` z obsługą błędów strumienia `std::cin`); testy dla `3x3` i `4x4`. |
| **4.0** | Nowoczesny C++ (referencje, `const`, kontenery STL), poprawne cięcia **Alfa-Beta**, wykresy porównawcze czasu i węzłów, analiza ograniczeń wydajnościowych. | Zastąpienie surowych tablic przez `std::vector`, metody oznaczone jako `const`, pełne Alfa-Beta z ustawianą głębokością (`maxDepth`), wykresy w sprawozdaniu. |
| **4.5** | Zaawansowane modyfikacje zasad (nietypowe warunki wygranej lub graf), heurystyka oceny niepełnych układów, wyznaczenie momentu krytycznego drzewa. | Konfigurowalna długość linii wygrywającej (`winLength`) lub układ typu kwadrat `2x2` / kształt `L`; punktacja heurystyczna otwartych linii; eksperymenty dla `5x5`. |
| **5.0** | Wzorcowa architektura (np. inteligentne wskaźniki), zaawansowane algorytmy (**Negamax**, **Iterative Deepening**), naukowe sprawozdanie z analizą statystyczną. | Polimorfizm strategii z `std::unique_ptr<IStrategy>`, wariant Negamax lub Iterative Deepening z limitem czasu, formalne omówienie wzrostu drzewa gry. |

---

## Struktura plików projektu

```text
Projekt-P2/
├── .gitignore
├── README.md
└── src/
    ├── main.cpp        # Punkt startowy programu
    ├── mapa.h / .cpp   # Dynamiczna plansza, ruchy, sprawdzanie wygranej
    ├── ui.h / .cpp     # Interfejs konsolowy (rysowanie mapy, menu, walidacja)
    ├── game.h / .cpp   # Pętla gry i tryby (Człowiek vs AI, AI vs AI)
    ├── ai.h / .cpp     # Strategie AI (Greedy, Minimax, Alpha-Beta)
    └── stats.h / .cpp  # Pomiar czasu, licznik węzłów, zapis do CSV
