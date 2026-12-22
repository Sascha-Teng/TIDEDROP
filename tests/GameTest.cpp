#include <cassert>
#include <iostream>
#include "Game.h"

void testCanPlace()
{
    const Game game(Board{}, PieceType::T);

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

    Game game(board, PieceType::T);
    Piece piece(PieceType::T, 5, 3);
    assert(!game.canPlace(piece));

    board.reset();
    Game game2(board, PieceType::T);
    assert(game2.canPlace(piece));
    assert(!game.canPlace(piece));
}

void testTryMove()
{
    Game game(Board{}, PieceType::T);

    const Piece& piece = game.getCurrentPiece();

    bool moved;

    moved = game.tryMove(0, -1);
    assert(moved);
    assert(piece.getRow() == 0 && piece.getCol() == 2);

    moved = game.tryMove(0, -1);
    assert(moved);
    assert(piece.getRow() == 0 && piece.getCol() == 1);

    moved = game.tryMove(0, -1);
    assert(moved);
    assert(piece.getRow() == 0 && piece.getCol() == 0);

    moved = game.tryMove(0, -1);
    assert(!moved);
    assert(piece.getRow() == 0 && piece.getCol() == 0);

    moved = game.tryMove(0, 1);
    assert(moved);
    assert(piece.getRow() == 0 && piece.getCol() == 1);

    moved = game.tryMove(1, 0);
    assert(moved);
    assert(piece.getRow() == 1 && piece.getCol() == 1);

    moved = game.tryMove(-1, 0);
    assert(!moved);
    assert(piece.getRow() == 1 && piece.getCol() == 1);

    moved = game.tryMove(1, 1);
    assert(!moved);
    assert(piece.getRow() == 1 && piece.getCol() == 1);

    moved = game.tryMove(10, 0);
    assert(!moved);
    assert(piece.getRow() == 1 && piece.getCol() == 1);

    moved = game.tryMove(0, 0);
    assert(!moved);
    assert(piece.getRow() == 1 && piece.getCol() == 1);
}

void assertTState(const Game& game, int row, int col, int rotation)
{
    const Piece& p = game.getCurrentPiece();

    assert(p.getType() == PieceType::T);
    assert(p.getRow() == row);
    assert(p.getCol() == col);
    assert(p.getRotation() == rotation);
}

void moveSteps(Game& game, int dr, int dc, int count)
{
    for (int i = 0; i < count; ++i)
    {
        const bool moved = game.tryMove(dr, dc);
        assert(moved);
    }
}

void testBasicRotation()
{
    Game game(Board{}, PieceType::T);

    assertTState(game, 0, 3, 0);

    bool ok = game.tryRotateClockwise();
    assert(ok);
    assertTState(game, 0, 3, 1);

    ok = game.tryRotateCounterClockwise();
    assert(ok);
    assertTState(game, 0, 3, 0);

    for (int i = 1; i <= 4; ++i)
    {
        ok = game.tryRotateClockwise();
        assert(ok);
        assertTState(game, 0, 3, i % 4);
    }
}

void testLeftWallKick()
{
    Game game(Board{}, PieceType::T);

    bool ok = game.tryRotateClockwise();
    assert(ok);

    moveSteps(game, 0, -1, 4);
    assertTState(game, 0, -1, 1);

    ok = game.tryRotateCounterClockwise();
    assert(ok);

    assertTState(game, 0, 0, 0);
}

void testRightWallKick()
{
    Game game(Board{}, PieceType::T);

    bool ok = game.tryRotateCounterClockwise();
    assert(ok);

    moveSteps(game, 0, 1, 5);
    assertTState(game, 0, 8, 3);

    ok = game.tryRotateClockwise();
    assert(ok);

    assertTState(game, 0, 7, 0);
}

void testFloorKick()
{
    Game game(Board{}, PieceType::T);

    moveSteps(game, 1, 0, 18);
    assertTState(game, 18, 3, 0);

    const bool ok = game.tryRotateClockwise();
    assert(ok);

    assertTState(game, 17, 2, 1);
}

Game makeKickScenario(bool blockLastKick)
{
    Board board;

    board.setCell(5, 3, 1);
    board.setCell(7, 4, 1);

    if (blockLastKick)
        board.setCell(7, 3, 1);

    Game game(board, PieceType::T);

    moveSteps(game, 0, 1, 1);
    moveSteps(game, 1, 0, 5);
    moveSteps(game, 0, -1, 1);

    assertTState(game, 5, 3, 0);

    return game;
}

