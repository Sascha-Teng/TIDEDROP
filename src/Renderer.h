#pragma once

class Game;

class Renderer
{
public:
    static constexpr int SCREEN_WIDTH = 1280;
    static constexpr int SCREEN_HEIGHT = 720;

    void draw(const Game& game, bool paused) const;

    void drawMainMenu(int selectedIndex) const;

    void drawHowToPlay() const;

    void drawRecords() const;
};