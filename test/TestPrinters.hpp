#pragma once
// Czytelne wypisywanie typów domenowych w komunikatach GoogleTest.
#include <ostream>

#include "Maze.hpp"
#include "Position.hpp"

inline void PrintTo(const Position& p, std::ostream* os) {
    *os << "(" << p.x << ", " << p.y << ")";
}

inline void PrintTo(Tile t, std::ostream* os) {
    switch (t) {
        case Tile::Wall:  *os << "Tile::Wall"; break;
        case Tile::Floor: *os << "Tile::Floor"; break;
        case Tile::Exit:  *os << "Tile::Exit"; break;
    }
}