void testObstacleKick()
{
    Game game = makeKickScenario(false);

    const bool ok = game.tryRotateClockwise();
    assert(ok);

    assertTState(game, 7, 2, 1);
}

void testBlockedRotation()
{
    Game game = makeKickScenario(true);

    const Piece before = game.getCurrentPiece();

    const bool ok = game.tryRotateClockwise();
    assert(!ok);

    assertTState(game, 5, 3, 0);

    assert(game.getCurrentPiece().getCells() == before.getCells());
}

void assertGhostPiece(const Game& game, int row, int col, int rotation)
{
    const Piece before = game.getCurrentPiece();
    const Board boardBefore = game.getBoard();

    const Piece ghost = game.getGhostPiece();

    assert(ghost.getRow() == row);
    assert(ghost.getCol() == col);
    assert(ghost.getRotation() == rotation);
    assert(ghost.getType() == before.getType());

    assert(game.canPlace(ghost));

    Piece below = ghost;
    below.move(1, 0);
    assert(!game.canPlace(below));

    const Piece& current = game.getCurrentPiece();

    assert(current.getType() == before.getType());
    assert(current.getRotation() == before.getRotation());
    assert(current.getRow() == before.getRow());
    assert(current.getCol() == before.getCol());

    for (int r = 0; r < Board::HEIGHT; r++)
        for (int c = 0; c < Board::WIDTH; c++)
            assert(game.getBoard().getCell(r, c)
                   == boardBefore.getCell(r, c));
}

void testGhostPiece()
{
    {
        Game game(Board{}, PieceType::T);
        assertGhostPiece(game, 18, 3, 0);
    }

    {
        Board board;
        board.setCell(19, 4, 1);

        Game game(board, PieceType::T);
        assertGhostPiece(game, 17, 3, 0);
    }

    {
        Board board;
        board.setCell(8, 4, 1);

        Game game(board, PieceType::T);
        assertGhostPiece(game, 6, 3, 0);
    }

    {
        Game game(Board{}, PieceType::T);

        const bool rotated = game.tryRotateClockwise();
        assert(rotated);

        assertGhostPiece(game, 17, 3, 1);
    }

    {
        Game game(Board{}, PieceType::T);

        moveSteps(game, 1, 0, 18);

        assertGhostPiece(game, 18, 3, 0);
    }
}

void testHardDrop()
{
    {
        Game game(Board{}, PieceType::T);

        const DropResult result = game.hardDrop();

        assert(result.dropDistance == 18);
        assert(result.clearedRows == 0);

        const Board& board = game.getBoard();

        assert(board.getCell(18, 4) == 3);
        assert(board.getCell(19, 3) == 3);
        assert(board.getCell(19, 4) == 3);
        assert(board.getCell(19, 5) == 3);
    }

    {
        Board board;
        board.setCell(8, 4, 1);

        Game game(board, PieceType::T);

        const DropResult result = game.hardDrop();

        assert(result.dropDistance == 6);
        assert(result.clearedRows == 0);

        assert(game.getBoard().getCell(6, 4) == 3);
        assert(game.getBoard().getCell(7, 3) == 3);
        assert(game.getBoard().getCell(7, 4) == 3);
        assert(game.getBoard().getCell(7, 5) == 3);

        assert(game.getBoard().getCell(8, 4) == 1);
    }

    {
        Game game(Board{}, PieceType::T);

        moveSteps(game, 1, 0, 18);

        const DropResult result = game.hardDrop();

        assert(result.dropDistance == 0);
        assert(result.clearedRows == 0);

        assert(game.getBoard().getCell(19, 4) == 3);
    }

    {
        Board board;

        for (int col = 0; col < Board::WIDTH; col++)
        {
            if (col >= 3 && col <= 5)
                continue;

            board.setCell(19, col, 1);
        }

        Game game(board, PieceType::T);

        const DropResult result = game.hardDrop();

        assert(result.dropDistance == 18);
        assert(result.clearedRows == 1);

        const Board& after = game.getBoard();

        for (int row = 0; row < Board::HEIGHT; row++)
        {
            for (int col = 0; col < Board::WIDTH; col++)
            {
                if (row == 19 && col == 4)
                    assert(after.getCell(row, col) == 3);
                else
                    assert(after.isEmpty(row, col));
            }
        }
    }
}

