#pragma once

#include "Board.h"
#include "Piece.h"

struct DropResult
{
    int dropDistance;
    int clearedRows;
};

class Game
{

private:
    Board board;
    Piece currentPiece;

    bool tryApplyPiece(const Piece& candidate);

    static constexpr Cell JLSTZ_KICKS[4][2][5] =
    {
        {
            {{0, 0}, {0, -1}, {-1, -1}, {2, 0}, {2, -1}},
            {{0, 0}, {0, 1}, {-1, 1}, {2, 0}, {2, 1}}
        },

        {
            {{0, 0}, {0, 1}, {1, 1}, {-2, 0}, {-2, 1}},
            {{0, 0}, {0, 1}, {1, 1}, {-2, 0}, {-2, 1}}
        },

        {
            {{0, 0}, {0, 1}, {-1, 1}, {2, 0}, {2, 1}},
            {{0, 0}, {0, -1}, {-1, -1}, {2, 0}, {2, -1}}
        },

        {
            {{0, 0}, {0, -1}, {1, -1}, {-2, 0}, {-2, -1}},
            {{0, 0}, {0, -1}, {1, -1}, {-2, 0}, {-2, -1}}
        }
    };

    static constexpr Cell I_KICKS[4][2][5] =
    {
        {
            {{0, 0}, {0, -2}, {0, 1}, {1, -2}, {-2, 1}},
            {{0, 0}, {0, -1}, {0, 2}, {-2, -1}, {1, 2}}
        },

        {
            {{0, 0}, {0, -1}, {0, 2}, {-2, -1}, {1, 2}},
            {{0, 0}, {0, 2}, {0, -1}, {-1, 2}, {2, -1}}
        },

        {
            {{0, 0}, {0, 2}, {0, -1}, {-1, 2}, {2, -1}},
            {{0, 0}, {0, 1}, {0, -2}, {2, 1}, {-1, -2}}
        },

        {
            {{0, 0}, {0, 1}, {0, -2}, {2, 1}, {-1, -2}},
            {{0, 0}, {0, -2}, {0, 1}, {1, -2}, {-2, 1}}
        }
    };

    bool tryRotate(int direction);

    int lockCurrentPiece();

public:
    Game();
    explicit Game(const Board& initialBoard);

    bool canPlace(const Piece& piece) const;

    bool tryMove(int deltaRow, int deltaCol);

    const Piece& getCurrentPiece() const;
    const Board& getBoard() const;

    bool tryRotateClockwise();
    bool tryRotateCounterClockwise();

    Piece getGhostPiece() const;

    DropResult hardDrop();
};
