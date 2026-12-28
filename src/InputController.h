#pragma once

class Game;

class InputController
{
private:
    static constexpr float DAS = 0.15f;
    static constexpr float ARR = 0.05f;

    int moveDirection = 0;
    float moveTimer = 0.0f;

    void resetMovement();

    void handleHorizontalMovement(Game& game, float deltaTime);

    void handleCooperativeInput(Game& game);

public:
    void update(Game& game, float deltaTime, bool& paused);
};