cmake_minimum_required(VERSION 3.20)

project(TIDEDROP LANGUAGES C CXX)

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(raylib)

add_library(tidedrop_core STATIC
    src/Board.cpp
    src/Piece.cpp
    src/Game.cpp
    src/PieceGenerator.cpp
    src/RecordManager.cpp
)

target_include_directories(tidedrop_core PUBLIC src)

target_compile_features(tidedrop_core PUBLIC cxx_std_17)

add_executable(tidedrop
    src/main.cpp
    src/AudioManager.cpp
    src/MenuArt.cpp
    src/GameplayArt.cpp
    src/SecondaryArt.cpp
    src/Renderer.cpp
    src/InputController.cpp
)

target_link_libraries(tidedrop PRIVATE
    tidedrop_core
    raylib
)

# Keep the artwork next to the executable, even for asset-only rebuilds.
add_custom_target(tidedrop_assets
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:tidedrop>/assets/menu"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/menu/coast.png"
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/menu/interface.png"
        "$<TARGET_FILE_DIR:tidedrop>/assets/menu"
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:tidedrop>/assets/play"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/play/hud.png"
        "$<TARGET_FILE_DIR:tidedrop>/assets/play"
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:tidedrop>/assets/secondary"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/secondary/pages.png"
        "$<TARGET_FILE_DIR:tidedrop>/assets/secondary"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/audio"
        "$<TARGET_FILE_DIR:tidedrop>/assets/audio"
    VERBATIM
)
add_dependencies(tidedrop tidedrop_assets)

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

add_executable(game_timing_test tests/GameTimingTest.cpp)

target_link_libraries(game_timing_test PRIVATE tidedrop_core)

add_test(NAME GameTimingTest COMMAND game_timing_test)

add_executable(cooperative_mode_test
    tests/CooperativeModeTest.cpp
)

target_link_libraries(cooperative_mode_test PRIVATE
    tidedrop_core
)

add_test(
    NAME CooperativeModeTest
    COMMAND cooperative_mode_test
)

add_executable(record_manager_test
    tests/RecordManagerTest.cpp
)

target_link_libraries(record_manager_test PRIVATE
    tidedrop_core
)

add_test(
    NAME RecordManagerTest
    COMMAND record_manager_test
)
