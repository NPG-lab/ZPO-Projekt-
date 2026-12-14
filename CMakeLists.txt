cmake_minimum_required(VERSION 3.20)
project(roguelike LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

function(rl_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra)
    endif()
endfunction()

# --- Warstwa domenowa (bez zależności od terminala) ---------------------------
add_library(roguelike_core STATIC
    src/Maze.cpp
    src/MazeGenerator.cpp
    src/Player.cpp
)
target_include_directories(roguelike_core PUBLIC include)
rl_enable_warnings(roguelike_core)

# --- Gra ----------------------------------------------------------------------
add_executable(roguelike
    app/main.cpp
    src/Game.cpp
    src/Renderer.cpp
    src/Terminal.cpp
)
target_link_libraries(roguelike PRIVATE roguelike_core)
rl_enable_warnings(roguelike)

# --- Testy jednostkowe (GoogleTest) ------------------------------------------
include(CTest)  # definiuje opcję BUILD_TESTING (domyślnie ON)

if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
        URL_HASH SHA256=7b42b4d6ed48810c5362c265a17faebe90dc2373c885e5216439d37927f02926
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)  # wymagane dla MSVC
    FetchContent_MakeAvailable(googletest)

    add_executable(roguelike_tests
        test/test_position.cpp
        test/test_entity.cpp
        test/test_maze.cpp
        test/test_maze_generator.cpp
        test/test_player.cpp
    )
    target_link_libraries(roguelike_tests PRIVATE roguelike_core GTest::gtest_main)
    rl_enable_warnings(roguelike_tests)

    include(GoogleTest)
    gtest_discover_tests(roguelike_tests)
endif()
