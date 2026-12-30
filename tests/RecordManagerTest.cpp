#include "RecordManager.h"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace
{
    namespace fs = std::filesystem;
    constexpr GameMode CLASSIC = GameMode::Classic;
    constexpr GameMode COOP = GameMode::Cooperative;

    // Release 构建也保留检查，出错时打印行号和表达式。
    void check(bool ok, const char* expression, int line)
    {
        if (!ok)
            throw std::runtime_error("RecordManagerTest.cpp:" +
                std::to_string(line) + " failed: " + expression);
    }

    #define CHECK(expr) check((expr), #expr, __LINE__)

    // 在测试工作目录下创建独立目录，避免覆盖玩家的真实战绩。
    struct TestDirectory
    {
        fs::path path;

        TestDirectory()
        {
            const auto id = std::chrono::steady_clock::now().time_since_epoch().count();
            path = "record-test-" + std::to_string(id);
            CHECK(fs::create_directory(path));
        }

        ~TestDirectory()
        {
            std::error_code ignored;
            fs::remove_all(path, ignored);
        }
    };

    void checkRecord(const GameRecord& actual, const GameRecord& expected)
    {
        CHECK(actual.mode == expected.mode);
        CHECK(actual.score == expected.score);
        CHECK(actual.level == expected.level);
        CHECK(actual.lines == expected.lines);
        CHECK(actual.timestamp == expected.timestamp);
    }

    void testEmpty(const fs::path& dir)
    {
        RecordManager manager((dir / "empty.txt").string());
        CHECK(manager.getRecentRecords(CLASSIC).empty());
        CHECK(manager.getTopRecords(COOP).empty());
        CHECK(manager.save());
        manager.addRecord({CLASSIC, 10, 1, 0, 100});
        CHECK(manager.load());
        CHECK(manager.getRecentRecords(CLASSIC).empty());
    }

    void testModeAndOrder(const fs::path& dir)
    {
        RecordManager manager((dir / "order.txt").string());
        manager.addRecord({CLASSIC, 900, 1, 3, 100});
        manager.addRecord({COOP, 2000, 2, 10, 200});
        manager.addRecord({CLASSIC, 100, 1, 1, 300});

        const auto top = manager.getTopRecords(CLASSIC);
        CHECK(top.size() == 2);
        CHECK(top[0].score == 900);
        CHECK(top[1].score == 100);

        // 排行榜查询不能改变原始添加顺序。
        const auto recent = manager.getRecentRecords(CLASSIC);
        CHECK(recent.size() == 2);
        CHECK(recent[0].score == 100);
        CHECK(recent[1].score == 900);
        const auto coop = manager.getRecentRecords(COOP);
        CHECK(coop.size() == 1);
        CHECK(coop[0].score == 2000);
    }

    void testTieBreak(const fs::path& dir)
    {
        RecordManager manager((dir / "ties.txt").string());
        // 故意打乱时间戳，验证同分时确实按时间排序。
        manager.addRecord({COOP, 800, 1, 4, 200});
        manager.addRecord({COOP, 800, 1, 4, 300});
        manager.addRecord({COOP, 800, 1, 4, 100});
        const auto top = manager.getTopRecords(COOP);
        CHECK(top.size() == 3);
        CHECK(top[0].timestamp == 300);
        CHECK(top[1].timestamp == 200);
        CHECK(top[2].timestamp == 100);
    }

    void testLimit(const fs::path& dir)
    {
        RecordManager manager((dir / "limit.txt").string());
        for (int i = 0; i < 12; ++i)
        {
            manager.addRecord({CLASSIC, 1200 - 100 * i, 1, 0, 100 + i});
            manager.addRecord({COOP, 5000 + i, 1, 0, 200 + i});
        }
        const auto recent = manager.getRecentRecords(CLASSIC);
        const auto top = manager.getTopRecords(CLASSIC);
        CHECK(recent.size() == 10);
        CHECK(top.size() == 10);
        for (int i = 0; i < 10; ++i)
        {
            CHECK(recent[i].score == 100 + 100 * i);
            CHECK(top[i].score == 1200 - 100 * i);
        }
    }

    void testRoundTrip(const fs::path& dir)
    {
        const std::string path = (dir / "roundtrip.txt").string();
        const GameRecord first{CLASSIC, 18160, 5, 48, 1798500000};
        const GameRecord second{COOP, 5000000000LL, 8, 73, 1798502400};
        RecordManager writer(path);
        writer.addRecord(first);
        writer.addRecord(second);
        CHECK(writer.save());

        // 用全新对象模拟重启，优先验证双人模式不会被读成经典模式。
        RecordManager reader(path);
        CHECK(reader.load());
        const auto coop = reader.getRecentRecords(COOP);
        CHECK(coop.size() == 1);
        checkRecord(coop[0], second);
        const auto classic = reader.getRecentRecords(CLASSIC);
        CHECK(classic.size() == 1);
        checkRecord(classic[0], first);
    }

    void testRepeatedSaveAndLoad(const fs::path& dir)
    {
        RecordManager manager((dir / "repeat.txt").string());
        manager.addRecord({CLASSIC, 100, 1, 0, 100});
        CHECK(manager.save());
        manager.addRecord({CLASSIC, 200, 1, 1, 200});
        CHECK(manager.save());
        CHECK(manager.load());
        CHECK(manager.load());
        const auto recent = manager.getRecentRecords(CLASSIC);
        CHECK(recent.size() == 2);
        CHECK(recent[0].score == 200);
        CHECK(recent[1].score == 100);
    }

    void testMalformedRows(const fs::path& dir)
    {
        const std::string path = (dir / "mixed.txt").string();
        std::ofstream file(path);
        file << "0 100 1 1 100\n"
             << "hello world\n\n"
             << "0 100 1\n"
             << "9 100 1 0 200\n"
             << "0 -1 1 0 200\n"
             << "0 100 0 0 200\n"
             << "0 100 1 -1 200\n"
             << "0 100 1 0 -1\n"
             << "1 300 1 2 300";  // 最后一行没有换行符
        file.close();
        CHECK(!file.fail());

        RecordManager manager(path);
        CHECK(manager.load());
        const auto classic = manager.getRecentRecords(CLASSIC);
        const auto coop = manager.getRecentRecords(COOP);
        CHECK(classic.size() == 1);
        CHECK(coop.size() == 1);
        CHECK(classic[0].score == 100);
        CHECK(coop[0].score == 300);
    }

    void testFileErrors(const fs::path& dir)
    {
        RecordManager manager((dir / "missing" / "records.txt").string());
        manager.addRecord({COOP, 500, 1, 2, 200});
        CHECK(!manager.load());
        const auto recent = manager.getRecentRecords(COOP);
        CHECK(recent.size() == 1);
        CHECK(recent[0].score == 500);
        CHECK(!manager.save());
    }
}

int main()
{
    try
    {
        TestDirectory dir;
        testEmpty(dir.path);
        testModeAndOrder(dir.path);
        testTieBreak(dir.path);
        testLimit(dir.path);
        testRoundTrip(dir.path);
        testRepeatedSaveAndLoad(dir.path);
        testMalformedRows(dir.path);
        testFileErrors(dir.path);
        std::cout << "All record manager tests passed!\n";
        return EXIT_SUCCESS;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
