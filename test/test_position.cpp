#include <gtest/gtest.h>

#include <climits>

#include "Position.hpp"
#include "TestPrinters.hpp"

TEST(PositionTest, DefaultIsOrigin) {
    Position p;
    EXPECT_EQ(p.x, 0);
    EXPECT_EQ(p.y, 0);
}

TEST(PositionTest, AggregateInitialization) {
    Position p{3, -7};
    EXPECT_EQ(p.x, 3);
    EXPECT_EQ(p.y, -7);
}

TEST(PositionTest, EqualityComparesBothCoordinates) {
    EXPECT_TRUE((Position{1, 2} == Position{1, 2}));
    EXPECT_FALSE((Position{1, 2} == Position{2, 1}));
    EXPECT_FALSE((Position{1, 2} == Position{1, 3}));
    EXPECT_FALSE((Position{1, 2} == Position{0, 2}));
}

TEST(PositionTest, InequalityIsNegationOfEquality) {
    EXPECT_FALSE((Position{4, 4} != Position{4, 4}));
    EXPECT_TRUE((Position{4, 4} != Position{4, 5}));
    EXPECT_TRUE((Position{4, 4} != Position{5, 4}));
}

TEST(PositionTest, AdditionAddsCoordinatesIndependently) {
    Position result = Position{1, 2} + Position{10, 20};
    EXPECT_EQ(result, (Position{11, 22}));
}

TEST(PositionTest, AdditionHandlesNegativeValues) {
    Position result = Position{1, 1} + Position{-3, -4};
    EXPECT_EQ(result, (Position{-2, -3}));
}

TEST(PositionTest, AdditionWithZeroIsIdentity) {
    Position p{5, -9};
    EXPECT_EQ(p + Position{}, p);
    EXPECT_EQ(Position{} + p, p);
}

TEST(PositionTest, AdditionIsCommutative) {
    Position a{2, 7}, b{-5, 3};
    EXPECT_EQ(a + b, b + a);
}

TEST(PositionTest, AdditionDoesNotModifyOperands) {
    Position a{1, 2}, b{3, 4};
    Position c = a + b;
    (void)c;
    EXPECT_EQ(a, (Position{1, 2}));
    EXPECT_EQ(b, (Position{3, 4}));
}

TEST(PositionTest, WorksNearIntLimitsWithoutOverflow) {
    Position p{INT_MAX - 1, INT_MIN + 1};
    EXPECT_EQ((p + Position{1, -1}), (Position{INT_MAX, INT_MIN}));
}
