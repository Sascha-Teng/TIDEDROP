#include "InputController.h"

#include "AudioManager.h"
#include "Game.h"
#include "raylib.h"

namespace
{
    void playLock(AudioManager& audio, const Game& game,
                  int previousLines, int previousLevel, bool hardDrop)
    {
        const int cleared = game.getTotalLines() - previousLines;
        audio.play(hardDrop ? Cue::Drop : Cue::Lock);
        if (game.isGameOver()) return;
        if (cleared >= 4 || game.getLevel() > previousLevel)
            audio.play(Cue::Bonus);
        else if (cleared > 0)
            audio.play(Cue::Clear, 1.0f + 0.06f * (cleared - 1));
    }
}

void InputController::resetMovement()
{
    moveDirection = 0;
    moveTimer = 0.0f;
}

void InputController::handleHorizontalMovement(
    Game& game, float deltaTime, AudioManager& audio)
{
    const bool left = IsKeyDown(KEY_LEFT);
    const bool right = IsKeyDown(KEY_RIGHT);

    const int direction = static_cast<int>(right) - static_cast<int>(left);

    if (direction != moveDirection)
    {
        moveDirection = direction;

        if (direction != 0 && game.tryMove(0, direction))
            audio.play(Cue::Step);

        moveTimer = DAS;
        return;
    }

    if (direction == 0)
        return;

    moveTimer -= deltaTime;

    while (moveTimer <= 0.0f)
    {
        if (game.tryMove(0, direction)) audio.play(Cue::Step);
        moveTimer += ARR;
    }

}

void InputController::update(
    Game& game, float deltaTime, bool& paused, AudioManager& audio)
{
    if (IsKeyPressed(KEY_R))
    {
        audio.play(Cue::Confirm);
        game = Game(game.getMode());
        paused = false;
        resetMovement();
        return;
    }

    if (IsKeyPressed(KEY_P) && !game.isGameOver())
    {
        paused = !paused;
        audio.play(paused ? Cue::Pause : Cue::Confirm);
        resetMovement();
        return;
    }

    if (paused || game.isGameOver())
        return;

    if (game.getMode() == GameMode::Cooperative)
        handleCooperativeInput(game, audio);

    const bool softDrop = IsKeyDown(KEY_DOWN);

    const int lines = game.getTotalLines();
    const int level = game.getLevel();
    if (game.update(deltaTime, softDrop))
        playLock(audio, game, lines, level, false);

    if (game.isWaitingForPiece() || game.isGameOver())
    {
        resetMovement();
        return;
    }

    handleHorizontalMovement(game, deltaTime, audio);

    if (IsKeyPressed(KEY_UP) && game.tryRotateClockwise())
        audio.play(Cue::Rotate);

    if (IsKeyPressed(KEY_Z) && game.tryRotateCounterClockwise())
        audio.play(Cue::Rotate, 0.89f);

    if (IsKeyPressed(KEY_C) && game.tryHold())
    {
        audio.play(Cue::Hold);
        resetMovement();
    }
    else if (IsKeyPressed(KEY_SPACE))
    {
        const int beforeDrop = game.getTotalLines();
        const int beforeLevel = game.getLevel();
        game.hardDrop();
        playLock(audio, game, beforeDrop, beforeLevel, true);
    }
}

void InputController::handleCooperativeInput(Game& game, AudioManager& audio)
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
        if (IsKeyPressed(KEYS[i]) && game.enqueuePiece(static_cast<PieceType>(i)))
            audio.play(Cue::Select);
    }
}
