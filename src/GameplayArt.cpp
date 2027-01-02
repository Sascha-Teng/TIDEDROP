#include "GameplayArt.h"

#include <algorithm>
#include <cmath>
#include <string>

#include "Game.h"
#include "Renderer.h"

namespace
{
constexpr Color INK{6, 21, 48, 255};
constexpr Color NAVY{16, 39, 71, 255};
constexpr Color SEA{28, 64, 98, 255};
constexpr Color SKY{162, 219, 242, 255};
constexpr Color MINT{99, 239, 208, 255};
constexpr Color PAPER{255, 249, 230, 255};
constexpr Color SUN{255, 211, 83, 255};
constexpr Color CORAL{255, 109, 91, 255};
constexpr Color TILES[] = {
    {53,222,228,255}, {255,207,70,255}, {191,133,255,255}, {71,223,162,255},
    {255,104,126,255}, {84,156,255,255}, {255,149,69,255}
};
constexpr int CELL = 30;
constexpr int TOP = 60;
constexpr int WIDTH = Board::WIDTH * CELL;
constexpr int HEIGHT = Board::HEIGHT * CELL;

struct Layout
{
    int boardX;
    int statsX;
    int statsWidth;
    int nextX;
    int nextHeight;
};
constexpr Layout CLASSIC{360, 52, 264, 704, 432};
constexpr Layout COOP{490, 242, 212, 824, 376};

// Rows in the HUD sheet, four labels per row. English text is the fallback.
enum Label
{
    Classic, Cooperative, Choose, Next, Score, Lines, Level, Hold,
    Move, Rotate, Soft, Hard, Pause, Restart, Menu, KeyC,
    Select, Full, Waiting, Finished, Paused, Over, Continue, PlayAgain,
    NumberKeys, PlayerTwo, ReturnMenu, LastAdjustment,
    ShortLines, ShortLevel, LockDue
};
constexpr const char* FALLBACK[] = {
    "1P CLASSIC", "1P CO-OP", "2P SELECT", "NEXT", "SCORE", "LINES", "LEVEL", "HOLD",
    "< >  MOVE", "UP / Z  ROTATE", "DOWN  SOFT DROP", "SPACE  HARD DROP",
    "P PAUSE", "R RESET", "ESC MENU", "C", "SELECT PIECE", "QUEUE FULL",
    "WAITING", "FINISHED", "PAUSED", "GAME OVER", "P TO RESUME",
    "R TO RESTART", "KEYS 1-7", "WAIT FOR P2", "ESC TO MENU", "LAST MOVE",
    "LINES", "LEVEL", "LOCKING"
};

void cutBox(int x, int y, int w, int h, Color color)
{
    DrawRectangle(x + 8, y, w - 16, h, color);
    DrawRectangle(x + 4, y + 4, 4, h - 8, color);
    DrawRectangle(x + w - 8, y + 4, 4, h - 8, color);
    DrawRectangle(x, y + 8, 4, h - 16, color);
    DrawRectangle(x + w - 4, y + 8, 4, h - 16, color);
}

void panel(int x, int y, int w, int h, Color edge)
{
    cutBox(x, y + 5, w, h, INK);
    cutBox(x, y, w, h, INK);
    cutBox(x + 3, y + 3, w - 6, h - 6, edge);
    cutBox(x + 5, y + 5, w - 10, h - 10, NAVY);
}

void centered(const char* text, int x, int y, int size, Color color)
{
    DrawText(text, x - MeasureText(text, size) / 2, y - size / 2, size, color);
}

struct Hud
{
    const Texture2D& sheet;
    const Game& game;
    const Layout& layout;

    void label(Label id, int cx, int cy, Color tint = WHITE) const
    {
        if (sheet.id == 0)
        {
            centered(FALLBACK[id], cx, cy, 16, tint);
            return;
        }
        DrawTextureRec(sheet, {240.0f * (id % 4), 40.0f * (id / 4), 240, 40},
            {cx - 120.0f, cy - 20.0f}, tint);
    }

