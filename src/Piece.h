#pragma once

#include <array>

struct Cell
{
    int row;
    int col;

    bool operator<(const Cell& other) const
    {
        if (row != other.row) return row < other.row;
        else return col < other.col;
    }

    bool operator==(const Cell& other) const
    {
        return row == other.row && col == other.col;
    }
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

    static Cell rotateCellClockwise(Cell cell, int size);

    static constexpr Cell SHAPES[7][4] =
    {
        // I
        {{1, 0}, {1, 1}, {1, 2}, {1, 3}},

        // O
        {{0, 0}, {0, 1}, {1, 0}, {1, 1}},

        // T
        {{0, 1}, {1, 0}, {1, 1}, {1, 2}},

        // S
        {{0, 1}, {0, 2}, {1, 0}, {1, 1}},

        // Z
        {{0, 0}, {0, 1}, {1, 1}, {1, 2}},

        // J
        {{0, 0}, {1, 0}, {1, 1}, {1, 2}},

        // L
        {{0, 2}, {1, 0}, {1, 1}, {1, 2}},
    };

    int getMatrixSize() const;

public:
    Piece(PieceType type, int row, int col);

    PieceType getType() const;

    int getRotation() const;

    int getRow() const;

    int getCol() const;

    std::array<Cell, 4> getCells() const;

    void rotateClockwise();
    void rotateCounterClockwise();

    void move(int deltaRow, int deltaCol);

    static int getSpawnWidth(PieceType type);
};
