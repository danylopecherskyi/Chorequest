#pragma once
#include <string>

// Складність квесту впливає лише на відображення; XP задається окремо.
enum class Difficulty { Easy, Medium, Hard };

class Quest {
public:
    Quest() = default;
    Quest(std::string id,
          std::string title,
          std::string description,
          int xpReward,
          Difficulty difficulty,
          bool isDaily = false,
          bool isCustom = false);

    const std::string& id() const { return id_; }
    const std::string& title() const { return title_; }
    const std::string& description() const { return description_; }
    int xpReward() const { return xpReward_; }
    Difficulty difficulty() const { return difficulty_; }
    bool isDaily() const { return isDaily_; }
    bool isCustom() const { return isCustom_; }
    bool isCompletedToday() const { return completedToday_; }

    void setDaily(bool v) { isDaily_ = v; }
    void setCompletedToday(bool v) { completedToday_ = v; }

    static std::string difficultyToString(Difficulty d);
    static Difficulty difficultyFromString(const std::string& s);

private:
    std::string id_;
    std::string title_;
    std::string description_;
    int xpReward_ = 10;
    Difficulty difficulty_ = Difficulty::Easy;
    bool isDaily_ = false;
    bool isCustom_ = false;
    bool completedToday_ = false;
};
