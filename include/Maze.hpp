#pragma once
#include <vector>
#include "Position.hpp"

enum class Tile { Wall, Floor, Exit };

// Przechowuje siatkę kafelków (plansza). Nie wie nic o generowaniu ani o graczu.
class Maze {
public:
    // Rzuca std::invalid_argument, gdy width <= 0 lub height <= 0.
    Maze(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }

    bool inBounds(Position p) const;

    // Pole poza planszą traktowane jest jak ściana.
    Tile at(Position p) const;

    // Zapis poza planszą jest ignorowany.
    void set(Position p, Tile t);

    // Przechodnie są pola Floor i Exit; ściany i pola poza planszą nie.
    bool isWalkable(Position p) const;

private:
    int width_;
    int height_;
    std::vector<Tile> tiles_;
};
