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

int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "TIDEDROP");

    SetTargetFPS(60);

    Game game;

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_LEFT)) game.tryMove(0, -1);
        if (IsKeyPressed(KEY_RIGHT)) game.tryMove(0, 1);
        if (IsKeyPressed(KEY_DOWN)) game.tryMove(1, 0);
        if (IsKeyPressed(KEY_UP)) game.tryRotateClockwise();
        if (IsKeyPressed(KEY_Z)) game.tryRotateCounterClockwise();
        if (IsKeyPressed(KEY_SPACE)) game.hardDrop();

        BeginDrawing();

        ClearBackground(BACKGROUND_COLOR);

        game.update(GetFrameTime());

        drawBoard(game.getBoard());

        if (!game.isGameOver())
        {
            const Piece& current = game.getCurrentPiece();
            const Piece ghost = game.getGhostPiece();

            const Color color = getPieceColor(current.getType());

            drawPiece(ghost, Fade(color, 0.3f));
            drawPiece(current, color);
        }

        DrawFPS(10, 10);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
