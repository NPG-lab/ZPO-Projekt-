#include "Maze.hpp"
#include <stdexcept>
#include <string>

namespace {
int requirePositive(int value, const char* name) {
    if (value <= 0) {
        throw std::invalid_argument(std::string("Maze: ") + name + " musi być dodatnie");
    }
    return value;
}
}  // namespace

Maze::Maze(int width, int height)
    : width_(requirePositive(width, "width")),
      height_(requirePositive(height, "height")),
      tiles_(static_cast<size_t>(width_) * static_cast<size_t>(height_), Tile::Wall) {}

bool Maze::inBounds(Position p) const {
    return p.x >= 0 && p.y >= 0 && p.x < width_ && p.y < height_;
}

Tile Maze::at(Position p) const {
    return inBounds(p) ? tiles_[p.y * width_ + p.x] : Tile::Wall;
}

void Maze::set(Position p, Tile t) {
    if (inBounds(p)) tiles_[p.y * width_ + p.x] = t;
}

bool Maze::isWalkable(Position p) const {
    return at(p) != Tile::Wall;
}
