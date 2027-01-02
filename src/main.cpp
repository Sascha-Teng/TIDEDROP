#include <optional>
#include <ctime>
#include <filesystem>
#include <iostream>
#include <vector>

#include "raylib.h"
#include "Game.h"
#include "Renderer.h"
#include "InputController.h"
#include "AudioManager.h"
#include "RecordManager.h"

enum class Scene
{
    MainMenu,
    Playing,
    HowToPlay,
    Records
};

constexpr int MENU_COUNT = 5;

static void runGame()
{
    Scene scene = Scene::MainMenu;

    std::optional<Game> game;

    Renderer renderer;
    InputController input;
    AudioManager audio;

    const std::string recordPath = "records.txt";
    RecordManager recordManager(recordPath);

    const bool canSaveRecords =
        !std::filesystem::exists(recordPath) || recordManager.load();

    if (!canSaveRecords)
        std::cerr << "Failed to load records.\n";

    bool paused = false;
    bool running = true;

    int selectedIndex = 0;

    GameMode recordMode = GameMode::Classic;

    bool showTopRecords = true;

    std::vector<GameRecord> displayedRecords;

    auto refreshRecords = [&]()
    {
        if (showTopRecords)
            displayedRecords = recordManager.getTopRecords(recordMode);
        else
            displayedRecords = recordManager.getRecentRecords(recordMode);
    };

    while (running && !WindowShouldClose())
    {
        const float deltaTime = GetFrameTime();
        if (IsKeyPressed(KEY_M)) audio.toggleMute();

        switch (scene)
        {
            case Scene::MainMenu:
            {
                if (IsKeyPressed(KEY_DOWN))
                {
                    audio.play(Cue::Cursor);
                    selectedIndex = (selectedIndex + 1) % MENU_COUNT;
                }

                if (IsKeyPressed(KEY_UP))
                {
                    audio.play(Cue::Cursor);
                    selectedIndex = (selectedIndex - 1 + MENU_COUNT) % MENU_COUNT;
                }

                if (IsKeyPressed(KEY_ENTER))
                {
                    audio.play(Cue::Confirm);
                    switch (selectedIndex)
                    {
                        case 0:
                            game.emplace(GameMode::Classic);
                            scene = Scene::Playing;
                            break;

                        case 1:
                            game.emplace(GameMode::Cooperative);
                            scene = Scene::Playing;
                            break;

                        case 2:
                            scene = Scene::HowToPlay;
                            break;

                        case 3:
                            recordMode = GameMode::Classic;
                            showTopRecords = true;
                            refreshRecords();
                            scene = Scene::Records;
                            break;

                        case 4:
                            running = false;
                            break;
                    }
                }

                break;
            }

            case Scene::Playing:
            {
                if (IsKeyPressed(KEY_ESCAPE))
                {
                    game.reset();
                    audio.play(Cue::Pause);
                    scene = Scene::MainMenu;
                    paused = false;
                    input = InputController{};
                    break;
                }
                const bool wasGameOver = game->isGameOver();

                input.update(*game, deltaTime, paused, audio);

                if (!wasGameOver && game->isGameOver())
                {
                    audio.play(Cue::Over);
                    GameRecord record{};

                    record.mode = game->getMode();
                    record.score = game->getScore();
                    record.level = game->getLevel();
                    record.lines = game->getTotalLines();
                    record.timestamp = std::time(nullptr);

                    recordManager.addRecord(record);

                    if (canSaveRecords && !recordManager.save())
                        std::cerr << "Failed to save records.\n";
                }
                break;
            }
            case Scene::HowToPlay:
            {
                if (IsKeyPressed(KEY_ESCAPE))
                {
                    audio.play(Cue::Pause);
                    scene = Scene::MainMenu;
                }

                break;
            }

            case Scene::Records:
            {
                if (IsKeyPressed(KEY_ESCAPE))
                {
                    audio.play(Cue::Pause);
                    scene = Scene::MainMenu;
                    break;
                }

                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT))
                {
                    audio.play(Cue::Cursor);
                    recordMode = (recordMode == GameMode::Classic)
                        ? GameMode::Cooperative
                        : GameMode::Classic;

                    refreshRecords();
                }

                if (IsKeyPressed(KEY_TAB))
                {
                    audio.play(Cue::Cursor);
                    showTopRecords = !showTopRecords;
                    refreshRecords();
                }

                break;
            }
        }

        if (!running) break;

        audio.update(deltaTime, scene == Scene::Playing, paused,
                     game && game->isGameOver());

        switch (scene)
        {
            case Scene::MainMenu:
                renderer.drawMainMenu(selectedIndex);
                break;

            case Scene::Playing:
                renderer.draw(*game, paused);
                break;

            case Scene::HowToPlay:
                renderer.drawHowToPlay();
                break;

            case Scene::Records:
            renderer.drawRecords(
                displayedRecords,
                recordMode,
                showTopRecords
            );
            break;
        }
    }
}

int main()
{
    InitWindow(
        Renderer::SCREEN_WIDTH,
        Renderer::SCREEN_HEIGHT,
        "TIDEDROP"
    );

    SetExitKey(KEY_NULL);

    SetTargetFPS(60);

    // Release renderer textures before closing the graphics context.
    runGame();

    CloseWindow();

    return 0;
}