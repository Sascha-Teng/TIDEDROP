#include <algorithm>
#include "Game.h"

Game::Game()
    : Game(GameMode::Classic)
{
}

Game::Game(GameMode mode)
    : mode(mode)
{
    if (mode == GameMode::Classic)
    {
        currentPiece = createSpawnPiece(generator.next());

        fillNextQueue();

        gameOver = !canPlace(*currentPiece);
    }
}

Game::Game(const Board& initialBoard, PieceType firstType)
    : board(initialBoard), generator(), currentPiece(createSpawnPiece(firstType))
{
    fillNextQueue();
    gameOver = !canPlace(*currentPiece);
}

bool Game::canPlace(const Piece& piece) const
{
    auto cells = piece.getCells();
    for (int i = 0; i < 4; i++)
        if (!board.isEmpty(cells[i].row, cells[i].col))
            return false;
    return true;
}

bool Game::tryApplyPiece(const Piece& candidate, ActionType action)
{
    if (!canPlace(candidate))
        return false;

    const bool wasGrounded = isGrounded();

    currentPiece = candidate;

    int currentRow = currentPiece->getRow();

    if (currentRow > lowestRow)
    {
        lowestRow = currentRow;
        lockResetCount = 0;
        lockTimer = 0.0f;
    }
    else if (wasGrounded && action != ActionType::Fall &&
            lockResetCount < MAX_LOCK_RESETS)
    {
        lockTimer = 0.0f;
        lockResetCount++;
    }

    return true;
}

bool Game::tryMove(int deltaRow, int deltaCol)
{
    if (gameOver || !currentPiece.has_value())
        return false;

    if (!(deltaRow == 0 && deltaCol == -1 ||
        deltaRow == 0 && deltaCol == 1 ||
        deltaRow == 1 && deltaCol == 0))
        return false;
    Piece candidate = *currentPiece;
    candidate.move(deltaRow, deltaCol);

    ActionType action = deltaRow == 1
        ? ActionType::Fall
        : ActionType::Move;

    return tryApplyPiece(candidate, action);
}

const Piece& Game::getCurrentPiece() const
{
    return currentPiece.value();
}

const Board& Game::getBoard() const
{
    return board;
}

bool Game::tryRotateClockwise()
{
    return tryRotate(0);
}

bool Game::tryRotateCounterClockwise()
{
    return tryRotate(1);
}

bool Game::tryRotate(int direction)
{
    if (gameOver || !currentPiece.has_value())
        return false;

    if (direction != 0 && direction != 1)
        return false;

    PieceType pieceType = currentPiece->getType();
    int rotation = currentPiece->getRotation();

    Piece candidate = *currentPiece;
    if (direction == 0) candidate.rotateClockwise();
    else candidate.rotateCounterClockwise();

    const auto& kicks = (pieceType == PieceType::I)
        ? I_KICKS[rotation][direction]
        : JLSTZ_KICKS[rotation][direction];

    if (pieceType == PieceType::O)
        return tryApplyPiece(candidate, ActionType::Rotate);

    for (const Cell& kick : kicks)
    {
        Piece adjusted = candidate;
        adjusted.move(kick.row, kick.col);

        if (tryApplyPiece(adjusted, ActionType::Rotate))
            return true;
    }

    return false;
}

Piece Game::getGhostPiece() const
{
    Piece candidate = getCurrentPiece();
    Piece adjusted = candidate;

    adjusted.move(1, 0);

    while (canPlace(adjusted))
    {
        candidate = adjusted;
        adjusted.move(1, 0);
    }
    return candidate;
}

int Game::lockCurrentPiece()
{
    int value = static_cast<int>(currentPiece->getType()) + 1;
    auto cells = currentPiece->getCells();
    for (const Cell& cell : cells)
        board.setCell(cell.row, cell.col, value);
    return board.clearFullRows();
}

DropResult Game::hardDrop()
{
    if (gameOver || !currentPiece.has_value())
        return {0, 0};

    Piece ghost = getGhostPiece();
    int distance = ghost.getRow() - currentPiece->getRow();

    score += 2LL * distance;

    currentPiece = ghost;

    int clearRows = lockAndSpawn();

    return {distance, clearRows};
}

Piece Game::createSpawnPiece(PieceType type)
{
    int spawnWidth = Piece::getSpawnWidth(type);
    int spawnCol = (Board::WIDTH - spawnWidth) / 2;
    return Piece(type, 0, spawnCol);
}

bool Game::isGameOver() const
{
    return gameOver;
}

void Game::spawnNextPiece()
{
    if (nextQueue.empty())
    {
        currentPiece.reset();
        waitTimer = 0.0f;
        return;
    }

    PieceType pieceType = nextQueue.front();
    nextQueue.pop_front();

    if (mode == GameMode::Classic)
        fillNextQueue();

    currentPiece = createSpawnPiece(pieceType);

    lowestRow = currentPiece->getRow();

    waitTimer = 0.0f;

    gameOver = !canPlace(*currentPiece);
}

