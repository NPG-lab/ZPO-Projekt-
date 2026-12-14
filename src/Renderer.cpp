#include "Renderer.hpp"
#include <cstdio>
#include <string>

void Renderer::draw(const Maze& maze, const Player& player, int level) const {
    std::string out = "\033[H";  // kursor na początek (bez migotania)
    out += "Poziom: " + std::to_string(level) +
           "   Kroki: " + std::to_string(player.steps()) + "\033[K\n";

    for (int y = 0; y < maze.height(); ++y) {
        for (int x = 0; x < maze.width(); ++x) {
            Position p{x, y};
            if (p == player.position()) {
                out += player.glyph();
                continue;
            }
            switch (maze.at(p)) {
                case Tile::Wall:  out += '#'; break;
                case Tile::Floor: out += ' '; break;
                case Tile::Exit:  out += '>'; break;
            }
        }
        out += '\n';
    }
    out += "\nWASD / strzałki - ruch, Q - wyjście\033[K\n";
    std::fputs(out.c_str(), stdout);
    std::fflush(stdout);
}
