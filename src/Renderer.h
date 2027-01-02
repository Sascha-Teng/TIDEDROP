#pragma once

#include <vector>
#include "RecordManager.h"
#include "MenuArt.h"
#include "GameplayArt.h"
#include "SecondaryArt.h"

class Game;

class Renderer
{
public:
    static constexpr int SCREEN_WIDTH = 1280;
    static constexpr int SCREEN_HEIGHT = 720;

    void draw(const Game& game, bool paused) const;

    void drawMainMenu(int selectedIndex) const;

    void drawHowToPlay() const;

    void drawRecords(
        const std::vector<GameRecord>& records,
        GameMode mode,
        bool showTopRecords
    ) const;

private:
    MenuArt menuArt;
    GameplayArt gameplayArt;
    SecondaryArt secondaryArt;
};