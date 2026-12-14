#pragma once
#include "Entity.hpp"
#include "Maze.hpp"

enum class Direction { Up, Down, Left, Right };

class Player : public Entity {
public:
    explicit Player(Position start) : Entity(start, '@') {}

    // Próbuje się ruszyć; zwraca true, jeśli ruch się udał.
    bool tryMove(Direction dir, const Maze& maze);

    int steps() const { return steps_; }

private:
    static Position toOffset(Direction dir);
    int steps_ = 0;
};
