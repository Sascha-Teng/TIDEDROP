#include "InputController.h"

#include "Game.h"
#include "raylib.h"

void InputController::resetMovement()
{
    moveDirection = 0;
    moveTimer = 0.0f;
}

void InputController::handleHorizontalMovement(
    Game& game, float deltaTime)
{
    const bool left = IsKeyDown(KEY_LEFT);
    const bool right = IsKeyDown(KEY_RIGHT);

    const int direction = static_cast<int>(right) - static_cast<int>(left);

    if (direction != moveDirection)
    {
        moveDirection = direction;

        if (direction != 0)
            game.tryMove(0, direction);

        moveTimer = DAS;
        return;
    }

    if (direction == 0)
        return;

    moveTimer -= deltaTime;

    while (moveTimer <= 0.0f)
    {
        game.tryMove(0, direction);
        moveTimer += ARR;
    }

}

void InputController::update(
    Game& game, float deltaTime, bool& paused)
{
    if (IsKeyPressed(KEY_R))
    {
        game = Game(game.getMode());
        paused = false;
        resetMovement();
        return;
    }

    if (IsKeyPressed(KEY_P) && !game.isGameOver())
    {
        paused = !paused;
        resetMovement();
        return;
    }

    if (paused || game.isGameOver())
    return;

    if (game.getMode() == GameMode::Cooperative)
        handleCooperativeInput(game);

    const bool softDrop = IsKeyDown(KEY_DOWN);

    game.update(deltaTime, softDrop);

    if (game.isWaitingForPiece() || game.isGameOver())
    {
        resetMovement();
        return;
    }

    handleHorizontalMovement(game, deltaTime);

    if (IsKeyPressed(KEY_UP))
        game.tryRotateClockwise();

    if (IsKeyPressed(KEY_Z))
        game.tryRotateCounterClockwise();

    if (IsKeyPressed(KEY_C) && game.tryHold())
    {
        resetMovement();
    }
    else if (IsKeyPressed(KEY_SPACE))
    {
        game.hardDrop();
    }
}

void InputController::handleCooperativeInput(Game& game)
{
    constexpr int KEYS[7] =
    {
        KEY_ONE,
        KEY_TWO,
        KEY_THREE,
        KEY_FOUR,
        KEY_FIVE,
        KEY_SIX,
        KEY_SEVEN
    };

    for (int i = 0; i < 7; i++)
    {
        if (IsKeyPressed(KEYS[i]))
        {
            game.enqueuePiece(static_cast<PieceType>(i));
        }
    }
}
