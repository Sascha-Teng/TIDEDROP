#include "Game.h"

#include <cstdlib>
#include <iostream>

namespace
{
// 这组测试约定初始重力间隔 1 秒，锁定延迟 0.5 秒，触地调整上限 15 次。
// 使用二进制能精确表示的时间值，避免把舍入误差当成逻辑错误。
// 和 assert 不同，check 在 Release 构建中也会执行。
void check(bool passed, const char* message)
{
    if (!passed)
    {
        std::cerr << "GameTimingTest failed: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

// T 从第 0 行出生。未旋转时，定位点在第 18 行便会接触空棋盘底部。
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
    game.update(0.5f); // 0.25 秒用于下落，另外 0.25 秒用于触地计时
    check(game.getCurrentPiece().getRow() == 18, "wrong landing row");
    check(game.getBoard().isEmpty(19, 3), "counted airborne time toward lock");

    game.update(0.125f);
    check(game.getBoard().isEmpty(19, 3), "locked before 0.5 seconds");
    game.update(0.125f);
    check(game.getBoard().getCell(19, 3) == 3, "T did not lock at 0.5 seconds");
    check(game.getCurrentPiece().getRow() == 0, "next piece did not spawn");
}

void testTimeAcrossSpawn()
{
    Game game(Board{}, PieceType::T);
    game.update(19.25f); // 18.5 秒锁定，剩余 0.75 秒应交给下一块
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
    // 旋转后定位点上移，但方块仍接触地面。检查它实际占用的四个格子。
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

// 每次横移后都推进一小段时间，模拟不同帧的输入。偶数次后回到原列。
void moveBackAndForth(Game& game, int count)
{
    for (int i = 0; i < count; ++i)
    {
        const int direction = (i % 2 == 0) ? -1 : 1;
        check(game.tryMove(0, direction), "alternating move failed");
        game.update(0.0625f);
    }
}

void testResetLimit()
{
    Game game(Board{}, PieceType::T);
    game.update(18.0f);
    moveBackAndForth(game, 14);
    check(game.getBoard().isEmpty(19, 3), "locked before adjustment 15");
    check(game.tryMove(0, -1), "adjustment 15 rejected");
    game.update(0.0625f); // 让 update 检查上限，远小于正常锁定延迟
    check(game.getBoard().getCell(19, 2) == 3, "adjustment 15 did not lock");
}

void testLowerLandingRestoresBudget()
{
    Board board;
    board.setCell(19, 3, 1); // 单格平台，T 在第 17 行落地
    Game game(board, PieceType::T);
    game.update(17.0f);
    check(game.getCurrentPiece().getRow() == 17, "wrong platform landing row");
    moveBackAndForth(game, 14);
    check(game.getBoard().isEmpty(18, 3), "locked on platform too early");

    // 第 15 次向右，底边从第 3~5 列移到第 4~6 列，刚好离开平台。
    check(game.tryMove(0, 1), "could not leave platform");
    game.update(0.75f);
    check(game.getCurrentPiece().getRow() == 17, "locked while airborne");
    game.update(0.375f); // 再下落一行，触地时间 0.125 秒
    check(game.getCurrentPiece().getRow() == 18, "new lowest row not reached");
    check(game.getBoard().isEmpty(19, 4), "old adjustment limit carried over");

    // 在新高度再调整一次。如果剩余次数没有恢复，这里就会提前锁定。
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
    // 在出生位置下方放一格支撑。T 锁定后占据 (1,4)，七种下一块均与它重叠。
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
} // namespace

int main()
{
    testGravity();
    testLandingAndLock();
    testTimeAcrossSpawn();
    testMoveResetsTimer();
    testRotationResetsTimer();
    testFailedMoveKeepsTimer();
    testResetLimit();
    testLowerLandingRestoresBudget();
    testHardDropResetsGravity();
    testGameOverStopsTime();
    testSoftDrop();

    std::cout << "All 11 game timing tests passed!\n";
    return 0;
}
