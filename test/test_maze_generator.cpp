#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <stdexcept>

#include "MazeGenerator.hpp"
#include "TestPrinters.hpp"
#include "MazeTestUtils.hpp"

using namespace testutil;

namespace {
Position exitOf(const Maze& m) { return {m.width() - 2, m.height() - 2}; }

bool sameLayout(const Maze& a, const Maze& b) {
    if (a.width() != b.width() || a.height() != b.height()) return false;
    for (int y = 0; y < a.height(); ++y)
        for (int x = 0; x < a.width(); ++x)
            if (a.at({x, y}) != b.at({x, y})) return false;
    return true;
}
}  // namespace

TEST(MazeGeneratorTest, StartPositionIsOneOne) {
    EXPECT_EQ(MazeGenerator::startPosition(), (Position{1, 1}));
}

TEST(MazeGeneratorTest, OddDimensionsAreKept) {
    MazeGenerator gen(1);
    Maze maze = gen.generate(21, 11);
    EXPECT_EQ(maze.width(), 21);
    EXPECT_EQ(maze.height(), 11);
}

TEST(MazeGeneratorTest, EvenDimensionsAreRoundedUpToOdd) {
    MazeGenerator gen(1);
    Maze maze = gen.generate(20, 10);
    EXPECT_EQ(maze.width(), 21);
    EXPECT_EQ(maze.height(), 11);
}

TEST(MazeGeneratorTest, TooSmallDimensionsAreRaisedToMinimum) {
    MazeGenerator gen(1);
    for (int size : {1, 2, 3, 4}) {
        Maze maze = gen.generate(size, size);
        EXPECT_EQ(maze.width(), 5) << "size=" << size;
        EXPECT_EQ(maze.height(), 5) << "size=" << size;
    }
}

TEST(MazeGeneratorTest, ZeroAndNegativeDimensionsAreRaisedToMinimum) {
    MazeGenerator gen(1);
    Maze zero = gen.generate(0, 0);
    EXPECT_EQ(zero.width(), 5);
    EXPECT_EQ(zero.height(), 5);
    Maze negative = gen.generate(-9, -4);
    EXPECT_EQ(negative.width(), 5);
    EXPECT_EQ(negative.height(), 5);
}

TEST(MazeGeneratorTest, MinimumMazeIsStillSolvable) {
    MazeGenerator gen(7);
    Maze maze = gen.generate(5, 5);
    EXPECT_TRUE(isReachable(maze, MazeGenerator::startPosition(), exitOf(maze)));
}

TEST(MazeGeneratorTest, NonSquareMazesAreSolvable) {
    MazeGenerator gen(3);
    for (auto [w, h] : {std::pair{41, 5}, std::pair{5, 41}, std::pair{31, 9}}) {
        Maze maze = gen.generate(w, h);
        EXPECT_TRUE(isReachable(maze, MazeGenerator::startPosition(), exitOf(maze)))
            << w << "x" << h;
    }
}

TEST(MazeGeneratorTest, StartTileIsFloor) {
    MazeGenerator gen(2);
    Maze maze = gen.generate(21, 11);
    EXPECT_EQ(maze.at(MazeGenerator::startPosition()), Tile::Floor);
}

TEST(MazeGeneratorTest, ExactlyOneExitInBottomRightCorner) {
    MazeGenerator gen(2);
    Maze maze = gen.generate(21, 11);
    EXPECT_EQ(maze.at(exitOf(maze)), Tile::Exit);
    EXPECT_EQ(countTiles(maze, Tile::Exit), 1);
}

TEST(MazeGeneratorTest, OuterBorderIsAlwaysWall) {
    for (double loops : {0.0, 0.5, 1.0}) {
        MazeGenerator gen(3);
        Maze maze = gen.generate(21, 11, loops);
        for (int x = 0; x < maze.width(); ++x) {
            EXPECT_EQ(maze.at({x, 0}), Tile::Wall) << "loops=" << loops;
            EXPECT_EQ(maze.at({x, maze.height() - 1}), Tile::Wall) << "loops=" << loops;
        }
        for (int y = 0; y < maze.height(); ++y) {
            EXPECT_EQ(maze.at({0, y}), Tile::Wall) << "loops=" << loops;
            EXPECT_EQ(maze.at({maze.width() - 1, y}), Tile::Wall) << "loops=" << loops;
        }
    }
}

TEST(MazeGeneratorTest, EveryCellOnOddCoordinatesIsOpen) {
    MazeGenerator gen(5);
    Maze maze = gen.generate(21, 11, 0.0);
    for (int y = 1; y < maze.height(); y += 2)
        for (int x = 1; x < maze.width(); x += 2)
            EXPECT_TRUE(maze.isWalkable({x, y})) << x << "," << y;
}

