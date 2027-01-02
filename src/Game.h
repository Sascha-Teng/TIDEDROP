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

enum class GameMode
{
    Classic,
    Cooperative
};

class Game
{

private:
    Board board;
    PieceGenerator generator;
    std::optional<Piece> currentPiece;

    float gravityTimer = 0.0f;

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

    long long score = 0;
    int totalLines = 0;

    static constexpr int LINES_PER_LEVEL = 10;

    static constexpr int LINE_SCORES[5] =
    {
        0, 100, 300, 500, 800
    };

    float getGravityInterval() const;

    static constexpr int MAX_SPEED_LEVEL = 15;

    static constexpr float GRAVITY_INTERVALS[MAX_SPEED_LEVEL] =
    {
        1.000f, 0.793f, 0.618f, 0.473f, 0.355f,
        0.262f, 0.190f, 0.135f, 0.094f, 0.064f,
        0.043f, 0.028f, 0.018f, 0.011f, 0.007f
    };

    GameMode mode = GameMode::Classic;

    static constexpr float WAIT_LIMIT = 1.45f;

    float waitTimer = 0.0f;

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

    // True if at least one piece locked during this time step.
    bool update(float deltaTime, bool softDrop = false);

    const std::deque<PieceType>& getNextQueue() const;

    bool tryHold();

    std::optional<PieceType> getHoldPiece() const;

    bool canHold() const;

    long long getScore() const;
    int getTotalLines() const;
    int getLevel() const;

    explicit Game(GameMode mode);

    GameMode getMode() const;

    // Empty until grounded. One means a full delay, zero means lock is due.
    std::optional<float> getLockFractionRemaining() const;
    int getLockResetsRemaining() const;

    bool isWaitingForPiece() const;

    float getWaitTimeRemaining() const;

    bool enqueuePiece(PieceType type);

    bool isPieceAvailable(PieceType type) const;

    bool isNextQueueFull() const;
};
