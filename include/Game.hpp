#pragma once
#include "MazeGenerator.hpp"
#include "Player.hpp"
#include "Renderer.hpp"
#include "Terminal.hpp"

class Game {
public:
    Game();
    void run();

private:
    void startLevel();
    bool handleInput(Key key);  // false = koniec gry

    Terminal terminal_;
    Renderer renderer_;
    MazeGenerator generator_;
    Maze maze_;
    Player player_;
    int level_ = 1;
};
