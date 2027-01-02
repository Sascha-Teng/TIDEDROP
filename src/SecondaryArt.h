#pragma once

#include <string>
#include "raylib.h"
#include "RecordManager.h"

// The guide and records page share one texture for the lifetime of the window.
class SecondaryArt
{
public:
    SecondaryArt();
    ~SecondaryArt();
    SecondaryArt(const SecondaryArt&) = delete;
    SecondaryArt& operator=(const SecondaryArt&) = delete;

    bool ready() const;
    void drawGuide() const;
    void drawRecordsPanel(GameMode mode, bool showTop, bool empty) const;
    void drawRecord(int index, const GameRecord& record,
                    const std::string& date, bool showTop) const;

private:
    Texture2D sheet{};
    void drawDigits(const std::string& value, int cx, int cy, int maxWidth,
                    int scale, Color color) const;
};