void testSpawnWidth()
{
    assert(Piece::getSpawnWidth(PieceType::I) == 4);
    assert(Piece::getSpawnWidth(PieceType::O) == 2);
    assert(Piece::getSpawnWidth(PieceType::T) == 3);
    assert(Piece::getSpawnWidth(PieceType::S) == 3);
    assert(Piece::getSpawnWidth(PieceType::Z) == 3);
    assert(Piece::getSpawnWidth(PieceType::J) == 3);
    assert(Piece::getSpawnWidth(PieceType::L) == 3);
}

void testSpawnPosition()
{
    for (int i = 0; i < 7; i++)
    {
        PieceType type = static_cast<PieceType>(i);

        Game game(Board{}, type);

        const Piece& piece = game.getCurrentPiece();

        assert(piece.getType() == type);
        assert(piece.getRotation() == 0);
        assert(piece.getRow() == 0);

        if (type == PieceType::O)
            assert(piece.getCol() == 4);
        else
            assert(piece.getCol() == 3);

        assert(game.canPlace(piece));
    }
}

void testRandomSpawn()
{
    for (int i = 0; i < 100; i++)
    {
        Game game;

        const Piece& piece = game.getCurrentPiece();

        int type = static_cast<int>(piece.getType());

        assert(type >= 0 && type < 7);
        assert(piece.getRotation() == 0);
        assert(piece.getRow() == 0);

        assert(game.canPlace(piece));

        if (piece.getType() == PieceType::O)
            assert(piece.getCol() == 4);
        else
            assert(piece.getCol() == 3);
    }
}

void testInitialGameOver()
{
    Board board;
    board.setCell(1, 4, 1);

    for (int i = 0; i < 7; i++)
    {
        PieceType type = static_cast<PieceType>(i);
        Game game(board, type);

        assert(game.isGameOver());
        assert(!game.canPlace(game.getCurrentPiece()));
    }
}

void testSpawnAfterHardDrop()
{
    Game game(Board{}, PieceType::T);

    const DropResult result = game.hardDrop();

    assert(result.dropDistance == 18);
    assert(result.clearedRows == 0);

    assert(!game.isGameOver());

    const Piece& next = game.getCurrentPiece();

    assert(next.getRow() == 0);
    assert(next.getRotation() == 0);
    assert(game.canPlace(next));

    assert(game.getBoard().getCell(19, 4) == 3);
}

void testGameOverAfterHardDrop()
{
    Board board;
    board.setCell(2, 4, 1);

    Game game(board, PieceType::T);

    assert(!game.isGameOver());

    const DropResult result = game.hardDrop();

    assert(result.dropDistance == 0);
    assert(result.clearedRows == 0);

    assert(game.isGameOver());

    assert(game.getBoard().getCell(1, 4) == 3);
    assert(game.getBoard().getCell(2, 4) == 1);
}

void testGameOverProtection()
{
    Board board;
    board.setCell(0, 4, 1);

    Game game(board, PieceType::T);

    assert(game.isGameOver());

    const Piece before = game.getCurrentPiece();
    const Board boardBefore = game.getBoard();

    bool ok = game.tryMove(0, -1);
    assert(!ok);

    ok = game.tryMove(0, 1);
    assert(!ok);

    ok = game.tryMove(1, 0);
    assert(!ok);

    ok = game.tryRotateClockwise();
    assert(!ok);

    ok = game.tryRotateCounterClockwise();
    assert(!ok);

    const DropResult result = game.hardDrop();

    assert(result.dropDistance == 0);
    assert(result.clearedRows == 0);

    assert(game.isGameOver());

    const Piece& after = game.getCurrentPiece();

    assert(after.getType() == before.getType());
    assert(after.getRow() == before.getRow());
    assert(after.getCol() == before.getCol());
    assert(after.getRotation() == before.getRotation());

    for (int row = 0; row < Board::HEIGHT; row++)
        for (int col = 0; col < Board::WIDTH; col++)
            assert(game.getBoard().getCell(row, col)
                   == boardBefore.getCell(row, col));
}

int main()
{
    testCanPlace();
    testObstacleCollision();
    testTryMove();

    testBasicRotation();
    testLeftWallKick();
    testRightWallKick();
    testFloorKick();
    testObstacleKick();
    testBlockedRotation();

    testGhostPiece();

    testHardDrop();

    testSpawnWidth();
    testSpawnPosition();
    testRandomSpawn();

    testInitialGameOver();
    testSpawnAfterHardDrop();
    testGameOverAfterHardDrop();
    testGameOverProtection();

    std::cout << "All game tests passed!\n";

    return 0;
}