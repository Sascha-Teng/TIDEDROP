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

Cell Piece::rotateCellClockwise(Cell cell, int size)
{
    return {cell.col, size - 1 - cell.row};
}

int Piece::getMatrixSize() const
{
    if (getType() == PieceType::I) return 4;
    if (getType() == PieceType::O) return 2;
    return 3;
}

std::array<Cell, 4> Piece::getCells() const
{
    std::array<Cell, 4> result{};
    int index = static_cast<int>(type);
    const int size = getMatrixSize();

    for (int i = 0; i < 4; i++)
    {
        Cell cell = SHAPES[index][i];

        for (int j = 0; j < getRotation(); j++)
            cell = rotateCellClockwise(cell, size);

        cell.row += getRow();
        cell.col += getCol();

        result[i] = cell;
    }
    return result;
}

void Piece::rotateClockwise()
{
    rotation = (rotation + 1) % 4;
}

void Piece::rotateCounterClockwise()
{
    rotation = (rotation + 3) % 4;
}

void Piece::move(int deltaRow, int deltaCol)
{
    row += deltaRow;
    col += deltaCol;
}

int Piece::getSpawnWidth(PieceType type)
{
    if (type == PieceType::I) return 4;
    else if (type == PieceType::O) return 2;
    else return 3;
}
