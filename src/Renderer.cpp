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

    constexpr int CELL_SIZE = 30;

    constexpr int BOARD_WIDTH = Board::WIDTH * CELL_SIZE;
    constexpr int BOARD_HEIGHT = Board::HEIGHT * CELL_SIZE;

    constexpr int BOARD_X = (SCREEN_WIDTH - BOARD_WIDTH) / 2;
    constexpr int BOARD_Y = (SCREEN_HEIGHT - BOARD_HEIGHT) / 2;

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

    void drawCell(int row, int col, Color color)
    {
        int x = BOARD_X + col * CELL_SIZE;
        int y = BOARD_Y + row * CELL_SIZE;
        DrawRectangle(x, y, CELL_SIZE - 1, CELL_SIZE - 1, color);
    }

    void drawBoard(const Board& board)
    {
        for (int row = 0; row < Board::HEIGHT; row++)
            for (int col = 0; col < Board::WIDTH; col++)
                drawCell(row, col, COLORS[board.getCell(row, col)]);
    }

    void drawPiece(const Piece& piece, Color color)
    {
        auto cells = piece.getCells();
        for (auto cell : cells)
            drawCell(cell.row, cell.col, color);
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

    void drawOverlay(const char* title, const char* hint)
    {
        DrawRectangle(
            0, 0,
            SCREEN_WIDTH, SCREEN_HEIGHT,
            Fade(BLACK, 0.55f)
        );

        constexpr int TITLE_SIZE = 60;
        constexpr int HINT_SIZE = 24;

        int titleWidth = MeasureText(title, TITLE_SIZE);
        int hintWidth = MeasureText(hint, HINT_SIZE);

        DrawText(
            title,
            (SCREEN_WIDTH - titleWidth) / 2,
            SCREEN_HEIGHT / 2 - 60,
            TITLE_SIZE,
            RAYWHITE
        );

        DrawText(
            hint,
            (SCREEN_WIDTH - hintWidth) / 2,
            SCREEN_HEIGHT / 2 + 25,
            HINT_SIZE,
            LIGHTGRAY
        );
    }

    void drawNextPanel(const Game& game)
    {
        constexpr int PANEL_WIDTH = 140;
        constexpr int PANEL_HEIGHT = 440;

        constexpr int PANEL_X = BOARD_X + BOARD_WIDTH + 40;
        constexpr int PANEL_Y = BOARD_Y;

        constexpr int PREVIEW_SIZE = 20;

        DrawRectangle(
            PANEL_X, PANEL_Y,
            PANEL_WIDTH, PANEL_HEIGHT,
            COLORS[0]
        );

        DrawText(
            "NEXT",
            PANEL_X + (PANEL_WIDTH - MeasureText("NEXT", 26)) / 2,
            PANEL_Y + 20,
            26,
            RAYWHITE
        );

        int centerY = PANEL_Y + 90;

        for (PieceType type : game.getNextQueue())
        {
            drawPreviewPiece(
                type,
                PANEL_X + PANEL_WIDTH / 2,
                centerY,
                PREVIEW_SIZE
            );

            centerY += 75;
        }
    }

    void drawHoldPanel(const Game& game)
    {
        constexpr int PANEL_WIDTH = 140;
        constexpr int PANEL_HEIGHT = 150;

        constexpr int PANEL_X = BOARD_X - PANEL_WIDTH - 40;
        constexpr int PANEL_Y = BOARD_Y;

        constexpr int PREVIEW_SIZE = 20;

        DrawRectangle(
            PANEL_X, PANEL_Y,
            PANEL_WIDTH, PANEL_HEIGHT,
            COLORS[0]
        );

        DrawText(
            "HOLD",
            PANEL_X + (PANEL_WIDTH - MeasureText("HOLD", 26)) / 2,
            PANEL_Y + 20,
            26,
            RAYWHITE
        );

        const auto held = game.getHoldPiece();

        if (held.has_value())
        {
            drawPreviewPiece(
                held.value(),
                PANEL_X + PANEL_WIDTH / 2,
                PANEL_Y + 90,
                PREVIEW_SIZE
            );
        }

        if (!game.canHold() && !game.isGameOver())
        {
            DrawRectangle(
                PANEL_X, PANEL_Y,
                PANEL_WIDTH, PANEL_HEIGHT,
                Fade(BLACK, 0.4f)
            );
        }
    }

    void drawStat(const char* label, const char* value,
                int centerX, int y)
    {
        constexpr int LABEL_SIZE = 18;
        int valueSize = 30;

        while (valueSize > 10 && MeasureText(value, valueSize) > 120)
            valueSize--;

        DrawText(
            label,
            centerX - MeasureText(label, LABEL_SIZE) / 2,
            y,
            LABEL_SIZE,
            Color{165, 195, 210, 255}
        );

        DrawText(
            value,
            centerX - MeasureText(value, valueSize) / 2,
            y + 26,
            valueSize,
            RAYWHITE
        );
    }

    void drawCooperativePanel(const Game& game)
    {
        constexpr int WIDTH = 230;
        constexpr int HEIGHT = BOARD_HEIGHT;

        constexpr int X = BOARD_X - 450;
        constexpr int Y = BOARD_Y;

        constexpr int CENTER_X = X + WIDTH / 2;

        constexpr int PREVIEW_SIZE = 18;
        constexpr int ROW_HEIGHT = 62;

        const Color secondary = {165, 195, 210, 255};
        const Color accent = {109, 211, 159, 255};
        const Color warning = {255, 214, 102, 255};

        DrawRectangle(X, Y, WIDTH, HEIGHT, COLORS[0]);

        DrawText(
            "PLAYER 2",
            CENTER_X - MeasureText("PLAYER 2", 26) / 2,
            Y + 20,
            26,
            RAYWHITE
        );

        DrawLine(
            X + 16, Y + 58,
            X + WIDTH - 16, Y + 58,
            Fade(RAYWHITE, 0.2f)
        );

        for (int i = 0; i < 7; i++)
        {
            const PieceType type = static_cast<PieceType>(i);

            const int centerY = Y + 94 + i * ROW_HEIGHT;

            const bool available = game.isPieceAvailable(type);

            DrawRectangle(
                X + 20,
                centerY - 17,
                34, 34,
                Fade(RAYWHITE, 0.12f)
            );

            const char* key = TextFormat("%d", i + 1);

            DrawText(
                key,
                X + 37 - MeasureText(key, 22) / 2,
                centerY - 11,
                22,
                RAYWHITE
            );

            drawPreviewPiece(
                type,
                X + 133,
                centerY,
                PREVIEW_SIZE
            );

            if (!available)
            {
                DrawRectangle(
                    X + 10,
                    centerY - 26,
                    WIDTH - 20,
                    52,
                    Fade(BLACK, 0.65f)
                );
            }
            else if (!game.isNextQueueFull() && !game.isGameOver())
            {
                DrawCircle(
                    X + WIDTH - 22,
                    centerY,
                    4,
                    accent
                );
            }
        }

        DrawLine(
            X + 16, Y + 505,
            X + WIDTH - 16, Y + 505,
            Fade(RAYWHITE, 0.2f)
        );

        if (game.isGameOver())
        {
            DrawText(
                "FINISHED",
                CENTER_X - MeasureText("FINISHED", 20) / 2,
                Y + 540,
                20,
                secondary
            );
        }
        else if (game.isWaitingForPiece())
        {
            DrawText(
                "WAITING",
                CENTER_X - MeasureText("WAITING", 20) / 2,
                Y + 519,
                20,
                warning
            );

            const char* timer = TextFormat(
                "%.2f s",
                game.getWaitTimeRemaining()
            );

            DrawText(
                timer,
                CENTER_X - MeasureText(timer, 28) / 2,
                Y + 548,
                28,
                RAYWHITE
            );
        }
        else if (game.isNextQueueFull())
        {
            DrawText(
                "QUEUE FULL",
                CENTER_X - MeasureText("QUEUE FULL", 20) / 2,
                Y + 540,
                20,
                warning
            );
        }
        else
        {
            DrawText(
                "SELECT PIECE",
                CENTER_X - MeasureText("SELECT PIECE", 20) / 2,
                Y + 540,
                20,
                accent
            );
        }
    }

    void drawStatsPanel(const Game& game)
    {
        constexpr int WIDTH = 140;
        constexpr int HEIGHT = 270;

        constexpr int X = BOARD_X - WIDTH - 40;
        constexpr int Y = BOARD_Y + 170;

        constexpr int CENTER_X = X + WIDTH / 2;

        DrawRectangle(X, Y, WIDTH, HEIGHT, COLORS[0]);

        drawStat(
            "SCORE",
            TextFormat("%lld", game.getScore()),
            CENTER_X,
            Y + 22
        );

        drawStat(
            "LEVEL",
            TextFormat("%d", game.getLevel()),
            CENTER_X,
            Y + 105
        );

        drawStat(
            "LINES",
            TextFormat("%d", game.getTotalLines()),
            CENTER_X,
            Y + 188
        );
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

    drawBoard(game.getBoard());
    drawHoldPanel(game);
    drawNextPanel(game);
    drawStatsPanel(game);

    if (game.getMode() == GameMode::Cooperative)
        drawCooperativePanel(game);

    if (!game.isGameOver() && !game.isWaitingForPiece())
    {
        const Piece& current = game.getCurrentPiece();
        const Piece ghost = game.getGhostPiece();

        const Color color = getPieceColor(current.getType());

        drawPiece(ghost, Fade(color, 0.3f));
        drawPiece(current, color);
    }

    if (game.isGameOver())
        drawOverlay("GAME OVER", "Press R to restart");
    else if (paused)
        drawOverlay("PAUSED", "Press P to resume");

    DrawFPS(10, 10);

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