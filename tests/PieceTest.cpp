#include <cassert>
#include <iostream>
#include <utility>
#include <set>
#include "Piece.h"

void testPieceInitialization()
{
    const Piece piece(PieceType::T, 5, 3);

    assert(piece.getType() == PieceType::T);
    assert(piece.getRotation() == 0);
    assert(piece.getRow() == 5);
    assert(piece.getCol() == 3);
}

void testPieceRotation()
{
    Piece piece(PieceType::T, 5, 3);

    assert(piece.getRotation() == 0);

    piece.rotateClockwise();
    assert(piece.getRotation() == 1);
    assert(piece.getType() == PieceType::T);
    assert(piece.getRow() == 5);
    assert(piece.getCol() == 3);

    piece.rotateClockwise();
    assert(piece.getRotation() == 2);

    piece.rotateClockwise();
    assert(piece.getRotation() == 3);

    piece.rotateClockwise();
    assert(piece.getRotation() == 0);

    piece.rotateCounterClockwise();
    assert(piece.getRotation() == 3);

    piece.rotateClockwise();
    assert(piece.getRotation() == 0);
}

void testPieceCells()
{
    Piece piece(PieceType::T, 5, 3);

    auto cells = piece.getCells();

    assert(cells[0].row == 5 && cells[0].col == 4);
    assert(cells[1].row == 6 && cells[1].col == 3);
    assert(cells[2].row == 6 && cells[2].col == 4);
    assert(cells[3].row == 6 && cells[3].col == 5);

    piece.rotateClockwise();
    cells = piece.getCells();
    assert(cells[0].row == 6 && cells[0].col == 5);
    assert(cells[1].row == 5 && cells[1].col == 4);
    assert(cells[2].row == 6 && cells[2].col == 4);
    assert(cells[3].row == 7 && cells[3].col == 4);
}

void testIPieceRotation()
{
    Piece piece(PieceType::I, 5, 3);

    auto cells = piece.getCells();

    assert(cells[0].row == 6 && cells[0].col == 3);
    assert(cells[1].row == 6 && cells[1].col == 4);
    assert(cells[2].row == 6 && cells[2].col == 5);
    assert(cells[3].row == 6 && cells[3].col == 6);

    piece.rotateClockwise();
    cells = piece.getCells();
    assert(cells[0].row == 5 && cells[0].col == 5);
    assert(cells[1].row == 6 && cells[1].col == 5);
    assert(cells[2].row == 7 && cells[2].col == 5);
    assert(cells[3].row == 8 && cells[3].col == 5);
}

void testOPieceRotation()
{
    Piece piece(PieceType::O, 5, 3);

    std::set<Cell> cells1;
    auto cells = piece.getCells();
    for (int i = 0; i < 4; i++)
        cells1.insert(cells[i]);

    assert(cells1.size() == 4);

    for (int i = 0; i < 4; i++)
    {
        piece.rotateClockwise();

        std::set<Cell> cells2;
        cells = piece.getCells();
        for (int j = 0; j < 4; j++)
            cells2.insert(cells[j]);

        assert(cells2.size() == 4);
        assert(cells1 == cells2);
    }
}

void testPieceMovement()
{
    Piece piece(PieceType::T, 5, 3);

    assert(piece.getRow() == 5 && piece.getCol() == 3);

    piece.move(0, -1);
    assert(piece.getRow() == 5 && piece.getCol() == 2);

    piece.move(0, 1);
    assert(piece.getRow() == 5 && piece.getCol() == 3);

    piece.move(1, 0);
    assert(piece.getRow() == 6 && piece.getCol() == 3);

    piece.move(-1, 0);
    assert(piece.getRow() == 5 && piece.getCol() == 3);

    piece.move(2, -1);
    assert(piece.getRow() == 7 && piece.getCol() == 2);

    assert(piece.getType() == PieceType::T);
    assert(piece.getRotation() == 0);

    piece.rotateClockwise();
    assert(piece.getRotation() == 1);

    Piece candidate = piece;
    candidate.move(1, 0);
    assert(piece.getRow() == 7 && piece.getCol() == 2);
    assert(candidate.getRow() == 8 && candidate.getCol() == 2);
    assert(piece.getType() == candidate.getType());
    assert(piece.getRotation() == candidate.getRotation());
}

int main()
{
    testPieceInitialization();

    testPieceRotation();

    testPieceCells();

    testIPieceRotation();

    testOPieceRotation();

    testPieceMovement();

    std::cout << "All piece tests passed!\n";

    return 0;
}
