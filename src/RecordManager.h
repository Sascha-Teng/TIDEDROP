#pragma once

#include <vector>
#include <string>
#include <ctime>

#include "Game.h"

struct GameRecord
{
    GameMode mode;

    long long score;
    int level;
    int lines;

    std::time_t timestamp;
};

class RecordManager
{
private:
    std::vector<GameRecord> records;

    std::string filePath;

public:
    explicit RecordManager(const std::string& path);

    bool load();

    bool save() const;

    void addRecord(const GameRecord& record);

    std::vector<GameRecord> getTopRecords(GameMode mode) const;

    std::vector<GameRecord> getRecentRecords(GameMode mode) const;
};
