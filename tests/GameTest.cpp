#include <cassert>
#include <iostream>
#include "Game.h"

void testCanPlace()
{
    const Game game;

    Piece piece1(PieceType::T, 0, 3);
    assert(game.canPlace(piece1));

    Piece piece2(PieceType::T, 5, -1);
    assert(!game.canPlace(piece2));

    Piece piece3(PieceType::T, 5, 8);
    assert(!game.canPlace(piece3));

    Piece piece4(PieceType::T, 18, 3);
    assert(game.canPlace(piece4));

    Piece piece5(PieceType::T, 19, 3);
    assert(!game.canPlace(piece5));

    Piece piece6(PieceType::I, 5, -2);
    assert(!game.canPlace(piece6));

    Piece piece7(PieceType::I, 5, -2);
    piece7.rotateClockwise();
    assert(game.canPlace(piece7));

    Piece piece8(PieceType::I, 5, -3);
    piece8.rotateClockwise();
    assert(!game.canPlace(piece8));
}

void testObstacleCollision()
{
    Board board;
    board.setCell(5, 4, 1);

    Game game(board);
    Piece piece(PieceType::T, 5, 3);
    assert(!game.canPlace(piece));

    board.reset();
    Game game2(board);
    assert(game2.canPlace(piece));
    assert(!game.canPlace(piece));
}

int main()
{
    testCanPlace();

    testObstacleCollision();

    std::cout << "All game tests passed!\n";

    return 0;
}