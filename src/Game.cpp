#include "Game.h"

Game::Game()
    : board(), generator(), currentPiece(createSpawnPiece(generator.next()))
{
}

Game::Game(const Board& initialBoard, PieceType firstType)
    : board(initialBoard), generator(), currentPiece(createSpawnPiece(firstType))
{
}

bool Game::canPlace(const Piece& piece) const
{
    auto cells = piece.getCells();
    for (int i = 0; i < 4; i++)
        if (!board.isEmpty(cells[i].row, cells[i].col))
            return false;
    return true;
}

bool Game::tryApplyPiece(const Piece& candidate)
{
    if (canPlace(candidate))
    {
        currentPiece = candidate;
        return true;
    }
    return false;
}

bool Game::tryMove(int deltaRow, int deltaCol)
{
    if (!(deltaRow == 0 && deltaCol == -1 ||
        deltaRow == 0 && deltaCol == 1 ||
        deltaRow == 1 && deltaCol == 0))
        return false;
    Piece candidate = currentPiece;
    candidate.move(deltaRow, deltaCol);
    return tryApplyPiece(candidate);
}

const Piece& Game::getCurrentPiece() const
{
    return currentPiece;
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
    if (direction != 0 && direction != 1)
        return false;

    PieceType pieceType = currentPiece.getType();
    int rotation = currentPiece.getRotation();

    Piece candidate = currentPiece;
    if (direction == 0) candidate.rotateClockwise();
    else candidate.rotateCounterClockwise();

    const auto& kicks = (pieceType == PieceType::I)
        ? I_KICKS[rotation][direction]
        : JLSTZ_KICKS[rotation][direction];

    if (pieceType == PieceType::O)
        return tryApplyPiece(candidate);

    for (const Cell& kick : kicks)
    {
        Piece adjusted = candidate;
        adjusted.move(kick.row, kick.col);

        if (tryApplyPiece(adjusted))
            return true;
    }

    return false;
}

Piece Game::getGhostPiece() const
{
    Piece candidate = currentPiece;
    Piece adjusted = currentPiece;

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
    int value = static_cast<int>(currentPiece.getType()) + 1;
    auto cells = currentPiece.getCells();
    for (const Cell& cell : currentPiece.getCells())
        board.setCell(cell.row, cell.col, value);
    return board.clearFullRows();
}

DropResult Game::hardDrop()
{
    Piece ghost = getGhostPiece();
    int distance = ghost.getRow() - currentPiece.getRow();
    currentPiece = ghost;
    return {distance, lockCurrentPiece()};
}

Piece Game::createSpawnPiece(PieceType type)
{
    int spawnWidth = Piece::getSpawnWidth(type);
    int spawnCol = (Board::WIDTH - spawnWidth) / 2;
    return Piece(type, 0, spawnCol);
}
