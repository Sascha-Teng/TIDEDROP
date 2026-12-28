#include "Game.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <set>

namespace
{
    // Release 构建也会运行检查，失败时给出源代码行号。
    void check(bool ok, const char* expression, int line)
    {
        if (!ok)
        {
            std::cerr << "CooperativeModeTest.cpp:" << line
                      << " failed: " << expression << '\n';
            std::exit(EXIT_FAILURE);
        }
    }

    #define CHECK(expr) check((expr), #expr, __LINE__)

    bool near(float actual, float expected)
    {
        return std::fabs(actual - expected) < 0.0001f;
    }

    void testClassicMode()
    {
        Game game;
        CHECK(game.getMode() == GameMode::Classic);
        CHECK(!game.isWaitingForPiece());
        const auto before = game.getNextQueue();
        CHECK(before.size() == 5);
        CHECK(!game.enqueuePiece(PieceType::I));
        CHECK(game.getNextQueue() == before);
        game.hardDrop();
        CHECK(game.getCurrentPiece().getType() == before.front());
        CHECK(game.getNextQueue().size() == 5);
    }

    void testWaitingBlocksActions()
    {
        Game game(GameMode::Cooperative);
        CHECK(game.getMode() == GameMode::Cooperative);
        CHECK(game.isWaitingForPiece());
        CHECK(game.getNextQueue().empty());
        CHECK(near(game.getWaitTimeRemaining(), 1.45f));
        CHECK(!game.tryMove(1, 0));
        CHECK(!game.tryRotateClockwise());
        CHECK(!game.tryRotateCounterClockwise());
        CHECK(!game.tryHold());
        const auto drop = game.hardDrop();
        CHECK(drop.dropDistance == 0 && drop.clearedRows == 0);
        game.update(0.8f, true);
        CHECK(near(game.getWaitTimeRemaining(), 0.65f));
        CHECK(game.getScore() == 0);
    }

    void testManualSpawnAndEmptyQueue()
    {
        Game game(GameMode::Cooperative);
        game.update(0.8f);
        CHECK(game.enqueuePiece(PieceType::T));
        game.update(0.01f);
        CHECK(!game.isWaitingForPiece());
        CHECK(game.getCurrentPiece().getType() == PieceType::T);
        CHECK(game.getNextQueue().empty());
        CHECK(near(game.getWaitTimeRemaining(), 0.0f));

        // 最后一块锁定后，没有可供读取的 currentPiece。
        const auto result = game.hardDrop();
        CHECK(result.dropDistance == 18);
        CHECK(game.getScore() == 36);
        CHECK(!game.isGameOver());
        CHECK(game.isWaitingForPiece());
        CHECK(near(game.getWaitTimeRemaining(), 1.45f));
        CHECK(game.enqueuePiece(PieceType::O));
        game.update(0.01f);
        CHECK(game.getCurrentPiece().getType() == PieceType::O);
        CHECK(game.getCurrentPiece().getRow() == 0);
    }

    void testTimeoutAndRemainingTime()
    {
        Game game(GameMode::Cooperative);
        game.update(1.44f);
        CHECK(game.isWaitingForPiece());
        game.update(game.getWaitTimeRemaining());
        CHECK(!game.isWaitingForPiece());
        CHECK(game.getCurrentPiece().getRow() == 0);
        CHECK(game.getNextQueue().empty());

        // 2.5 秒中等待占 1.45 秒，剩余 1.05 秒应让新方块下落一格。
        Game other(GameMode::Cooperative);
        other.update(2.5f);
        CHECK(!other.isWaitingForPiece());
        CHECK(other.getCurrentPiece().getRow() == 1);
        CHECK(other.getScore() == 0);
    }

    void testCapacityAndOrder()
    {
        Game game(GameMode::Cooperative);
        CHECK(game.enqueuePiece(PieceType::I));
        CHECK(!game.enqueuePiece(PieceType::I));
        CHECK(game.enqueuePiece(PieceType::O));
        CHECK(game.enqueuePiece(PieceType::T));
        CHECK(game.enqueuePiece(PieceType::S));
        CHECK(game.enqueuePiece(PieceType::Z));
        const auto full = game.getNextQueue();
        CHECK(full.size() == 5);
        CHECK(!game.enqueuePiece(PieceType::J));
        CHECK(game.getNextQueue() == full);

        game.update(0.01f);
        CHECK(game.getCurrentPiece().getType() == PieceType::I);
        CHECK(game.getNextQueue().size() == 4);
        // 上次队满时提交失败，J 应仍在袋中。
        CHECK(game.enqueuePiece(PieceType::J));
        CHECK(game.getNextQueue().back() == PieceType::J);
        game.hardDrop();
        CHECK(game.getCurrentPiece().getType() == PieceType::O);
        CHECK(game.getNextQueue().front() == PieceType::T);
    }

    void testSharedBag()
    {
        Game game(GameMode::Cooperative);
        CHECK(game.enqueuePiece(PieceType::T));
        game.update(0.01f);
        std::set<PieceType> seen{game.getCurrentPiece().getType()};
        // 一块手选，六块超时随机取出，七块应各不相同。
        for (int i = 0; i < 6; ++i)
        {
            game.hardDrop();
            CHECK(game.isWaitingForPiece());
            game.update(1.45f);
            CHECK(!game.isGameOver());
            CHECK(!game.isWaitingForPiece());
            CHECK(seen.insert(game.getCurrentPiece().getType()).second);
        }
        CHECK(seen.size() == 7);
        // 跨袋允许连续两块相同。
        CHECK(game.enqueuePiece(game.getCurrentPiece().getType()));
    }

    void testHoldWhileQueueEmpty()
    {
        Game game(GameMode::Cooperative);
        CHECK(game.enqueuePiece(PieceType::T));
        game.update(0.01f);
        CHECK(game.tryHold());
        CHECK(game.getHoldPiece() == PieceType::T);
        CHECK(game.isWaitingForPiece());
        CHECK(!game.canHold());
        CHECK(game.enqueuePiece(PieceType::I));
        game.update(0.01f);
        CHECK(game.getCurrentPiece().getType() == PieceType::I);
        CHECK(!game.tryHold());

        CHECK(game.enqueuePiece(PieceType::O));
        CHECK(game.enqueuePiece(PieceType::S));
        game.hardDrop();
        CHECK(game.canHold());
        const auto before = game.getNextQueue();
        CHECK(game.tryHold());
        CHECK(game.getCurrentPiece().getType() == PieceType::T);
        CHECK(game.getHoldPiece() == PieceType::O);
        CHECK(game.getNextQueue() == before);
    }

    void testNaturalLockStartsWaiting()
    {
        Game game(GameMode::Cooperative);
        CHECK(game.enqueuePiece(PieceType::O));
        // 18 秒下落，0.5 秒锁定，最后 0.25 秒属于下一轮等待。
        game.update(18.75f);
        CHECK(game.isWaitingForPiece());
        CHECK(near(game.getWaitTimeRemaining(), 1.2f));
        CHECK(!game.getBoard().isEmpty(19, 4));
        CHECK(game.getScore() == 0);
    }
}

int main()
{
    testClassicMode();
    testWaitingBlocksActions();
    testManualSpawnAndEmptyQueue();
    testTimeoutAndRemainingTime();
    testCapacityAndOrder();
    testSharedBag();
    testHoldWhileQueueEmpty();
    testNaturalLockStartsWaiting();

    std::cout << "All cooperative mode tests passed!\n";
    return EXIT_SUCCESS;
}
