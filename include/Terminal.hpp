#pragma once

enum class Key { Up, Down, Left, Right, Quit, Unknown };

// RAII: wchodzi w tryb "raw" (bez Entera i echa) i przywraca terminal w destruktorze.
class Terminal {
public:
    Terminal();
    ~Terminal();
    Terminal(const Terminal&) = delete;
    Terminal& operator=(const Terminal&) = delete;

    Key readKey() const;
    void clear() const;

private:
    struct Impl;
    Impl* impl_;
};
