#include <gtest/gtest.h>

#include <stdexcept>

#include "Maze.hpp"
#include "TestPrinters.hpp"

TEST(MazeTest, ReportsDimensions) {
    Maze maze(7, 3);
    EXPECT_EQ(maze.width(), 7);
    EXPECT_EQ(maze.height(), 3);
}

TEST(MazeTest, NewMazeConsistsOnlyOfWalls) {
    Maze maze(4, 3);
    for (int y = 0; y < 3; ++y)
        for (int x = 0; x < 4; ++x) {
            EXPECT_EQ(maze.at({x, y}), Tile::Wall);
            EXPECT_FALSE(maze.isWalkable({x, y}));
        }
}

TEST(MazeTest, MinimalOneByOneMazeIsValid) {
    Maze maze(1, 1);
    EXPECT_TRUE(maze.inBounds({0, 0}));
    maze.set({0, 0}, Tile::Floor);
    EXPECT_EQ(maze.at({0, 0}), Tile::Floor);
}

TEST(MazeTest, ThrowsOnZeroWidth) { EXPECT_THROW(Maze(0, 5), std::invalid_argument); }
TEST(MazeTest, ThrowsOnZeroHeight) { EXPECT_THROW(Maze(5, 0), std::invalid_argument); }
TEST(MazeTest, ThrowsOnNegativeWidth) { EXPECT_THROW(Maze(-1, 5), std::invalid_argument); }
TEST(MazeTest, ThrowsOnNegativeHeight) { EXPECT_THROW(Maze(5, -1), std::invalid_argument); }
TEST(MazeTest, ThrowsOnBothDimensionsInvalid) { EXPECT_THROW(Maze(0, 0), std::invalid_argument); }

TEST(MazeTest, InBoundsAcceptsAllCorners) {
    Maze maze(5, 4);
    EXPECT_TRUE(maze.inBounds({0, 0}));
    EXPECT_TRUE(maze.inBounds({4, 0}));
    EXPECT_TRUE(maze.inBounds({0, 3}));
    EXPECT_TRUE(maze.inBounds({4, 3}));
}

TEST(MazeTest, InBoundsRejectsPositionsJustOutside) {
    Maze maze(5, 4);
    EXPECT_FALSE(maze.inBounds({-1, 0}));
    EXPECT_FALSE(maze.inBounds({0, -1}));
    EXPECT_FALSE(maze.inBounds({5, 0}));
    EXPECT_FALSE(maze.inBounds({0, 4}));
    EXPECT_FALSE(maze.inBounds({5, 4}));
}

TEST(MazeTest, AtOutsideBoundsReturnsWall) {
    Maze maze(3, 3);
    EXPECT_EQ(maze.at({-1, 1}), Tile::Wall);
    EXPECT_EQ(maze.at({1, -1}), Tile::Wall);
    EXPECT_EQ(maze.at({3, 1}), Tile::Wall);
    EXPECT_EQ(maze.at({1, 3}), Tile::Wall);
    EXPECT_EQ(maze.at({1000, -1000}), Tile::Wall);
}

TEST(MazeTest, SetThenAtReturnsStoredTile) {
    Maze maze(3, 3);
    maze.set({1, 1}, Tile::Floor);
    maze.set({2, 2}, Tile::Exit);
    EXPECT_EQ(maze.at({1, 1}), Tile::Floor);
    EXPECT_EQ(maze.at({2, 2}), Tile::Exit);
    maze.set({1, 1}, Tile::Wall);
    EXPECT_EQ(maze.at({1, 1}), Tile::Wall);
}

TEST(MazeTest, SetOutsideBoundsIsIgnored) {
    Maze maze(3, 3);
    EXPECT_NO_THROW(maze.set({-1, 0}, Tile::Floor));
    EXPECT_NO_THROW(maze.set({3, 0}, Tile::Floor));
    EXPECT_NO_THROW(maze.set({0, 3}, Tile::Floor));
    for (int y = 0; y < 3; ++y)
        for (int x = 0; x < 3; ++x) EXPECT_EQ(maze.at({x, y}), Tile::Wall);
}

TEST(MazeTest, SetAffectsOnlyTheGivenCell) {
    // Wykrywa błędne indeksowanie wiersz/kolumna w tablicy jednowymiarowej.
    Maze maze(3, 2);
    maze.set({2, 0}, Tile::Floor);
    EXPECT_EQ(maze.at({2, 0}), Tile::Floor);
    EXPECT_EQ(maze.at({0, 1}), Tile::Wall);
    EXPECT_EQ(maze.at({1, 1}), Tile::Wall);
    EXPECT_EQ(maze.at({2, 1}), Tile::Wall);
    EXPECT_EQ(maze.at({0, 0}), Tile::Wall);
}

TEST(MazeTest, NonSquareMazeAddressesAllCellsDistinctly) {
    Maze maze(6, 2);
    for (int y = 0; y < 2; ++y)
        for (int x = 0; x < 6; ++x) maze.set({x, y}, x == y ? Tile::Exit : Tile::Floor);
    EXPECT_EQ(maze.at({0, 0}), Tile::Exit);
    EXPECT_EQ(maze.at({1, 1}), Tile::Exit);
    EXPECT_EQ(maze.at({5, 0}), Tile::Floor);
    EXPECT_EQ(maze.at({5, 1}), Tile::Floor);
}

TEST(MazeTest, FloorAndExitAreWalkable) {
    Maze maze(3, 3);
    maze.set({1, 1}, Tile::Floor);
    maze.set({2, 1}, Tile::Exit);
    EXPECT_TRUE(maze.isWalkable({1, 1}));
    EXPECT_TRUE(maze.isWalkable({2, 1}));
}

TEST(MazeTest, WallIsNotWalkable) {
    Maze maze(3, 3);
    EXPECT_FALSE(maze.isWalkable({1, 1}));
}

TEST(MazeTest, OutsideBoundsIsNotWalkable) {
    Maze maze(3, 3);
    maze.set({0, 0}, Tile::Floor);
    EXPECT_FALSE(maze.isWalkable({-1, 0}));
    EXPECT_FALSE(maze.isWalkable({0, -1}));
    EXPECT_FALSE(maze.isWalkable({3, 0}));
    EXPECT_FALSE(maze.isWalkable({0, 3}));
}
