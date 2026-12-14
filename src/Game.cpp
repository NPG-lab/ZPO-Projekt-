#include "Game.hpp"

Game::Game()
    : maze_(5, 5), player_(MazeGenerator::startPosition()) {
    startLevel();
}

void Game::startLevel() {
    int w = 21 + (level_ - 1) * 4;
    int h = 11 + (level_ - 1) * 2;
    if (w > 79) w = 79;   // limit, żeby mieścić się w typowym terminalu
    if (h > 31) h = 31;

    maze_ = generator_.generate(w, h);
    player_.setPosition(MazeGenerator::startPosition());
}

bool Game::handleInput(Key key) {
    switch (key) {
        case Key::Up:    player_.tryMove(Direction::Up, maze_); break;
        case Key::Down:  player_.tryMove(Direction::Down, maze_); break;
        case Key::Left:  player_.tryMove(Direction::Left, maze_); break;
        case Key::Right: player_.tryMove(Direction::Right, maze_); break;
        case Key::Quit:  return false;
        case Key::Unknown: break;
    }
    return true;
}

void Game::run() {
    terminal_.clear();
    bool running = true;
    while (running) {
        renderer_.draw(maze_, player_, level_);
        running = handleInput(terminal_.readKey());

        if (maze_.at(player_.position()) == Tile::Exit) {
            ++level_;
            startLevel();
            terminal_.clear();
        }
    }
}