TEST(MazeGeneratorTest, PerfectMazeIsATree) {
    // Idealny labirynt o C komórkach ma dokładnie C-1 przejść, czyli 2C-1 pól przechodnich,
    // a wszystkie są osiągalne ze startu (spójny graf bez cykli).
    for (unsigned seed = 0; seed < 25; ++seed) {
        MazeGenerator gen(seed);
        Maze maze = gen.generate(21, 11, 0.0);
        int cells = ((maze.width() - 1) / 2) * ((maze.height() - 1) / 2);
        EXPECT_EQ(countWalkable(maze), 2 * cells - 1) << "seed=" << seed;
        EXPECT_EQ(reachableCount(maze, MazeGenerator::startPosition()), countWalkable(maze))
            << "seed=" << seed;
    }
}

TEST(MazeGeneratorTest, ExitIsReachableForManySeedsAndLoopSettings) {
    for (unsigned seed = 0; seed < 150; ++seed) {
        for (double loops : {0.0, 0.05, 0.5, 1.0}) {
            MazeGenerator gen(seed);
            Maze maze = gen.generate(31, 15, loops);
            EXPECT_TRUE(isReachable(maze, MazeGenerator::startPosition(), exitOf(maze)))
                << "seed=" << seed << " loops=" << loops;
        }
    }
}

TEST(MazeGeneratorTest, DefaultLoopChanceProducesSolvableMaze) {
    MazeGenerator gen(11);
    Maze maze = gen.generate(21, 11);
    EXPECT_TRUE(isReachable(maze, MazeGenerator::startPosition(), exitOf(maze)));
}

TEST(MazeGeneratorTest, SameSeedGivesIdenticalMaze) {
    MazeGenerator a(42), b(42);
    EXPECT_TRUE(sameLayout(a.generate(31, 15), b.generate(31, 15)));
}

TEST(MazeGeneratorTest, DifferentSeedsGiveDifferentMazes) {
    MazeGenerator a(1), b(2);
    EXPECT_FALSE(sameLayout(a.generate(31, 15), b.generate(31, 15)));
}

TEST(MazeGeneratorTest, ConsecutiveCallsOnOneGeneratorGiveValidMazes) {
    MazeGenerator gen(9);
    Maze first = gen.generate(21, 11);
    Maze second = gen.generate(21, 11);
    EXPECT_TRUE(isReachable(first, MazeGenerator::startPosition(), exitOf(first)));
    EXPECT_TRUE(isReachable(second, MazeGenerator::startPosition(), exitOf(second)));
    EXPECT_FALSE(sameLayout(first, second));  // kolejny stan generatora losowego
}

TEST(MazeGeneratorTest, LoopChanceOpensAdditionalWalls) {
    MazeGenerator a(8), b(8);
    Maze perfect = a.generate(31, 15, 0.0);
    Maze looped = b.generate(31, 15, 1.0);
    EXPECT_GT(countWalkable(looped), countWalkable(perfect));
}

TEST(MazeGeneratorTest, ZeroLoopChanceNeverAddsPassages) {
    MazeGenerator a(8), b(8);
    EXPECT_TRUE(sameLayout(a.generate(31, 15, 0.0), b.generate(31, 15, 0.0)));
}

TEST(MazeGeneratorTest, LoopChanceBoundariesAreAccepted) {
    MazeGenerator gen(1);
    EXPECT_NO_THROW(gen.generate(11, 11, 0.0));
    EXPECT_NO_THROW(gen.generate(11, 11, 1.0));
}

TEST(MazeGeneratorTest, NegativeLoopChanceThrows) {
    MazeGenerator gen(1);
    EXPECT_THROW(gen.generate(11, 11, -0.01), std::invalid_argument);
    EXPECT_THROW(gen.generate(11, 11, -100.0), std::invalid_argument);
}

TEST(MazeGeneratorTest, LoopChanceAboveOneThrows) {
    MazeGenerator gen(1);
    EXPECT_THROW(gen.generate(11, 11, 1.01), std::invalid_argument);
    EXPECT_THROW(gen.generate(11, 11, 100.0), std::invalid_argument);
}

TEST(MazeGeneratorTest, NanOrInfiniteLoopChanceThrows) {
    MazeGenerator gen(1);
    EXPECT_THROW(gen.generate(11, 11, std::nan("")), std::invalid_argument);
    EXPECT_THROW(gen.generate(11, 11, std::numeric_limits<double>::infinity()),
                 std::invalid_argument);
}
