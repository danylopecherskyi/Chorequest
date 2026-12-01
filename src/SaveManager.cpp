#include "SaveManager.h"
#include <fstream>
#include <memory>
#include <sstream>

namespace {
std::string escape(const std::string& s) {
    std::string o;
    for (char c : s) {
        if (c == '\\') o += "\\\\";
        else if (c == '|') o += "\\|";
        else if (c == '\n') o += "\\n";
        else o += c;
    }
    return o;
}

std::string unescape(const std::string& s) {
    std::string o;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            char n = s[++i];
            if (n == 'n') o += '\n';
            else o += n;
        } else o += s[i];
    }
    return o;
}
}

SaveManager::SaveManager(std::string path) : path_(std::move(path)) {}

bool SaveManager::save(const Player& player,
                       const QuestManager& quests,
                       const StreakTracker& streak) const {
    std::ofstream out(path_);
    if (!out) return false;

    out << "CHOREQUEST 1\n";
    out << "nickname=" << escape(player.nickname()) << "\n";
    out << "level=" << player.level() << "\n";
    out << "xp=" << player.xp() << "\n";
    out << "completed=" << player.completedQuests() << "\n";
    out << "streak=" << streak.currentStreak() << "\n";
    out << "hasLast=" << (streak.hasLastDate() ? 1 : 0) << "\n";
    out << "lastDate=" << StreakTracker::toString(streak.lastCompletion()) << "\n";
    out << "dailyDate=" << quests.dailyDate() << "\n";
    out << "questCount=" << quests.all().size() << "\n";
    for (const auto& q : quests.all()) {
        out << "Q|" << escape(q->id())
            << "|" << escape(q->title())
            << "|" << escape(q->description())
            << "|" << q->xpReward()
            << "|" << Quest::difficultyToString(q->difficulty())
            << "|" << (q->isDaily() ? 1 : 0)
            << "|" << (q->isCustom() ? 1 : 0)
            << "|" << (q->isCompletedToday() ? 1 : 0)
            << "\n";
    }
    return true;
}

bool SaveManager::load(Player& player,
                       QuestManager& quests,
                       StreakTracker& streak) const {
    std::ifstream in(path_);
    if (!in) return false;

    std::string line;
    if (!std::getline(in, line) || line.find("CHOREQUEST") == std::string::npos)
        return false;

    std::string nick = "Герой";
    int level = 1, xp = 0, completed = 0, st = 0, hasLast = 0;
    std::string lastDate, dailyDate;
    std::vector<std::shared_ptr<Quest>> loaded;

    auto afterEq = [](const std::string& s) {
        auto p = s.find('=');
        return p == std::string::npos ? std::string{} : s.substr(p + 1);
    };

    while (std::getline(in, line)) {
        if (line.rfind("nickname=", 0) == 0) nick = unescape(afterEq(line));
        else if (line.rfind("level=", 0) == 0) level = std::stoi(afterEq(line));
        else if (line.rfind("xp=", 0) == 0) xp = std::stoi(afterEq(line));
        else if (line.rfind("completed=", 0) == 0) completed = std::stoi(afterEq(line));
        else if (line.rfind("streak=", 0) == 0) st = std::stoi(afterEq(line));
        else if (line.rfind("hasLast=", 0) == 0) hasLast = std::stoi(afterEq(line));
        else if (line.rfind("lastDate=", 0) == 0) lastDate = afterEq(line);
        else if (line.rfind("dailyDate=", 0) == 0) dailyDate = afterEq(line);
        else if (line.rfind("Q|", 0) == 0) {
            std::vector<std::string> parts;
            std::string cur;
            for (size_t i = 2; i < line.size(); ++i) {
                if (line[i] == '\\' && i + 1 < line.size()) {
                    cur += line[i];
                    cur += line[++i];
                } else if (line[i] == '|') {
                    parts.push_back(unescape(cur));
                    cur.clear();
                } else cur += line[i];
            }
            parts.push_back(unescape(cur));
            if (parts.size() < 8) continue;
            auto q = std::make_shared<Quest>(
                parts[0], parts[1], parts[2],
                std::stoi(parts[3]),
                Quest::difficultyFromString(parts[4]),
                parts[5] == "1",
                parts[6] == "1");
            q->setCompletedToday(parts[7] == "1");
            loaded.push_back(q);
        }
    }

    player.loadState(nick, level, xp, completed);
    streak.load(st, lastDate, hasLast != 0);
    if (!loaded.empty())
        quests.replaceAll(std::move(loaded), dailyDate);
    else
        quests.setDailyDate(dailyDate);
    return true;
}
