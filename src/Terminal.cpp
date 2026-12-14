#include "Terminal.hpp"
#include <cstdio>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>

struct Terminal::Impl { DWORD oldMode = 0; };

Terminal::Terminal() : impl_(new Impl) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleMode(h, &impl_->oldMode);
    SetConsoleMode(h, impl_->oldMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    std::printf("\033[?25l");
}

Terminal::~Terminal() {
    SetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), impl_->oldMode);
    std::printf("\033[?25h");
    delete impl_;
}

Key Terminal::readKey() const {
    int c = _getch();
    if (c == 0 || c == 224) {
        switch (_getch()) {
            case 72: return Key::Up;
            case 80: return Key::Down;
            case 75: return Key::Left;
            case 77: return Key::Right;
        }
        return Key::Unknown;
    }
    switch (c) {
        case 'w': case 'W': return Key::Up;
        case 's': case 'S': return Key::Down;
        case 'a': case 'A': return Key::Left;
        case 'd': case 'D': return Key::Right;
        case 'q': case 'Q': return Key::Quit;
    }
    return Key::Unknown;
}
#else
#include <termios.h>
#include <unistd.h>

struct Terminal::Impl { termios old{}; };

Terminal::Terminal() : impl_(new Impl) {
    tcgetattr(STDIN_FILENO, &impl_->old);
    termios raw = impl_->old;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    std::printf("\033[?25l");
    std::fflush(stdout);
}

Terminal::~Terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &impl_->old);
    std::printf("\033[?25h");
    std::fflush(stdout);
    delete impl_;
}

Key Terminal::readKey() const {
    char c;
    if (read(STDIN_FILENO, &c, 1) != 1) return Key::Quit;

    if (c == '\033') {
        char seq[2];
        if (read(STDIN_FILENO, &seq[0], 1) != 1) return Key::Quit;
        if (read(STDIN_FILENO, &seq[1], 1) != 1) return Key::Quit;
        if (seq[0] == '[') {
            switch (seq[1]) {
                case 'A': return Key::Up;
                case 'B': return Key::Down;
                case 'C': return Key::Right;
                case 'D': return Key::Left;
            }
        }
        return Key::Unknown;
    }

    switch (c) {
        case 'w': case 'W': return Key::Up;
        case 's': case 'S': return Key::Down;
        case 'a': case 'A': return Key::Left;
        case 'd': case 'D': return Key::Right;
        case 'q': case 'Q': return Key::Quit;
    }
    return Key::Unknown;
}
#endif

void Terminal::clear() const {
    std::printf("\033[2J\033[H");
}
