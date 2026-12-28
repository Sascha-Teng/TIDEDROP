#include "raylib.h"
#include "Game.h"
#include "Renderer.h"
#include "InputController.h"

int main()
{
    InitWindow(
        Renderer::SCREEN_WIDTH,
        Renderer::SCREEN_HEIGHT,
        "TIDEDROP"
    );

    SetTargetFPS(60);

    Game game(GameMode::Cooperative);
    Renderer renderer;
    InputController input;

    bool paused = false;

    while (!WindowShouldClose())
    {
        const float deltaTime = GetFrameTime();

        input.update(game, deltaTime, paused);
        renderer.draw(game, paused);
    }

    CloseWindow();

    return 0;
}