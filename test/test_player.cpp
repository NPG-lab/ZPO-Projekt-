#include <gtest/gtest.h>

#include "Maze.hpp"
#include "TestPrinters.hpp"
#include "MazeGenerator.hpp"
#include "MazeTestUtils.hpp"
#include "Player.hpp"

using namespace testutil;

TEST(PlayerTest, StartsAtGivenPositionWithZeroSteps) {
    Player p({2, 3});
    EXPECT_EQ(p.position(), (Position{2, 3}));
    EXPECT_EQ(p.steps(), 0);
}

TEST(PlayerTest, GlyphIsAtSign) {
    Player p({0, 0});
    EXPECT_EQ(p.glyph(), '@');
}

TEST(PlayerTest, MovesInAllFourDirections) {
    Maze maze = makeOpenRoom(7, 7);
    Player p({3, 3});

    EXPECT_TRUE(p.tryMove(Direction::Up, maze));
    EXPECT_EQ(p.position(), (Position{3, 2}));
    EXPECT_TRUE(p.tryMove(Direction::Right, maze));
    EXPECT_EQ(p.position(), (Position{4, 2}));
    EXPECT_TRUE(p.tryMove(Direction::Down, maze));
    EXPECT_EQ(p.position(), (Position{4, 3}));
    EXPECT_TRUE(p.tryMove(Direction::Left, maze));
    EXPECT_EQ(p.position(), (Position{3, 3}));
    EXPECT_EQ(p.steps(), 4);
}

TEST(PlayerTest, MovesExactlyOneCellPerCall) {
    Maze maze = makeOpenRoom(9, 9);
    Player p({4, 4});
    p.tryMove(Direction::Right, maze);
    EXPECT_EQ(p.position(), (Position{5, 4}));
}

TEST(PlayerTest, IsBlockedByWallInEveryDirection) {
    Maze maze(3, 3);
    maze.set({1, 1}, Tile::Floor);  // samotne pole otoczone ścianami
    Player p({1, 1});

    for (Direction d : {Direction::Up, Direction::Down, Direction::Left, Direction::Right}) {
        EXPECT_FALSE(p.tryMove(d, maze));
        EXPECT_EQ(p.position(), (Position{1, 1}));
    }
    EXPECT_EQ(p.steps(), 0);
}

TEST(PlayerTest, FailedMoveDoesNotCountAsStep) {
    Maze maze(4, 3);
    maze.set({1, 1}, Tile::Floor);
    maze.set({2, 1}, Tile::Floor);
    Player p({1, 1});

    EXPECT_TRUE(p.tryMove(Direction::Right, maze));
    EXPECT_FALSE(p.tryMove(Direction::Right, maze));
    EXPECT_FALSE(p.tryMove(Direction::Up, maze));
    EXPECT_EQ(p.steps(), 1);
    EXPECT_EQ(p.position(), (Position{2, 1}));
}

TEST(PlayerTest, CannotLeaveMazeThroughOpenEdge) {
    Maze maze(3, 3);
    for (int y = 0; y < 3; ++y)
        for (int x = 0; x < 3; ++x) maze.set({x, y}, Tile::Floor);  // brak ścian na obrzeżu

    Player topLeft({0, 0});
    EXPECT_FALSE(topLeft.tryMove(Direction::Up, maze));
    EXPECT_FALSE(topLeft.tryMove(Direction::Left, maze));
    EXPECT_EQ(topLeft.position(), (Position{0, 0}));

    Player bottomRight({2, 2});
    EXPECT_FALSE(bottomRight.tryMove(Direction::Down, maze));
    EXPECT_FALSE(bottomRight.tryMove(Direction::Right, maze));
    EXPECT_EQ(bottomRight.position(), (Position{2, 2}));
}

TEST(PlayerTest, CanStepOntoExitTile) {
    Maze maze(4, 3);
    maze.set({1, 1}, Tile::Floor);
    maze.set({2, 1}, Tile::Exit);
    Player p({1, 1});
    EXPECT_TRUE(p.tryMove(Direction::Right, maze));
    EXPECT_EQ(maze.at(p.position()), Tile::Exit);
}

TEST(PlayerTest, MovingBackAndForthRestoresPositionButCountsSteps) {
    Maze maze = makeOpenRoom(5, 5);
    Player p({2, 2});
    p.tryMove(Direction::Left, maze);
    p.tryMove(Direction::Right, maze);
    EXPECT_EQ(p.position(), (Position{2, 2}));
    EXPECT_EQ(p.steps(), 2);
}

TEST(PlayerTest, SetPositionDoesNotChangeStepCounter) {
    Maze maze = makeOpenRoom(5, 5);
    Player p({1, 1});
    p.tryMove(Direction::Right, maze);
    p.setPosition({1, 1});  // np. start nowego poziomu
    EXPECT_EQ(p.position(), (Position{1, 1}));
    EXPECT_EQ(p.steps(), 1);
}

TEST(PlayerTest, WorksThroughConstMazeReference) {
    const Maze maze = makeOpenRoom(5, 5);
    Player p({2, 2});
    EXPECT_TRUE(p.tryMove(Direction::Up, maze));
}

TEST(PlayerTest, CanWalkGeneratedMazeFromStartToExit) {
    // Test integracyjny Player + Maze + MazeGenerator.
    for (unsigned seed = 0; seed < 20; ++seed) {
        MazeGenerator gen(seed);
        Maze maze = gen.generate(31, 15);
        Position exit{maze.width() - 2, maze.height() - 2};

        auto path = shortestPath(maze, MazeGenerator::startPosition(), exit);
        ASSERT_TRUE(path.has_value()) << "seed=" << seed;

        Player p(MazeGenerator::startPosition());
        for (Direction d : *path) ASSERT_TRUE(p.tryMove(d, maze)) << "seed=" << seed;

        EXPECT_EQ(p.position(), exit) << "seed=" << seed;
        EXPECT_EQ(maze.at(p.position()), Tile::Exit);
        EXPECT_EQ(p.steps(), static_cast<int>(path->size()));
    }
}

TEST(PlayerTest, CannotWalkThroughWallsInGeneratedMaze) {
    MazeGenerator gen(4);
    Maze maze = gen.generate(21, 11, 0.0);
    Player p(MazeGenerator::startPosition());

    // Na brzeg planszy (x=0, y=0) nigdy nie da się wejść.
    EXPECT_FALSE(p.tryMove(Direction::Up, maze));
    EXPECT_FALSE(p.tryMove(Direction::Left, maze));
    EXPECT_EQ(p.steps(), 0);
}
