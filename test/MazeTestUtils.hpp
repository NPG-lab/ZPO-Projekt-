#pragma once
// Pomocnicze funkcje współdzielone przez testy (nie są częścią gry).
#include <algorithm>
#include <map>
#include <optional>
#include <queue>
#include <vector>

#include "Maze.hpp"
#include "Player.hpp"
#include "Position.hpp"

namespace testutil {

inline const Position kDirs[4] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

inline int countTiles(const Maze& maze, Tile tile) {
    int n = 0;
    for (int y = 0; y < maze.height(); ++y)
        for (int x = 0; x < maze.width(); ++x)
            if (maze.at({x, y}) == tile) ++n;
    return n;
}

inline int countWalkable(const Maze& maze) {
    return countTiles(maze, Tile::Floor) + countTiles(maze, Tile::Exit);
}

// Liczba pól osiągalnych ze `from` (BFS po polach przechodnich).
inline int reachableCount(const Maze& maze, Position from) {
    if (!maze.isWalkable(from)) return 0;
    std::vector<bool> seen(maze.width() * maze.height(), false);
    std::queue<Position> q;
    q.push(from);
    seen[from.y * maze.width() + from.x] = true;
    int count = 0;
    while (!q.empty()) {
        Position cur = q.front();
        q.pop();
        ++count;
        for (const auto& d : kDirs) {
            Position next = cur + d;
            if (maze.isWalkable(next) && !seen[next.y * maze.width() + next.x]) {
                seen[next.y * maze.width() + next.x] = true;
                q.push(next);
            }
        }
    }
    return count;
}

inline bool isReachable(const Maze& maze, Position from, Position to) {
    // dla uproszczenia: dodatkowe BFS z zatrzymaniem na celu
    if (!maze.isWalkable(from) || !maze.isWalkable(to)) return false;
    std::vector<bool> seen(maze.width() * maze.height(), false);
    std::queue<Position> q;
    q.push(from);
    seen[from.y * maze.width() + from.x] = true;
    while (!q.empty()) {
        Position cur = q.front();
        q.pop();
        if (cur == to) return true;
        for (const auto& d : kDirs) {
            Position next = cur + d;
            if (maze.isWalkable(next) && !seen[next.y * maze.width() + next.x]) {
                seen[next.y * maze.width() + next.x] = true;
                q.push(next);
            }
        }
    }
    return false;
}

// Najkrótsza ścieżka jako ciąg kierunków (pusty, gdy brak ścieżki lub from == to).
inline std::optional<std::vector<Direction>> shortestPath(const Maze& maze, Position from,
                                                          Position to) {
    if (!maze.isWalkable(from) || !maze.isWalkable(to)) return std::nullopt;

    struct Step { Position prev; Direction dir; };
    std::map<std::pair<int, int>, Step> parent;
    std::queue<Position> q;
    q.push(from);
    parent[{from.x, from.y}] = {from, Direction::Up};

    const Direction dirs[4] = {Direction::Up, Direction::Down, Direction::Left, Direction::Right};
    while (!q.empty()) {
        Position cur = q.front();
        q.pop();
        if (cur == to) break;
        for (int i = 0; i < 4; ++i) {
            Position next = cur + kDirs[i];
            if (maze.isWalkable(next) && !parent.count({next.x, next.y})) {
                parent[{next.x, next.y}] = {cur, dirs[i]};
                q.push(next);
            }
        }
    }
    if (!parent.count({to.x, to.y})) return std::nullopt;

    std::vector<Direction> path;
    for (Position cur = to; cur != from; cur = parent[{cur.x, cur.y}].prev) {
        path.push_back(parent[{cur.x, cur.y}].dir);
    }
    std::reverse(path.begin(), path.end());
    return path;
}

// Plansza width x height, ściany na obrzeżu, wnętrze to Floor.
inline Maze makeOpenRoom(int width, int height) {
    Maze maze(width, height);
    for (int y = 1; y < height - 1; ++y)
        for (int x = 1; x < width - 1; ++x) maze.set({x, y}, Tile::Floor);
    return maze;
}

}  // namespace testutil