    void number(long long value, int digits, int cx, int cy, int scale,
                int maxWidth, Color color) const
    {
        std::string str = std::to_string(value);
        if (static_cast<int>(str.size()) < digits)
            str.insert(0, digits - str.size(), '0');
        int count = static_cast<int>(str.size());
        scale = std::min(scale, maxWidth / (6 * count - 1));
        if (sheet.id == 0)
        {
            int size = scale * 7;
            while (size > 8 && MeasureText(str.c_str(), size) > maxWidth) --size;
            centered(str.c_str(), cx, cy, size, color);
            return;
        }

        int x = cx - (6 * count - 1) * scale / 2;
        for (char ch : str)
        {
            Rectangle src{36.0f * (ch - '0'), 328, 30, 42};
            Rectangle dest{static_cast<float>(x), static_cast<float>(cy - 7 * scale / 2),
                           5.0f * scale, 7.0f * scale};
            DrawTexturePro(sheet, src, dest, {0, 0}, 0, color);
            x += 6 * scale;
        }
    }

    void tile(int type, int x, int y, int size) const
    {
        if (sheet.id == 0)
        {
            DrawRectangle(x, y, size - 1, size - 1, TILES[type]);
            return;
        }
        const int row = size == 30 ? 0 : size == 24 ? 1 : size == 18 ? 2 : 3;
        const float s = static_cast<float>(size);
        DrawTextureRec(sheet, {32.0f * type, 378.0f + 32 * row, s, s},
            {static_cast<float>(x), static_cast<float>(y)}, WHITE);
    }

    void preview(PieceType type, int cx, int cy, int size) const
    {
        const auto cells = Piece(type, 0, 0).getCells();
        int bottom = 0, top = 4;
        for (const auto& cell : cells)
        {
            top = std::min(top, cell.row);
            bottom = std::max(bottom, cell.row);
        }
        const int x = cx - Piece::getSpawnWidth(type) * size / 2;
        const int y = cy - (bottom - top + 1) * size / 2;
        for (const auto& cell : cells)
            tile(static_cast<int>(type), x + cell.col * size, y + (cell.row - top) * size, size);
    }

    void stats(bool coop) const
    {
        const int x = layout.statsX, w = layout.statsWidth, cx = x + w / 2;
        panel(x, 46, w, 400, MINT);
        cutBox(x + 5, 51, w - 10, 52, MINT);
        DrawRectangle(x + 5, 90, w - 10, 13, MINT);
        label(coop ? Cooperative : Classic, cx, 76, INK);
        label(Score, cx, 132, SKY);
        number(game.getScore(), 6, cx, 177, 6, w - 24, PAPER);
        DrawRectangle(x + 18, 217, w - 36, 2, SEA);
        label(coop ? ShortLines : Lines, cx - w / 4 + 4, 242, SKY);
        label(coop ? ShortLevel : Level, cx + w / 4 - 4, 242, SKY);
        number(game.getTotalLines(), 3, cx - w / 4 + 4, 276, 4, w / 2 - 12, PAPER);
        number(game.getLevel(), 2, cx + w / 4 - 4, 276, 4, w / 2 - 12, SUN);

        int step = (w - 30) / 10;
        for (int i = 0; i < 10; ++i)
            DrawRectangle(cx - 5 * step + step * i + 1, 306, step - 3, 9,
                i < game.getTotalLines() % 10 ? MINT : SEA);

        DrawRectangle(x + 18, 333, w - 36, 2, SEA);
        label(Hold, cx - w / 4 + 5, 368, SKY);
        cutBox(cx - w / 4 - 11, 388, 32, 28, SKY);
        label(KeyC, cx - w / 4 + 6, 402, INK);
        const int hx = cx + w / 4 - 5;
        cutBox(hx - 47, 354, 94, 70, INK);
        if (const auto held = game.getHoldPiece()) preview(*held, hx, 389, 18);
        else DrawRectangle(hx - 8, 388, 16, 3, SEA);
        if (!game.canHold()) cutBox(hx - 47, 354, 94, 70, {6,21,48,155});

        panel(x, 466, w, 208, SKY);
        label(Move, cx, 504);
        label(Rotate, cx, 548);
        label(Soft, cx, 592);
        label(Hard, cx, 636);
    }

