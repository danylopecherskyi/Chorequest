#pragma once
#include "Player.h"
#include "QuestManager.h"
#include "StreakTracker.h"
#include <string>

class SaveManager {
public:
    explicit SaveManager(std::string path = "chorequest_save.txt");

    bool save(const Player& player,
              const QuestManager& quests,
              const StreakTracker& streak) const;

    bool load(Player& player,
              QuestManager& quests,
              StreakTracker& streak) const;

    const std::string& path() const { return path_; }

private:
    std::string path_;
};
