#include <cassert>
#include <iostream>
#include "Board.h"

int main()
{
    Board board;

    for (int row = 0; row < board.HEIGHT; row++)
        for (int col = 0; col < board.WIDTH; col++)
            assert(board.getCell(row, col) == 0);

    assert(board.isInside(0, 0));
    assert(board.isInside(19, 9));
    assert(!board.isInside(-1, 0));
    assert(!board.isInside(0, -1));
    assert(!board.isInside(20, 0));
    assert(!board.isInside(0, 10));
    assert(board.isInside(10, 5));
    assert(!board.isInside(5, 15));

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

    board.reset();

    for (int row = 0; row < board.HEIGHT; row++)
        for (int col = 0; col < board.WIDTH; col++)
            assert(board.getCell(row, col) == 0);

    std::cout << "All board tests passed!\n";

    return 0;
}
