#include <ctime>
#include <string>
#include <algorithm>

#include "Renderer.h"
#include "raylib.h"
#include "Board.h"
#include "Piece.h"
#include "Game.h"

namespace
{
    constexpr int SCREEN_WIDTH = Renderer::SCREEN_WIDTH;
    constexpr int SCREEN_HEIGHT = Renderer::SCREEN_HEIGHT;

    constexpr Color BACKGROUND_COLOR = {214, 237, 240, 255};

    constexpr Color COLORS[8] =
    {
        { 43,  62,  82, 255},  // Empty 深海蓝
        { 72, 211, 218, 255},  // I 海水青
        {255, 214, 102, 255},  // O 阳光黄
        {190, 143, 235, 255},  // T 薰衣草紫
        {109, 211, 159, 255},  // S 薄荷绿
        {244, 112, 124, 255},  // Z 珊瑚红
        {100, 156, 245, 255},  // J 矢车菊蓝
        {255, 161,  89, 255}   // L 日落橙
    };

    Color getPieceColor(PieceType type)
    {
        return COLORS[static_cast<int>(type) + 1];
    }

    void drawPreviewPiece(PieceType type, int centerX,
                        int centerY, int size)
    {
        const Piece piece(type, 0, 0);
        const auto cells = piece.getCells();
        const Color color = getPieceColor(type);

        int minRow = cells[0].row;
        int maxRow = cells[0].row;
        int minCol = cells[0].col;
        int maxCol = cells[0].col;

        for (const Cell& cell : cells)
        {
            minRow = std::min(minRow, cell.row);
            maxRow = std::max(maxRow, cell.row);
            minCol = std::min(minCol, cell.col);
            maxCol = std::max(maxCol, cell.col);
        }

        const int width = (maxCol - minCol + 1) * size;
        const int height = (maxRow - minRow + 1) * size;

        const int startX = centerX - width / 2;
        const int startY = centerY - height / 2;

        for (const Cell& cell : cells)
        {
            int x = startX + (cell.col - minCol) * size;
            int y = startY + (cell.row - minRow) * size;

            DrawRectangle(x, y, size - 1, size - 1, color);
        }
    }

    void drawCenteredText(
        const char* text,
        int centerX,
        int y,
        int fontSize,
        Color color)
    {
        const int width = MeasureText(text, fontSize);

        DrawText(
            text,
            centerX - width / 2,
            y,
            fontSize,
            color
        );
    }

    void drawKeyHint(
        const char* key,
        const char* description,
        int x,
        int y)
    {
        DrawRectangle(
            x, y, 150, 36,
            Fade(RAYWHITE, 0.12f)
        );

        drawCenteredText(
            key,
            x + 75,
            y + 8,
            20,
            COLORS[1]
        );

        DrawText(
            description,
            x + 175,
            y + 8,
            20,
            RAYWHITE
        );
    }

    std::string formatTimestamp(std::time_t timestamp)
    {
        const std::tm* timeInfo = std::localtime(&timestamp);

        if (timeInfo == nullptr)
            return "--";

        char buffer[32];

        if (std::strftime(
            buffer,
            sizeof(buffer),
            "%Y-%m-%d %H:%M",
            timeInfo
        ) == 0)
            return "--";

        return buffer;
    }
} // namespace

void Renderer::draw(const Game& game, bool paused) const
{
    BeginDrawing();

    ClearBackground(BACKGROUND_COLOR);

    menuArt.drawCoast();
    gameplayArt.draw(game, paused);

    EndDrawing();
}

void Renderer::drawMainMenu(int selectedIndex) const
{
    constexpr int CENTER_X = SCREEN_WIDTH / 2;

    constexpr int BUTTON_WIDTH = 340;
    constexpr int BUTTON_HEIGHT = 54;
    constexpr int BUTTON_GAP = 14;
    constexpr int START_Y = 240;

    constexpr const char* OPTIONS[] =
    {
        "CLASSIC",
        "COOPERATIVE",
        "HOW TO PLAY",
        "RECORDS",
        "EXIT"
    };

    BeginDrawing();

    ClearBackground(BACKGROUND_COLOR);

    if (menuArt.ready())
    {
        menuArt.draw(selectedIndex);
        EndDrawing();
        return;
    }

    drawCenteredText(
        "TIDEDROP",
        CENTER_X, 72, 88, COLORS[0]
    );

    drawCenteredText(
        "A LITTLE GAME BY THE SEA",
        CENTER_X, 172, 20,
        Color{80, 135, 150, 255}
    );

    for (int i = 0; i < 5; i++)
    {
        const bool selected = (i == selectedIndex);

        const int x = CENTER_X - BUTTON_WIDTH / 2;
        const int y = START_Y +
            i * (BUTTON_HEIGHT + BUTTON_GAP);

        const Color buttonColor = selected
            ? COLORS[0]
            : Fade(RAYWHITE, 0.65f);

        const Color textColor = selected
            ? RAYWHITE
            : COLORS[0];

        DrawRectangle(
            x, y,
            BUTTON_WIDTH, BUTTON_HEIGHT,
            buttonColor
        );

        if (selected)
        {
            DrawRectangle(
                x, y,
                6, BUTTON_HEIGHT,
                COLORS[1]
            );

            DrawText(
                ">",
                x + 20, y + 14,
                26, COLORS[1]
            );
        }

        drawCenteredText(
            OPTIONS[i],
            CENTER_X,
            y + 14,
            26,
            textColor
        );
    }

    drawCenteredText(
        "UP / DOWN     SELECT        ENTER     CONFIRM",
        CENTER_X, 640, 18,
        Color{80, 135, 150, 255}
    );

    EndDrawing();
}