    void next() const
    {
        const int x = layout.nextX, cx = x + 82, h = layout.nextHeight;
        panel(x, 46, 164, h, SKY);
        label(Next, cx, 78, MINT);
        const int step = (h - 68) / 5;
        const auto& queue = game.getNextQueue();
        for (int i = 0; i < 5; ++i)
        {
            const int y = 100 + step / 2 + i * step;
            if (i == 0) cutBox(x + 12, y - step / 2, 140, step, INK);
            if (i < static_cast<int>(queue.size()))
                preview(queue[i], cx, y, i == 0 ? 24 : 18);
            else DrawRectangle(cx - 7, y - 1, 14, 3, SEA);
        }
    }

    void selection() const
    {
        panel(20, 46, 204, 628, SUN);
        cutBox(25, 51, 194, 52, SUN);
        DrawRectangle(25, 90, 194, 13, SUN);
        label(Choose, 122, 76, INK);
        const bool full = game.isNextQueueFull();

        for (int i = 0; i < 7; ++i)
        {
            const int y = 147 + i * 66;
            PieceType type = static_cast<PieceType>(i);
            cutBox(34, y - 29, 176, 58, INK);
            cutBox(45, y - 16, 32, 32, SKY);
            number(i + 1, 1, 61, y, 3, 30, NAVY);
            preview(type, 132, y, 16);
            if (!game.isPieceAvailable(type))
                cutBox(34, y - 29, 176, 58, {6,21,48,182});
            else if (!full && !game.isGameOver())
                DrawRectangle(190, y - 3, 6, 6, MINT);
        }
        DrawRectangle(40, 587, 164, 2, SEA);
        if (game.isGameOver()) label(Finished, 122, 629, SKY);
        else if (game.isWaitingForPiece())
        {
            label(Waiting, 122, 611, SUN);
            centered(TextFormat("%.2f s", game.getWaitTimeRemaining()), 122, 645, 25, PAPER);
        }
        else label(full ? Full : Select, 122, 628, full ? SUN : MINT);
    }

    void board() const
    {
        const int x = layout.boardX;
        const auto remaining = game.getLockFractionRemaining();
        const bool lastMove = remaining && game.getLockResetsRemaining() <= 1;
        const Color signal = lastMove || remaining.value_or(1) < 0.3f ? CORAL : SUN;
        panel(x - 14, TOP - 14, WIDTH + 28, HEIGHT + 28, remaining ? signal : PAPER);
        DrawRectangle(x - 2, TOP - 2, WIDTH + 4, HEIGHT + 4, SEA);

        for (int r = 0; r < Board::HEIGHT; ++r)
        {
            for (int c = 0; c < Board::WIDTH; ++c)
            {
                const int tx = x + c * CELL, ty = TOP + r * CELL;
                DrawRectangle(tx, ty, CELL - 1, CELL - 1, {13, 31, 61, 255});
                const int id = game.getBoard().getCell(r, c);
                if (id > 0) tile(id - 1, tx, ty, CELL);
            }
        }
        for (int r = 0; r <= Board::HEIGHT; r += 5)
        {
            DrawRectangle(x - 10, TOP + r * CELL - 2, 8, 4, MINT);
            DrawRectangle(x + WIDTH + 2, TOP + r * CELL - 2, 8, 4, MINT);
        }

        if (game.isGameOver() || game.isWaitingForPiece()) return;

        const auto& piece = game.getCurrentPiece();
        const int type = static_cast<int>(piece.getType());
        if (!remaining)
        {
            Color shade = TILES[type];
            for (const auto& cell : game.getGhostPiece().getCells())
            {
                const int tx = x + cell.col * CELL, ty = TOP + cell.row * CELL;
                DrawRectangle(tx, ty, 29, 29, Fade(shade, 0.17f));
                DrawRectangleLines(tx, ty, 29, 29, shade);
                for (int k = 5; k <= 45; k += 8)
                {
                    int lo = std::max(0, k - 24), hi = std::min(24, k);
                    DrawLine(tx + 2 + lo, ty + 2 + hi, tx + 2 + hi, ty + 2 + lo,
                        Fade(shade, 0.60f));
                }
            }
        }

        for (const auto& cell : piece.getCells())
        {
            const int tx = x + cell.col * CELL, ty = TOP + cell.row * CELL;
            tile(type, tx, ty, CELL);
            if (remaining)
            {
                DrawRectangleLines(tx, ty, 29, 29, PAPER);
                DrawRectangle(tx + 2, ty + 24, 25, 4, INK);
                DrawRectangle(tx + 2, ty + 24, static_cast<int>(25 * *remaining), 4, signal);
            }
        }
        if (remaining)
        {
            DrawRectangle(x, TOP + HEIGHT + 2, WIDTH, 6, INK);
            DrawRectangle(x, TOP + HEIGHT + 2, static_cast<int>(WIDTH * *remaining), 6, signal);
            if (lastMove)
            {
                cutBox(x + 70, 682, 160, 34, INK);
                label(game.getLockResetsRemaining() ? LastAdjustment : LockDue,
                    x + WIDTH / 2, 699, CORAL);
            }
        }
    }

