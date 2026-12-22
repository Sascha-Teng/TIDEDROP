cmake_minimum_required(VERSION 3.20)

project(TIDEDROP LANGUAGES CXX)

add_library(tidedrop_core STATIC
    src/Board.cpp
    src/Piece.cpp
    src/Game.cpp
    src/PieceGenerator.cpp
)

target_include_directories(tidedrop_core PUBLIC src)

target_compile_features(tidedrop_core PUBLIC cxx_std_17)

add_executable(tidedrop src/main.cpp)

target_link_libraries(tidedrop PRIVATE tidedrop_core)

add_executable(board_test tests/BoardTest.cpp)

target_link_libraries(board_test PRIVATE tidedrop_core)

enable_testing()

add_test(NAME BoardTest COMMAND board_test)

add_executable(piece_test tests/PieceTest.cpp)

target_link_libraries(piece_test PRIVATE tidedrop_core)

add_test(NAME PieceTest COMMAND piece_test)

add_executable(game_test tests/GameTest.cpp)

target_link_libraries(game_test PRIVATE tidedrop_core)

add_test(NAME GameTest COMMAND game_test)

add_executable(piece_generator_test tests/PieceGeneratorTest.cpp)

target_link_libraries(piece_generator_test PRIVATE tidedrop_core)

add_test(NAME PieceGeneratorTest COMMAND piece_generator_test)
