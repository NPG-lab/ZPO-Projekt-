#include <gtest/gtest.h>

#include <memory>
#include <type_traits>

#include "Entity.hpp"
#include "TestPrinters.hpp"
#include "Player.hpp"

TEST(EntityTest, StoresInitialPositionAndGlyph) {
    Entity e({3, 4}, 'x');
    EXPECT_EQ(e.position(), (Position{3, 4}));
    EXPECT_EQ(e.glyph(), 'x');
}

TEST(EntityTest, SetPositionOverwritesPosition) {
    Entity e({0, 0}, 'x');
    e.setPosition({7, 9});
    EXPECT_EQ(e.position(), (Position{7, 9}));
}

TEST(EntityTest, SetPositionDoesNotChangeGlyph) {
    Entity e({0, 0}, 'g');
    e.setPosition({1, 1});
    EXPECT_EQ(e.glyph(), 'g');
}

TEST(EntityTest, SetPositionAcceptsAnyCoordinatesWithoutValidation) {
    // Encja nie zna planszy, więc nie waliduje współrzędnych.
    Entity e({0, 0}, 'x');
    e.setPosition({-5, 1000});
    EXPECT_EQ(e.position(), (Position{-5, 1000}));
}

TEST(EntityTest, HasVirtualDestructor) {
    EXPECT_TRUE(std::has_virtual_destructor<Entity>::value);
}

TEST(EntityTest, DerivedClassCanBeUsedThroughBasePointer) {
    std::unique_ptr<Entity> e = std::make_unique<Player>(Position{2, 3});
    EXPECT_EQ(e->position(), (Position{2, 3}));
    EXPECT_EQ(e->glyph(), '@');
    e->setPosition({4, 5});
    EXPECT_EQ(e->position(), (Position{4, 5}));
}
