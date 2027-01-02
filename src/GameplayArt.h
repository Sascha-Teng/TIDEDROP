#pragma once

#include "raylib.h"

class Game;

class GameplayArt
{
public:
    GameplayArt();
    ~GameplayArt();
    GameplayArt(const GameplayArt&) = delete;
    GameplayArt& operator=(const GameplayArt&) = delete;

    void draw(const Game& game, bool paused) const;

private:
    Texture2D sheet{};
};
