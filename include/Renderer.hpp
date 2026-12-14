#pragma once
#include "Maze.hpp"
#include "Player.hpp"

class Renderer {
public:
    void draw(const Maze& maze, const Player& player, int level) const;
};
