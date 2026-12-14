#include "Player.hpp"

Position Player::toOffset(Direction dir) {
    switch (dir) {
        case Direction::Up:    return {0, -1};
        case Direction::Down:  return {0, 1};
        case Direction::Left:  return {-1, 0};
        case Direction::Right: return {1, 0};
    }
    return {0, 0};
}

bool Player::tryMove(Direction dir, const Maze& maze) {
    Position target = pos_ + toOffset(dir);
    if (!maze.isWalkable(target)) return false;
    pos_ = target;
    ++steps_;
    return true;
}
