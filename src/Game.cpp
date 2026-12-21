#include "Game.h"

Game::Game()
    : board(), currentPiece(PieceType::T, 0, 3)
{
}

Game::Game(const Board& initialBoard)
    : board(initialBoard), currentPiece(PieceType::T, 0, 3)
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