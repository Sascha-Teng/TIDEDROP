#include "SecondaryArt.h"

#include <algorithm>
#include <string_view>

#include "Renderer.h"

namespace
{
    constexpr Color PAPER{255, 249, 230, 255};
    constexpr Color SKY{162, 219, 242, 255};
    constexpr Color MEDALS[] = {
        {255, 211, 83, 255}, {206, 240, 255, 255}, {255, 166, 101, 255}
    };

    // Each page leaves the right side of the existing coast visible.
    void drawPage(Texture2D sheet, float sourceY)
    {
        DrawRectangle(0, 0, Renderer::SCREEN_WIDTH, Renderer::SCREEN_HEIGHT,
                      {5, 19, 48, 65});
        DrawTextureRec(sheet, {0, sourceY, 920, 720}, {0, 0}, WHITE);
    }
}

SecondaryArt::SecondaryArt()
{
    const char* relative = "assets/secondary/pages.png";
    const std::string path = std::string(GetApplicationDirectory()) + relative;
    sheet = LoadTexture(FileExists(path.c_str()) ? path.c_str() : relative);
    if (ready())
        SetTextureFilter(sheet, TEXTURE_FILTER_POINT);
    else
        TraceLog(LOG_WARNING, "Page artwork unavailable. Using text pages.");
}

SecondaryArt::~SecondaryArt()
{
    if (sheet.id != 0) UnloadTexture(sheet);
}

bool SecondaryArt::ready() const
{
    return IsTextureValid(sheet) && sheet.width == 920 && sheet.height == 1744;
}

void SecondaryArt::drawGuide() const
{
    drawPage(sheet, 0);
}

void SecondaryArt::drawRecordsPanel(GameMode mode, bool showTop, bool empty) const
{
    drawPage(sheet, 720);

    // Mode and view switch independently. The first column follows the view.
    const float modeY = mode == GameMode::Classic ? 1440.0f : 1496.0f;
    const float viewY = showTop ? 1440.0f : 1496.0f;
    DrawTextureRec(sheet, {0, modeY, 352, 56}, {68, 135}, WHITE);
    DrawTextureRec(sheet, {360, viewY, 392, 56}, {448, 135}, WHITE);
    DrawTextureRec(sheet, {764, viewY, 80, 56}, {68, 194}, WHITE);

    if (empty)
        DrawTextureRec(sheet, {220, 1620, 480, 110}, {214, 364}, WHITE);
}

void SecondaryArt::drawDigits(const std::string& value, int cx, int cy,
                              int maxWidth, int scale, Color color) const
{
    constexpr std::string_view glyphs = "0123456789-:";
    if (value.empty()) return;

    // Fit even a 19-digit score without losing digits or crossing columns.
    const int units = static_cast<int>(value.size()) * 6 - 1;
    scale = std::min(scale, std::max(1, maxWidth / units));
    int x = cx - units * scale / 2;
    const int y = cy - 7 * scale / 2;
    for (char ch : value)
    {
        const auto index = glyphs.find(ch);
        if (index != std::string_view::npos)
        {
            const Rectangle source{133 + 18 * static_cast<float>(index), 1562, 15, 21};
            const Rectangle dest{static_cast<float>(x), static_cast<float>(y),
                                 5.0f * scale, 7.0f * scale};
            DrawTexturePro(sheet, source, dest, {0, 0}, 0, color);
        }
        x += 6 * scale;
    }
}

void SecondaryArt::drawRecord(int index, const GameRecord& record,
                              const std::string& date, bool showTop) const
{
    const int y = 264 + index * 34;
    if (index % 2 == 0)
        DrawRectangle(60, y - 16, 788, 32, {26, 56, 89, 255});

    const bool medal = showTop && index >= 0 && index < 3;
    if (medal)
    {
        DrawTextureRec(sheet, {40.0f * index, 1554, 40, 38},
                       {88, static_cast<float>(y - 19)}, WHITE);
    }
    else
        drawDigits(std::to_string(index + 1), 108, y, 70, 2, SKY);

    drawDigits(std::to_string(record.score), 282, y, 230, 3, medal ? MEDALS[index] : PAPER);
    drawDigits(std::to_string(record.level), 442, y, 86, 2, PAPER);
    drawDigits(std::to_string(record.lines), 555, y, 112, 2, PAPER);
    drawDigits(date, 734, y, 234, 2, SKY);
}