    void overlay(bool paused) const
    {
        const int cx = layout.boardX + WIDTH / 2;
        if (game.isGameOver() || paused)
        {
            DrawRectangle(0, 0, Renderer::SCREEN_WIDTH, Renderer::SCREEN_HEIGHT, {5,15,36,150});
            const bool over = game.isGameOver();
            panel(cx - 135, 270, 270, 180, over ? SUN : MINT);
            label(over ? Over : Paused, cx, 316, over ? SUN : MINT);
            label(over ? PlayAgain : Continue, cx, 371, PAPER);
            label(ReturnMenu, cx, 411, SKY);
        }
        else if (game.isWaitingForPiece())
        {
            panel(cx - 123, 292, 246, 136, SUN);
            label(PlayerTwo, cx, 321, SUN);
            centered(TextFormat("%.2f s", game.getWaitTimeRemaining()), cx, 360, 30, PAPER);
            label(NumberKeys, cx, 398, SKY);
        }
    }
};
} // namespace

GameplayArt::GameplayArt()
{
    const char* relative = "assets/play/hud.png";
    const std::string path = std::string(GetApplicationDirectory()) + relative;
    sheet = LoadTexture(FileExists(path.c_str()) ? path.c_str() : relative);
    if (!IsTextureValid(sheet) || sheet.width != 960 || sheet.height != 520)
    {
        if (sheet.id != 0) UnloadTexture(sheet);
        sheet = {};
        TraceLog(LOG_WARNING, "Using fallback gameplay graphics.");
        return;
    }
    SetTextureFilter(sheet, TEXTURE_FILTER_POINT);
}

GameplayArt::~GameplayArt()
{
    if (sheet.id != 0) UnloadTexture(sheet);
}

void GameplayArt::draw(const Game& game, bool paused) const
{
    const bool coop = game.getMode() == GameMode::Cooperative;
    const Hud hud{sheet, game, coop ? COOP : CLASSIC};

    DrawRectangle(0, 0, Renderer::SCREEN_WIDTH, Renderer::SCREEN_HEIGHT, {5,22,55,70});
    hud.stats(coop);
    hud.board();
    hud.next();
    if (coop) hud.selection();

    cutBox(988, 8, 280, 44, NAVY);
    hud.label(Pause, 1033, 30);
    hud.label(Restart, 1117, 30);
    hud.label(Menu, 1209, 30);
    hud.overlay(paused);
}
