#include <algorithm>
#include "raylib.h"
#include "Board.h"
#include "Piece.h"
#include "Game.h"

constexpr int SCREEN_WIDTH = 1280;
constexpr int SCREEN_HEIGHT = 720;
constexpr int CELL_SIZE = 30;

constexpr int BOARD_WIDTH = Board::WIDTH * CELL_SIZE;
constexpr int BOARD_HEIGHT = Board::HEIGHT * CELL_SIZE;

constexpr int BOARD_X = (SCREEN_WIDTH - BOARD_WIDTH) / 2;
constexpr int BOARD_Y = (SCREEN_HEIGHT - BOARD_HEIGHT) / 2;

constexpr float DAS = 0.15f;
constexpr float ARR = 0.05f;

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

int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "TIDEDROP");

    SetTargetFPS(60);

    Game game;

    bool paused = false;

    int moveDirection = 0;
    float moveTimer = 0.0f;

    while (!WindowShouldClose())
    {
        const float deltaTime = GetFrameTime();

        const bool left = IsKeyDown(KEY_LEFT);
        const bool right = IsKeyDown(KEY_RIGHT);

        const int direction = static_cast<int>(right) - static_cast<int>(left);

        const bool softDrop = IsKeyDown(KEY_DOWN);

        if (IsKeyPressed(KEY_R))
        {
            game = Game();
            paused = false;
            moveDirection = 0;
            moveTimer = 0.0f;
        }
        else if (IsKeyPressed(KEY_P) && !game.isGameOver())
        {
            paused = !paused;
            moveDirection = 0;
            moveTimer = 0.0f;
        }
        else if (!paused && !game.isGameOver())
        {
            game.update(deltaTime, softDrop);

            if (direction != moveDirection)
            {
                moveDirection = direction;

                if (direction != 0)
                    game.tryMove(0, direction);

                moveTimer = DAS;
            }
            else if (direction != 0)
            {
                moveTimer -= deltaTime;

                while (moveTimer <= 0.0f)
                {
                    game.tryMove(0, direction);
                    moveTimer += ARR;
                }
            }

            if (IsKeyPressed(KEY_UP)) game.tryRotateClockwise();
            if (IsKeyPressed(KEY_Z)) game.tryRotateCounterClockwise();
            if (IsKeyPressed(KEY_C) && game.tryHold())
            {
                moveDirection = 0;
                moveTimer = 0.0f;
            }
            else if (IsKeyPressed(KEY_SPACE))
            {
                game.hardDrop();
            }
        }

        BeginDrawing();

        ClearBackground(BACKGROUND_COLOR);

        drawBoard(game.getBoard());
        drawHoldPanel(game);
        drawNextPanel(game);
        drawStatsPanel(game);

        if (!game.isGameOver())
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

    CloseWindow();

    return 0;
}
