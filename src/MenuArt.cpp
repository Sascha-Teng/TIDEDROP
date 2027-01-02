#include "MenuArt.h"

#include <cmath>
#include <string>

#include "Renderer.h"

namespace
{
    Texture2D loadMenuTexture(const char* name)
    {
        const std::string relative = std::string("assets/menu/") + name;
        const std::string path = std::string(GetApplicationDirectory()) + relative;
        Texture2D texture = LoadTexture(FileExists(path.c_str())
            ? path.c_str() : relative.c_str());

        if (IsTextureValid(texture))
            SetTextureFilter(texture, TEXTURE_FILTER_POINT);

        return texture;
    }
}

MenuArt::MenuArt()
    : coast(loadMenuTexture("coast.png")),
      interfaceSheet(loadMenuTexture("interface.png"))
{
    if (!ready())
        TraceLog(LOG_WARNING, "Menu artwork unavailable. Using the text menu.");
}

MenuArt::~MenuArt()
{
    if (coast.id != 0) UnloadTexture(coast);
    if (interfaceSheet.id != 0) UnloadTexture(interfaceSheet);
}

bool MenuArt::ready() const
{
    return IsTextureValid(coast) && IsTextureValid(interfaceSheet)
        && interfaceSheet.width == 896 && interfaceSheet.height == 624;
}

void MenuArt::drawCoast() const
{
    if (!IsTextureValid(coast)) return;
    const Rectangle source{0, 0, static_cast<float>(coast.width),
        static_cast<float>(coast.height)};
    constexpr Rectangle screen{0, 0, Renderer::SCREEN_WIDTH, Renderer::SCREEN_HEIGHT};
    DrawTexturePro(coast, source, screen, Vector2{0, 0}, 0, WHITE);
}

void MenuArt::draw(int selectedIndex) const
{
    drawCoast();
    // The logo and footer are shared. Each button has normal and selected cells.
    DrawTextureRec(interfaceSheet, {0, 0, 704, 208}, {32, 22}, WHITE);
    constexpr float buttonWidth = 448;
    constexpr float rowHeight = 72;
    constexpr float firstRow = 208;
    constexpr float firstY = 244;

    for (int i = 0; i < 5; ++i)
    {
        const float y = firstY + i * rowHeight;
        const bool selected = (i == selectedIndex);
        const Rectangle cell{selected ? buttonWidth : 0.0f,
            firstRow + i * rowHeight, buttonWidth, rowHeight};
        DrawTextureRec(interfaceSheet, cell, {160, y}, WHITE);

        if (selected)
        {
            const float offset = 2.0f * std::round(3.0f * std::sin(GetTime() * 4.0));
            DrawTextureRec(interfaceSheet, {720, 8, 36, 48},
                {112 + offset, y + 7}, WHITE);
        }
    }

    DrawTextureRec(interfaceSheet, {0, 568, 408, 52}, {180, 628}, WHITE);
}
