#include "RecordManager.h"

#include <algorithm>
#include <fstream>
#include <sstream>

RecordManager::RecordManager(const std::string& path)
    : filePath(path)
{
}

void RecordManager::addRecord(const GameRecord& record)
{
    records.push_back(record);
}

std::vector<GameRecord> RecordManager::getRecentRecords(
    GameMode mode) const
{
    std::vector<GameRecord> ret;
    for (auto it = records.rbegin(); it != records.rend(); ++it)
    {
        if (it->mode == mode)
            ret.push_back(*it);

        if (ret.size() == 10)
            break;
    }
    return ret;
}

std::vector<GameRecord> RecordManager::getTopRecords(
    GameMode mode) const
{
    std::vector<GameRecord> ret;

    for (auto it = records.rbegin(); it != records.rend(); ++it)
    {
        if (it->mode == mode)
            ret.push_back(*it);
    }

    std::sort(ret.begin(), ret.end(),
        [](const GameRecord& a, const GameRecord& b)
        {
            if (a.score != b.score)
                return a.score > b.score;

            return a.timestamp > b.timestamp;
        });

    if (ret.size() > 10) ret.resize(10);

    return ret;
}

bool RecordManager::save() const
{
    std::ofstream file(filePath);

    if (!file.is_open())
        return false;

    for (const GameRecord& record : records)
    {
        file << static_cast<int>(record.mode) << ' ' << record.score << ' ' << record.level
            << ' ' << record.lines << ' ' << record.timestamp << '\n';
    }

    file.close();

    return !file.fail();
}

bool RecordManager::load()
{
    std::ifstream file(filePath);

    if (!file.is_open())
        return false;

    std::vector<GameRecord> loadedRecords;
    std::string line;

    while (std::getline(file, line))
    {
        std::istringstream iss(line);

        int mode;
        GameRecord record{};

        if (!(iss >> mode >> record.score >> record.level >> record.lines >> record.timestamp))
            continue;
        if (mode != 0 && mode != 1) continue;
        if (record.score < 0 ||
            record.level < 1 ||
            record.lines < 0 ||
            record.timestamp < 0)
        {
            continue;
        }
        std::string extra;

        if (iss >> extra)
            continue;

        record.mode = static_cast<GameMode>(mode);
        loadedRecords.push_back(record);
    }

    if (file.bad())
        return false;

    records.swap(loadedRecords);

    return true;
}
