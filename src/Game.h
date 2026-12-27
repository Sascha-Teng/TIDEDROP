#pragma once

#include <deque>
#include <optional>
#include "Board.h"
#include "Piece.h"
#include "PieceGenerator.h"

struct DropResult
{
    int dropDistance;
    int clearedRows;
};

class Game
{

private:
    Board board;
    PieceGenerator generator;
    Piece currentPiece;

    float gravityTimer = 0.0f;
    static constexpr float GRAVITY_INTERVAL = 1.0f;

    enum class ActionType
    {
        Move,
        Rotate,
        Fall
    };

    bool tryApplyPiece(const Piece& candidate, ActionType action);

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

    static Piece createSpawnPiece(PieceType type);

    bool gameOver = false;

    void spawnNextPiece();

    bool isGrounded() const;

    static constexpr float LOCK_DELAY = 0.5f;
    static constexpr int MAX_LOCK_RESETS = 15;

    float lockTimer = 0.0f;
    int lockResetCount = 0;

    int lockAndSpawn();

    int lowestRow = 0;

    static constexpr float SOFT_DROP_MULTIPLIER = 20.0f;

    static constexpr int PREVIEW_COUNT = 5;

    std::deque<PieceType> nextQueue;

    void fillNextQueue();

    std::optional<PieceType> holdPiece;
    bool holdUsed = false;

public:
    Game();
    Game(const Board& initialBoard, PieceType firstType);

    bool canPlace(const Piece& piece) const;

    bool tryMove(int deltaRow, int deltaCol);

    const Piece& getCurrentPiece() const;
    const Board& getBoard() const;

    bool tryRotateClockwise();
    bool tryRotateCounterClockwise();

    Piece getGhostPiece() const;

    DropResult hardDrop();

    bool isGameOver() const;

    void update(float deltaTime, bool softDrop = false);

    const std::deque<PieceType>& getNextQueue() const;

    bool tryHold();

    std::optional<PieceType> getHoldPiece() const;

    bool canHold() const;
};
