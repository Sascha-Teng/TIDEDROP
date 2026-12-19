#include <cassert>
#include <iostream>
#include "Piece.h"

void testPieceInitialization()
{
    const Piece piece(PieceType::T, 5, 3);

    assert(piece.getType() == PieceType::T);
    assert(piece.getRotation() == 0);
    assert(piece.getRow() == 5);
    assert(piece.getCol() == 3);
}

int main()
{
    testPieceInitialization();

    std::cout << "All piece tests passed!\n";

    return 0;
}