void Renderer::drawHowToPlay() const
{
    constexpr int LEFT_X = 120;
    constexpr int RIGHT_X = 660;
    constexpr int PANEL_Y = 145;

    constexpr int PANEL_WIDTH = 500;
    constexpr int PANEL_HEIGHT = 450;

    constexpr Color SECONDARY = {165, 195, 210, 255};

    BeginDrawing();

    ClearBackground(BACKGROUND_COLOR);

    if (secondaryArt.ready())
    {
        menuArt.drawCoast();
        secondaryArt.drawGuide();
        EndDrawing();
        return;
    }

    drawCenteredText(
        "HOW TO PLAY",
        SCREEN_WIDTH / 2,
        48, 56, COLORS[0]
    );

    // Player 1
    DrawRectangle(
        LEFT_X, PANEL_Y,
        PANEL_WIDTH, PANEL_HEIGHT,
        COLORS[0]
    );

    drawCenteredText(
        "PLAYER 1",
        LEFT_X + PANEL_WIDTH / 2,
        PANEL_Y + 22,
        30, RAYWHITE
    );

    constexpr int KEY_X = LEFT_X + 30;
    constexpr int KEY_Y = PANEL_Y + 75;
    constexpr int GAP = 44;

    drawKeyHint("LEFT / RIGHT", "Move",
                KEY_X, KEY_Y);

    drawKeyHint("DOWN", "Soft drop",
                KEY_X, KEY_Y + GAP);

    drawKeyHint("UP", "Rotate clockwise",
                KEY_X, KEY_Y + GAP * 2);

    drawKeyHint("Z", "Rotate CCW",
                KEY_X, KEY_Y + GAP * 3);

    drawKeyHint("SPACE", "Hard drop",
                KEY_X, KEY_Y + GAP * 4);

    drawKeyHint("C", "Hold piece",
                KEY_X, KEY_Y + GAP * 5);

    drawKeyHint("P", "Pause / Resume",
                KEY_X, KEY_Y + GAP * 6);

    drawKeyHint("R", "Restart",
                KEY_X, KEY_Y + GAP * 7);

    // Player 2
    DrawRectangle(
        RIGHT_X, PANEL_Y,
        PANEL_WIDTH, PANEL_HEIGHT,
        COLORS[0]
    );

    constexpr int RIGHT_CENTER = RIGHT_X + PANEL_WIDTH / 2;

    drawCenteredText(
        "PLAYER 2",
        RIGHT_CENTER,
        PANEL_Y + 22,
        30, RAYWHITE
    );

    drawCenteredText(
        "COOPERATIVE MODE",
        RIGHT_CENTER,
        PANEL_Y + 68,
        20, COLORS[4]
    );

    for (int i = 0; i < 7; i++)
    {
        const int x = RIGHT_CENTER + (i - 3) * 64;

        drawPreviewPiece(
            static_cast<PieceType>(i),
            x,
            PANEL_Y + 138,
            13
        );

        drawCenteredText(
            TextFormat("%d", i + 1),
            x,
            PANEL_Y + 170,
            20, RAYWHITE
        );
    }

    DrawLine(
        RIGHT_X + 30, PANEL_Y + 210,
        RIGHT_X + PANEL_WIDTH - 30, PANEL_Y + 210,
        Fade(RAYWHITE, 0.2f)
    );

    drawCenteredText(
        "Press 1-7 to select a piece.",
        RIGHT_CENTER, PANEL_Y + 235,
        20, RAYWHITE
    );

    drawCenteredText(
        "Each piece is available once per bag.",
        RIGHT_CENTER, PANEL_Y + 275,
        18, SECONDARY
    );

    drawCenteredText(
        "Queue up to 5 pieces.",
        RIGHT_CENTER, PANEL_Y + 310,
        18, SECONDARY
    );

    drawCenteredText(
        "Empty queue? A random piece",
        RIGHT_CENTER, PANEL_Y + 355,
        18, SECONDARY
    );

    drawCenteredText(
        "will appear after 1.45 seconds.",
        RIGHT_CENTER, PANEL_Y + 382,
        18, SECONDARY
    );

    // Footer
    drawCenteredText(
        "ESC     RETURN TO MENU",
        SCREEN_WIDTH / 2,
        650, 22, COLORS[0]
    );

    EndDrawing();
}

