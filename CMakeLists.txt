cmake_minimum_required(VERSION 3.20)

project(TIDEDROP LANGUAGES CXX)

add_executable(tidedrop src/main.cpp)

target_compile_features(tidedrop PRIVATE cxx_std_17)

add_executable(board_test
    tests/BoardTest.cpp
    src/Board.cpp
)

target_include_directories(board_test PRIVATE src)

target_compile_features(board_test PRIVATE cxx_std_17)

enable_testing()

add_test(NAME BoardTest COMMAND board_test)

add_executable(piece_test
    tests/PieceTest.cpp
    src/Piece.cpp
)

target_include_directories(piece_test PRIVATE src)

target_compile_features(piece_test PRIVATE cxx_std_17)

add_test(NAME PieceTest COMMAND piece_test)

add_executable(game_test
    tests/GameTest.cpp
    src/Game.cpp
    src/Board.cpp
    src/Piece.cpp
)

target_include_directories(game_test PRIVATE src)

target_compile_features(game_test PRIVATE cxx_std_17)

add_test(NAME GameTest COMMAND game_test)
