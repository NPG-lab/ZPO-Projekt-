#include "MazeGenerator.hpp"
#include <algorithm>
#include <array>
#include <stdexcept>
#include <vector>

MazeGenerator::MazeGenerator(unsigned seed) : rng_(seed) {}

Maze MazeGenerator::generate(int width, int height, double loopChance) {
    if (!(loopChance >= 0.0 && loopChance <= 1.0)) {  // łapie też NaN
        throw std::invalid_argument("MazeGenerator: loopChance musi należeć do [0, 1]");
    }

    // Wymiary muszą być nieparzyste i wystarczająco duże
    width = std::max(5, width | 1);
    height = std::max(5, height | 1);

    Maze maze(width, height);
    carvePassages(maze);
    addLoops(maze, loopChance);
    maze.set({width - 2, height - 2}, Tile::Exit);
    return maze;
}

void MazeGenerator::carvePassages(Maze& maze) {
    const std::array<Position, 4> dirs{{{0, -2}, {0, 2}, {-2, 0}, {2, 0}}};

    std::vector<Position> stack;
    Position start = startPosition();
    maze.set(start, Tile::Floor);
    stack.push_back(start);

    while (!stack.empty()) {
        Position cur = stack.back();

        std::vector<Position> candidates;
        for (const auto& d : dirs) {
            Position next = cur + d;
            if (maze.inBounds(next) && next.x > 0 && next.y > 0 &&
                next.x < maze.width() - 1 && next.y < maze.height() - 1 &&
                maze.at(next) == Tile::Wall) {
                candidates.push_back(d);
            }
        }

        if (candidates.empty()) {
            stack.pop_back();
            continue;
        }

        std::uniform_int_distribution<size_t> pick(0, candidates.size() - 1);
        Position d = candidates[pick(rng_)];
        Position between{cur.x + d.x / 2, cur.y + d.y / 2};
        Position next = cur + d;

        maze.set(between, Tile::Floor);
        maze.set(next, Tile::Floor);
        stack.push_back(next);
    }
}

void MazeGenerator::addLoops(Maze& maze, double chance) {
    if (chance <= 0.0) return;
    std::uniform_real_distribution<double> roll(0.0, 1.0);

    for (int y = 1; y < maze.height() - 1; ++y) {
        for (int x = 1; x < maze.width() - 1; ++x) {
            Position p{x, y};
            if (maze.at(p) != Tile::Wall) continue;

            bool horizontal = maze.isWalkable({x - 1, y}) && maze.isWalkable({x + 1, y});
            bool vertical = maze.isWalkable({x, y - 1}) && maze.isWalkable({x, y + 1});
            if ((horizontal || vertical) && roll(rng_) < chance) {
                maze.set(p, Tile::Floor);
            }
        }
    }
}
