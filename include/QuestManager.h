#pragma once
#include "Quest.h"
#include <memory>
#include <string>
#include <vector>

class QuestManager {
public:
    QuestManager();

    void ensureDailyQuestsForToday(const std::string& todayIso);

    const std::vector<std::shared_ptr<Quest>>& all() const { return quests_; }
    std::shared_ptr<Quest> findById(const std::string& id) const;
    std::vector<std::shared_ptr<Quest>> available() const; // не виконані сьогодні

    void addCustomQuest(const std::string& title,
                        const std::string& description,
                        int xp,
                        Difficulty d);

    std::string dailyDate() const { return dailyDate_; }
    void setDailyDate(std::string d) { dailyDate_ = std::move(d); }

    void replaceAll(std::vector<std::shared_ptr<Quest>> q, std::string dailyDate);

private:
    void seedBuiltIn();
    void pickDaily(const std::string& todayIso);

    std::vector<std::shared_ptr<Quest>> quests_;
    std::string dailyDate_;
    int nextCustomId_ = 1;
};
