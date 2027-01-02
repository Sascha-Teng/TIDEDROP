#include "Game.h"

#include <cstdlib>
#include <iostream>
#include <assert.h>

namespace
{
void check(bool passed, const char* message)
{
    if (!passed)
    {
        std::cerr << "GameTimingTest failed: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void testGravity()
{
    Game game(Board{}, PieceType::T);
    game.update(0.75f);
    check(game.getCurrentPiece().getRow() == 0, "fell before 1 second");

    game.update(1.5f);
    check(game.getCurrentPiece().getRow() == 2, "missed a gravity step");

    game.update(0.75f);
    check(game.getCurrentPiece().getRow() == 3, "lost fractional gravity time");
}

void testLandingAndLock()
{
    Game game(Board{}, PieceType::T);
    game.update(17.75f);
    game.update(0.5f);
    check(game.getCurrentPiece().getRow() == 18, "wrong landing row");
    check(game.getBoard().isEmpty(19, 3), "counted airborne time toward lock");

    check(!game.update(0.125f), "reported a lock during lock delay");
    check(game.getBoard().isEmpty(19, 3), "locked before 0.5 seconds");
    check(game.update(0.125f), "missed a natural lock");
    check(game.getBoard().getCell(19, 3) == 3, "T did not lock at 0.5 seconds");
    check(game.getCurrentPiece().getRow() == 0, "next piece did not spawn");
}

void testTimeAcrossSpawn()
{
    Game game(Board{}, PieceType::T);
    check(game.update(19.25f), "lost lock event across spawn");
    check(game.getBoard().getCell(19, 3) == 3, "previous piece missing");
    check(game.getCurrentPiece().getRow() == 0, "next piece fell too soon");
    game.update(0.25f);
    check(game.getCurrentPiece().getRow() == 1, "lost time across spawn");
}

void testMoveResetsTimer()
{
    Game game(Board{}, PieceType::T);
    game.update(18.375f);
    check(game.tryMove(0, -1), "legal grounded move rejected");
    game.update(0.375f);
    check(game.getBoard().isEmpty(19, 2), "move did not reset lock time");
    game.update(0.125f);
    check(game.getBoard().getCell(19, 2) == 3, "moved T failed to lock");
}

void testRotationResetsTimer()
{
    Game game(Board{}, PieceType::T);
    game.update(18.375f);
    check(game.tryRotateClockwise(), "T floor kick failed");
    const auto cells = game.getCurrentPiece().getCells();
    game.update(0.375f);
    for (const Cell& cell : cells)
        check(game.getBoard().isEmpty(cell.row, cell.col), "rotation did not reset lock time");
    game.update(0.125f);
    for (const Cell& cell : cells)
        check(game.getBoard().getCell(cell.row, cell.col) == 3, "rotated T failed to lock");
}

void testFailedMoveKeepsTimer()
{
    Game game(Board{}, PieceType::T);
    for (int i = 0; i < 3; ++i)
        check(game.tryMove(0, -1), "could not reach left wall");

    game.update(18.375f);
    check(!game.tryMove(0, -1), "moved through left wall");
    game.update(0.125f);
    check(game.getBoard().getCell(19, 0) == 3, "failed move reset lock time");
}

void moveBackAndForth(Game& game, int count)
{
    for (int i = 0; i < count; ++i)
    {
        const int direction = (i % 2 == 0) ? -1 : 1;
        check(game.tryMove(0, direction), "alternating move failed");
        game.update(0.0625f);
    }
}

void testLockIndicator()
{
    Game game(Board{}, PieceType::T);
    check(!game.getLockFractionRemaining(), "airborne lock indicator");
    game.update(18.0f);
    check(game.getLockFractionRemaining() == 1.0f, "no fresh landing indicator");
    game.update(0.375f);
    check(game.getLockFractionRemaining() == 0.25f, "wrong remaining fraction");
    check(game.tryMove(0, -1), "could not adjust landed piece");
    check(game.getLockFractionRemaining() == 1.0f, "stale indicator after move");
    check(game.getLockResetsRemaining() == 14, "wrong adjustment count");
    game.update(0.5f);
    check(!game.getLockFractionRemaining(), "indicator carried into spawn");
    Game waiting(GameMode::Cooperative);
    check(!waiting.getLockFractionRemaining(), "waiting lock indicator");
}

void testResetLimit()
{
    Game game(Board{}, PieceType::T);
    game.update(18.0f);
    moveBackAndForth(game, 14);
    check(game.getBoard().isEmpty(19, 3), "locked before adjustment 15");
    check(game.tryMove(0, -1), "adjustment 15 rejected");
    check(game.getLockFractionRemaining() == 0.0f, "reset limit still shows time");
    game.update(0.0625f);
    check(game.getBoard().getCell(19, 2) == 3, "adjustment 15 did not lock");
}

void testLowerLandingRestoresBudget()
{
    Board board;
    board.setCell(19, 3, 1);
    Game game(board, PieceType::T);
    game.update(17.0f);
    check(game.getCurrentPiece().getRow() == 17, "wrong platform landing row");
    moveBackAndForth(game, 14);
    check(game.getBoard().isEmpty(18, 3), "locked on platform too early");

    check(game.tryMove(0, 1), "could not leave platform");
    game.update(0.75f);
    check(game.getCurrentPiece().getRow() == 17, "locked while airborne");
    game.update(0.375f);
    check(game.getCurrentPiece().getRow() == 18, "new lowest row not reached");
    check(game.getBoard().isEmpty(19, 4), "old adjustment limit carried over");

    check(game.tryMove(0, 1), "lower landing move failed");
    game.update(0.375f);
    check(game.getBoard().isEmpty(19, 5), "lower row did not restore lock reset");
    game.update(0.125f);
    check(game.getBoard().getCell(19, 5) == 3, "T did not lock below platform");
    check(game.getBoard().getCell(19, 3) == 1, "platform changed");
}

void testHardDropResetsGravity()
{
    Game game(Board{}, PieceType::T);
    game.update(0.875f);
    game.hardDrop();
    game.update(0.125f);
    check(game.getCurrentPiece().getRow() == 0, "new piece inherited gravity timer");
    game.update(0.875f);
    check(game.getCurrentPiece().getRow() == 1, "new gravity timer did not run");
}

void testGameOverStopsTime()
{
    Board board;
    board.setCell(2, 4, 1);
    Game game(board, PieceType::T);
    check(!game.isGameOver(), "initial T should fit");
    game.update(0.75f);
    check(game.isGameOver(), "blocked spawn did not end the game");
    check(game.getBoard().getCell(1, 4) == 3, "last T was not locked");

    const Board before = game.getBoard();
    const Piece last = game.getCurrentPiece();
    game.update(3.0f);
    check(game.getCurrentPiece().getType() == last.getType(), "piece changed after game over");
    check(game.getCurrentPiece().getCells() == last.getCells(), "piece moved after game over");
    for (int row = 0; row < Board::HEIGHT; ++row)
        for (int col = 0; col < Board::WIDTH; ++col)
            check(game.getBoard().getCell(row, col) == before.getCell(row, col),
                  "board changed after game over");
}

void testSoftDrop()
{
    Game game(Board{}, PieceType::T);

    game.update(0.125f, true);

    check(game.getCurrentPiece().getRow() == 2,
          "incorrect soft drop speed");

    game.update(0.375f);

    check(game.getCurrentPiece().getRow() == 2,
          "soft drop continued after release");

    game.update(0.25f);

    check(game.getCurrentPiece().getRow() == 3,
          "lost gravity progress after soft drop");
}

void testHold()
{
    Game game;

    assert(game.canHold());
    assert(!game.getHoldPiece().has_value());

    const PieceType first = game.getCurrentPiece().getType();
    const auto queueBefore = game.getNextQueue();

    bool ok = game.tryHold();

    assert(ok);
    assert(!game.canHold());
    assert(game.getHoldPiece().value() == first);
    assert(game.getCurrentPiece().getType() == queueBefore.front());
    assert(game.getNextQueue().size() == 5);

    for (int i = 0; i < 4; i++)
        assert(game.getNextQueue()[i] == queueBefore[i + 1]);

    ok = game.tryHold();
    assert(!ok);

    game.hardDrop();
    assert(game.canHold());

    const PieceType current = game.getCurrentPiece().getType();
    const auto queueBeforeSwap = game.getNextQueue();

    ok = game.tryHold();

    assert(ok);
    assert(!game.canHold());
    assert(game.getCurrentPiece().getType() == first);
    assert(game.getHoldPiece().value() == current);

    assert(game.getNextQueue() == queueBeforeSwap);

    assert(game.getCurrentPiece().getRotation() == 0);
    assert(game.getCurrentPiece().getRow() == 0);
}

void testInitialScore()
{
    Game game(Board{}, PieceType::T);

    assert(game.getScore() == 0);
    assert(game.getLevel() == 1);
    assert(game.getTotalLines() == 0);

    game.update(0.875f);

    assert(game.getCurrentPiece().getRow() == 0);

    game.update(0.125f);

    assert(game.getCurrentPiece().getRow() == 1);
    assert(game.getScore() == 0);
}

void testDropScoring()
{
    Game game(Board{}, PieceType::T);

    game.update(0.26f, true);

    assert(game.getCurrentPiece().getRow() == 5);
    assert(game.getScore() == 5);

    const DropResult result = game.hardDrop();

    assert(result.dropDistance == 13);
    assert(result.clearedRows == 0);

    assert(game.getScore() == 31);
    assert(game.getTotalLines() == 0);
}

void testNaturalLockScoring()
{
    Board board;

    for (int row = 18; row <= 19; row++)
    {
        for (int col = 0; col < Board::WIDTH; col++)
        {
            if (col != 4 && col != 5)
                board.setCell(row, col, 1);
        }
    }

    Game game(board, PieceType::O);

    game.update(18.5f);

    assert(game.getScore() == 300);
    assert(game.getTotalLines() == 2);
    assert(game.getLevel() == 1);
}

void testFourLineScoring()
{
    Board board;

    for (int row = 16; row <= 19; row++)
    {
        for (int col = 0; col < Board::WIDTH; col++)
        {
            if (col != 5)
                board.setCell(row, col, 1);
        }
    }

    Game game(board, PieceType::I);

    const bool rotated = game.tryRotateClockwise();
    assert(rotated);

    const DropResult result = game.hardDrop();

    assert(result.dropDistance == 16);
    assert(result.clearedRows == 4);

    assert(game.getTotalLines() == 4);
    assert(game.getScore() == 832);
}

void testLockBeforeCooperativeWait()
{
    Game coop(GameMode::Cooperative);
    check(!coop.update(0.5f), "reported a lock while waiting");
    check(coop.enqueuePiece(PieceType::O), "could not select O");
    check(coop.update(18.75f), "lost lock event when queue emptied");
    check(coop.isWaitingForPiece(), "expected empty queue after lock");
    check(!coop.update(0.125f), "replayed previous lock");
}
}

int main()
{
    testLockBeforeCooperativeWait();
    testGravity();
    testLandingAndLock();
    testTimeAcrossSpawn();
    testMoveResetsTimer();
    testRotationResetsTimer();
    testFailedMoveKeepsTimer();
    testLockIndicator();
    testResetLimit();
    testLowerLandingRestoresBudget();
    testHardDropResetsGravity();
    testGameOverStopsTime();
    testSoftDrop();
    testHold();
    testInitialScore();
    testDropScoring();
    testNaturalLockScoring();
    testFourLineScoring();

    std::cout << "All game timing tests passed!\n";
    return 0;
}
