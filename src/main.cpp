#include <optional>
#include "raylib.h"
#include "Game.h"
#include "Renderer.h"
#include "InputController.h"

enum class Scene
{
    MainMenu,
    Playing,
    HowToPlay,
    Records
};

constexpr int MENU_COUNT = 5;

int main()
{
    InitWindow(
        Renderer::SCREEN_WIDTH,
        Renderer::SCREEN_HEIGHT,
        "TIDEDROP"
    );

    SetExitKey(KEY_NULL);

    SetTargetFPS(60);

    Scene scene = Scene::MainMenu;

    std::optional<Game> game;

    Renderer renderer;
    InputController input;

    bool paused = false;
    bool running = true;

    int selectedIndex = 0;

    while (running && !WindowShouldClose())
    {
        const float deltaTime = GetFrameTime();

        switch (scene)
        {
            case Scene::MainMenu:
            {
                if (IsKeyPressed(KEY_DOWN))
                {
                    selectedIndex = (selectedIndex + 1) % MENU_COUNT;
                }

                if (IsKeyPressed(KEY_UP))
                {
                    selectedIndex = (selectedIndex - 1 + MENU_COUNT) % MENU_COUNT;
                }

                if (IsKeyPressed(KEY_ENTER))
                {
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
                    scene = Scene::MainMenu;
                    paused = false;
                    input = InputController{};
                    break;
                }
                input.update(*game, deltaTime, paused);

                break;
            }
            case Scene::HowToPlay:
            case Scene::Records:
            {
                if (IsKeyPressed(KEY_ESCAPE))
                    scene = Scene::MainMenu;

                break;
            }
        }

        if (!running) break;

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
                renderer.drawRecords();
                break;
        }
    }

    CloseWindow();

    return 0;
}