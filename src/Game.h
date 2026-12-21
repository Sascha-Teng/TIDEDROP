#pragma once

#include "Board.h"
#include "Piece.h"

class Game
{

private:
    Board board;
    Piece currentPiece;

public:
    Game();
    explicit Game(const Board& initialBoard);

    bool canPlace(const Piece& piece) const;

};