void Renderer::drawRecords(
    const std::vector<GameRecord>& records,
    GameMode mode,
    bool showTopRecords
) const
{
    constexpr int CENTER_X = SCREEN_WIDTH / 2;

    constexpr int PANEL_X = 150;
    constexpr int PANEL_Y = 175;
    constexpr int PANEL_WIDTH = 980;
    constexpr int PANEL_HEIGHT = 450;

    constexpr int RANK_X = 220;
    constexpr int SCORE_X = 420;
    constexpr int LEVEL_X = 625;
    constexpr int LINES_X = 760;
    constexpr int DATE_X = 970;

    constexpr int ROW_HEIGHT = 38;

    constexpr Color GOLD_COLOR = {255, 214, 102, 255};
    constexpr Color SILVER_COLOR = {205, 220, 235, 255};
    constexpr Color BRONZE_COLOR = {224, 157, 107, 255};
    constexpr Color SECONDARY = {165, 195, 210, 255};

    BeginDrawing();

    ClearBackground(BACKGROUND_COLOR);

    if (secondaryArt.ready())
    {
        menuArt.drawCoast();
        secondaryArt.drawRecordsPanel(mode, showTopRecords, records.empty());
        for (std::size_t i = 0; i < records.size() && i < 10; ++i)
        {
            const auto& record = records[i];
            secondaryArt.drawRecord(static_cast<int>(i), record,
                                    formatTimestamp(record.timestamp), showTopRecords);
        }
        EndDrawing();
        return;
    }

    // 页面标题
    drawCenteredText(
        "RECORDS",
        CENTER_X,
        35, 54, COLORS[0]
    );

    // 游戏模式
    const char* modeText =
        mode == GameMode::Classic
        ? "<  CLASSIC  >"
        : "<  COOPERATIVE  >";

    drawCenteredText(
        modeText,
        CENTER_X - 190,
        115, 26, COLORS[0]
    );

    // 排行榜类型
    drawCenteredText(
        showTopRecords ? "TOP 10" : "RECENT",
        CENTER_X + 190,
        115, 26, COLORS[0]
    );

    // 数据面板
    DrawRectangle(
        PANEL_X, PANEL_Y,
        PANEL_WIDTH, PANEL_HEIGHT,
        COLORS[0]
    );

    // 表头
    constexpr int HEADER_Y = PANEL_Y + 18;

    drawCenteredText(
        showTopRecords ? "RANK" : "NO.",
        RANK_X, HEADER_Y, 20, COLORS[1]
    );

    drawCenteredText(
        "SCORE",
        SCORE_X, HEADER_Y, 20, COLORS[1]
    );

    drawCenteredText(
        "LEVEL",
        LEVEL_X, HEADER_Y, 20, COLORS[1]
    );

    drawCenteredText(
        "LINES",
        LINES_X, HEADER_Y, 20, COLORS[1]
    );

    drawCenteredText(
        "DATE",
        DATE_X, HEADER_Y, 20, COLORS[1]
    );

    DrawLine(
        PANEL_X + 20,
        PANEL_Y + 52,
        PANEL_X + PANEL_WIDTH - 20,
        PANEL_Y + 52,
        Fade(RAYWHITE, 0.25f)
    );

    // 暂无战绩
    if (records.empty())
    {
        drawCenteredText(
            "No records yet",
            CENTER_X,
            PANEL_Y + 195,
            28, RAYWHITE
        );

        drawCenteredText(
            "Complete a game to set your first record.",
            CENTER_X,
            PANEL_Y + 245,
            18, SECONDARY
        );
    }

    // 绘制战绩
    for (std::size_t i = 0; i < records.size() && i < 10; ++i)
    {
        const GameRecord& record = records[i];

        const int y = PANEL_Y + 65
            + static_cast<int>(i) * ROW_HEIGHT;

        // 交替行背景
        if (i % 2 == 0)
        {
            DrawRectangle(
                PANEL_X + 15,
                y - 5,
                PANEL_WIDTH - 30,
                34,
                Fade(RAYWHITE, 0.05f)
            );
        }

        Color rankColor = RAYWHITE;

        // 排行榜前三名
        if (showTopRecords)
        {
            if (i == 0)
                rankColor = GOLD_COLOR;
            else if (i == 1)
                rankColor = SILVER_COLOR;
            else if (i == 2)
                rankColor = BRONZE_COLOR;
        }

        drawCenteredText(
            TextFormat("%d", static_cast<int>(i) + 1),
            RANK_X, y, 22, rankColor
        );

        drawCenteredText(
            TextFormat("%lld", record.score),
            SCORE_X, y, 22, rankColor
        );

        drawCenteredText(
            TextFormat("%d", record.level),
            LEVEL_X, y, 22, RAYWHITE
        );

        drawCenteredText(
            TextFormat("%d", record.lines),
            LINES_X, y, 22, RAYWHITE
        );

        const std::string date =
            formatTimestamp(record.timestamp);

        drawCenteredText(
            date.c_str(),
            DATE_X, y + 2, 18, SECONDARY
        );
    }

    // 底部操作提示
    drawCenteredText(
        "LEFT / RIGHT     MODE        TAB     VIEW        ESC     BACK",
        CENTER_X,
        660, 18, COLORS[0]
    );

    EndDrawing();
}