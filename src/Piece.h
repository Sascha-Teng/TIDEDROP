#pragma once

struct Cell
{
    int row;
    int col;
};

enum class PieceType
{
    I,
    O,
    T,
    S,
    Z,
    J,
    L
};

class Piece
{

private:
    PieceType type;
    int rotation;
    int row;
    int col;

public:
    Piece(PieceType type, int row, int col);
    PieceType getType() const;
    int getRotation() const;
    int getRow() const;
    int getCol() const;

};
