#include "Piece.h"

Piece::Piece(PieceType type, int row, int col)
    : type(type), rotation(0), row(row), col(col)
{
}

PieceType Piece::getType() const
{
    return type;
}

int Piece::getRotation() const
{
    return rotation;
}

int Piece::getRow() const
{
    return row;
}

int Piece::getCol() const
{
    return col;
}