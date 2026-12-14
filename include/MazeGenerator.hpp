#pragma once
#include <random>
#include "Maze.hpp"

// Generuje losowy labirynt algorytmem "recursive backtracker" (DFS z cofaniem).
class MazeGenerator {
public:
    explicit MazeGenerator(unsigned seed = std::random_device{}());

    // Wymiary są zaokrąglane do nieparzystych i podnoszone do minimum 5x5.
    // loopChance - szansa na usunięcie ściany tworzącej pętlę, z przedziału [0, 1]
    // (0.0 = idealny labirynt bez pętli). Poza przedziałem (lub NaN) rzuca std::invalid_argument.
    Maze generate(int width, int height, double loopChance = 0.05);

    static Position startPosition() { return {1, 1}; }

private:
    void carvePassages(Maze& maze);
    void addLoops(Maze& maze, double chance);

    std::mt19937 rng_;
};