bool Game::update(float deltaTime, bool softDrop)
{
    bool locked = false;
    const float speed = softDrop ? SOFT_DROP_MULTIPLIER : 1.0f;

    while (deltaTime > 0.0f && !gameOver)
    {
        if (isWaitingForPiece())
        {
            if (nextQueue.empty())
            {
                const float remaining = getWaitTimeRemaining();

                if (deltaTime < remaining)
                {
                    waitTimer += deltaTime;
                    return locked;
                }

                deltaTime -= remaining;

                nextQueue.push_back(generator.next());
            }

            spawnNextPiece();

            continue;
        }

        if (isGrounded())
        {
            if (lockResetCount >= MAX_LOCK_RESETS)
            {
                lockAndSpawn();
                locked = true;
                continue;
            }

            float remaining = LOCK_DELAY - lockTimer;

            if (deltaTime < remaining)
            {
                lockTimer += deltaTime;
                deltaTime = 0.0f;
            }
            else
            {
                deltaTime -= remaining;
                lockAndSpawn();
                locked = true;
            }
        }
        else
        {
            float remaining = (getGravityInterval() - gravityTimer) / speed;

            if (deltaTime < remaining)
            {
                gravityTimer += deltaTime * speed;
                deltaTime = 0.0f;
            }
            else
            {
                deltaTime -= remaining;
                gravityTimer = 0.0f;
                const bool moved = tryMove(1, 0);

                if (moved && softDrop)
                    score++;
            }
        }
    }
    return locked;
}

bool Game::isGrounded() const
{
    Piece piece = *currentPiece;
    piece.move(1, 0);
    return !canPlace(piece);
}

int Game::lockAndSpawn()
{
    int clearRows = lockCurrentPiece();

    if (clearRows >= 0 && clearRows <= 4)
        score += 1LL * LINE_SCORES[clearRows] * getLevel();

    totalLines += clearRows;

    spawnNextPiece();

    gravityTimer = 0.0f;
    lockTimer = 0.0f;
    lockResetCount = 0;

    holdUsed = false;

    return clearRows;
}

void Game::fillNextQueue()
{
    while (nextQueue.size() < PREVIEW_COUNT)
        nextQueue.push_back(generator.next());
}

const std::deque<PieceType>& Game::getNextQueue() const
{
    return nextQueue;
}

std::optional<PieceType> Game::getHoldPiece() const
{
    return holdPiece;
}

bool Game::canHold() const
{
    return !gameOver && currentPiece.has_value() && !holdUsed;
}

bool Game::tryHold()
{
    if (!canHold()) return false;

    const PieceType currentType = currentPiece->getType();

    if (holdPiece.has_value())
    {
        currentPiece = createSpawnPiece(holdPiece.value());
        holdPiece = currentType;
    }
    else
    {
        holdPiece = currentType;
        spawnNextPiece();
    }

    holdUsed = true;

    gravityTimer = 0.0f;
    lockTimer = 0.0f;
    lockResetCount = 0;

    if (currentPiece.has_value())
    {
        lowestRow = currentPiece->getRow();
        gameOver = !canPlace(*currentPiece);
    }

    return true;
}

long long Game::getScore() const
{
    return score;
}

int Game::getTotalLines() const
{
    return totalLines;
}

int Game::getLevel() const
{
    return totalLines / LINES_PER_LEVEL + 1;
}

float Game::getGravityInterval() const
{
    const int level = std::min(getLevel(), MAX_SPEED_LEVEL);
    return GRAVITY_INTERVALS[level - 1];
}

std::optional<float> Game::getLockFractionRemaining() const
{
    if (gameOver || !currentPiece || !isGrounded())
        return std::nullopt;

    if (getLockResetsRemaining() == 0)
        return 0.0f;

    return std::clamp(1.0f - lockTimer / LOCK_DELAY, 0.0f, 1.0f);
}

int Game::getLockResetsRemaining() const
{
    return MAX_LOCK_RESETS - lockResetCount;
}

bool Game::isWaitingForPiece() const
{
    return !gameOver && !currentPiece.has_value();
}

GameMode Game::getMode() const
{
    return mode;
}

float Game::getWaitTimeRemaining() const
{
    if (!isWaitingForPiece())
        return 0.0f;

    return std::max(0.0f, WAIT_LIMIT - waitTimer);
}

bool Game::enqueuePiece(PieceType type)
{
    if (mode != GameMode::Cooperative)
        return false;

    if (gameOver)
        return false;

    if (isNextQueueFull())
        return false;

    if (!generator.tryTake(type))
        return false;

    nextQueue.push_back(type);

    return true;
}

bool Game::isPieceAvailable(PieceType type) const
{
    return mode == GameMode::Cooperative &&
           generator.isAvailable(type);
}

bool Game::isNextQueueFull() const
{
    return nextQueue.size() >= PREVIEW_COUNT;
}
