#pragma once

#include "raylib.h"

// Owns the two textures for the main menu while the window is open.
class MenuArt
{
public:
    MenuArt();
    ~MenuArt();

    MenuArt(const MenuArt&) = delete;
    MenuArt& operator=(const MenuArt&) = delete;

    bool ready() const;
    void drawCoast() const;
    void draw(int selectedIndex) const;

private:
    Texture2D coast{};
    Texture2D interfaceSheet{};
};
