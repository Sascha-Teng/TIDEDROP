#include <cassert>
#include <iostream>
#include "Board.h"

void assertBoardEmpty(const Board& board)
{
    for (int row = 0; row < Board::HEIGHT; row++)
        for (int col = 0; col < Board::WIDTH; col++)
            assert(board.isEmpty(row, col));
}

void assertRowEmpty(const Board& board, int row)
{
    for (int col = 0; col < Board::WIDTH; col++)
        assert(board.isEmpty(row, col));
}

void assertBoardEmptyExceptCell(const Board& board, int row1, int col1)
{
    for (int row = 0; row < Board::HEIGHT; row++)
    {
        if (row != row1) assertRowEmpty(board, row);
        else
        {
            for (int col = 0; col < Board::WIDTH; col++)
            {
                if (col == col1) continue;
                assert(board.isEmpty(row, col));
            }
        }
    }
}

void fillRow(Board& board, int row, int value)
{
    for (int col = 0; col < Board::WIDTH; col++)
        board.setCell(row, col, value);
}

void testInitialization()
{
    Board board;

    assertBoardEmpty(board);
}

void testBoundary()
{
    Board board;

    assert(board.isInside(0, 0));
    assert(board.isInside(19, 9));
    assert(!board.isInside(-1, 0));
    assert(!board.isInside(0, -1));
    assert(!board.isInside(20, 0));
    assert(!board.isInside(0, 10));
    assert(board.isInside(10, 5));
    assert(!board.isInside(5, 15));
}

void testCellOperations()
{
    Board board;

    board.setCell(5, 5, 3);
    assert(board.getCell(5, 5) == 3);

    assert(!board.isEmpty(5, 5));
    assert(board.isEmpty(0, 0));

    board.setCell(5, 5, 8);
    assert(board.getCell(5, 5) == 3);
    board.setCell(5, 5, -1);
    assert(board.getCell(5, 5) == 3);

    assert(board.getCell(0, -1) == -1);

    assert(board.isEmpty(0, -1) == false);

    board.setCell(19, 9, 7);
    assert(board.getCell(19, 9) == 7);
}

void testReset()
{
    Board board;

    fillRow(board, 19, 1);
    board.reset();
    assertBoardEmpty(board);
}

void testClearFullRows()
{
    Board board;

    board.reset();
    int clear1 = board.clearFullRows();
    assert(clear1 == 0);

    board.reset();
    fillRow(board, 18, 1);
    int clear2 = board.clearFullRows();
    assert(clear2 == 1);

    assertBoardEmpty(board);

    board.reset();
    board.setCell(18, 2, 3);
    fillRow(board, 19, 1);
    int clear3 = board.clearFullRows();
    assert(clear3 == 1);
    assert(board.getCell(19, 2) == 3);
    assert(board.getCell(18, 2) == 0);

    board.reset();
    fillRow(board, 0, 1);
    int clear4 = board.clearFullRows();
    assert(clear4 == 1);
    assertBoardEmpty(board);

    board.reset();
    board.setCell(17, 3, 5);
    fillRow(board, 18, 1);
    fillRow(board, 19, 1);
    int clear5 = board.clearFullRows();
    assert(clear5 == 2);
    assert(board.getCell(19, 3) == 5);
    assert(board.isEmpty(17, 3) && board.isEmpty(18, 3));

    board.reset();
    board.setCell(15, 1, 2);
    fillRow(board, 16, 1);
    board.setCell(17, 3, 4);
    fillRow(board, 18, 1);
    board.setCell(19, 5, 6);
    int clear6 = board.clearFullRows();
    assert(clear6 == 2);
    assertRowEmpty(board, 15);
    assertRowEmpty(board, 16);
    assert(board.getCell(17, 1) == 2);
    assert(board.getCell(18, 3) == 4);
    assert(board.getCell(19, 5) == 6);
    assert(board.isEmpty(17, 3));

    board.reset();
    board.setCell(15, 5, 7);
    for (int row = 16; row <= 19; row++)
        fillRow(board, row, 1);
    int clear7 = board.clearFullRows();
    assert(clear7 == 4);
    assert(board.getCell(19, 5) == 7);
    assertBoardEmptyExceptCell(board, 19, 5);

    board.reset();
    for (int row = 0; row < Board::HEIGHT; row++)
        fillRow(board, row, 1);
    int clear8 = board.clearFullRows();
    assert(clear8 == Board::HEIGHT);
    assertBoardEmpty(board);

    board.reset();
    board.setCell(18, 2, 3);
    fillRow(board, 19, 1);
    int firstClear = board.clearFullRows();
    assert(firstClear == 1);
    int secondClear = board.clearFullRows();
    assert(secondClear == 0);
    assertBoardEmptyExceptCell(board, 19, 2);
    assert(board.getCell(19, 2) == 3);
}

int main()
{
    testInitialization();
    testBoundary();
    testCellOperations();
    testReset();
    testClearFullRows();

    std::cout << "All board tests passed!\n";

    return 0;
}