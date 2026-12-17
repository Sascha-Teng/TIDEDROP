#include "Board.h"

Board::Board()
{
    reset();
}

void Board::reset()
{
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            cells[i][j] = 0;
}

bool Board::isInside(int row, int col) const
{
    return (!(row < 0 || row >= HEIGHT || col < 0 || col >= WIDTH) );
}

bool Board::isEmpty(int row, int col) const
{
    return (isInside(row, col) && cells[row][col] == 0);
}

int Board::getCell(int row, int col) const
{
    if (isInside(row, col))
        return cells[row][col];
    else return -1;
}

void Board::setCell(int row, int col, int value)
{
    if (!isInside(row, col) || value < 0 || value > 7)
        return;
    cells[row][col] = value;
}
