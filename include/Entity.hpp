#pragma once
#include "Position.hpp"

// Bazowa klasa dla wszystkich obiektów na planszy (gracz, w przyszłości potwory, przedmioty).
class Entity {
public:
    Entity(Position pos, char glyph) : pos_(pos), glyph_(glyph) {}
    virtual ~Entity() = default;

    Position position() const { return pos_; }
    void setPosition(Position p) { pos_ = p; }
    char glyph() const { return glyph_; }

protected:
    Position pos_;
    char glyph_;
};
