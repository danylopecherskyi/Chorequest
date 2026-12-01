#pragma once
#include <string>
#include <vector>

class Player {
public:
    explicit Player(std::string nickname = "Герой");

    const std::string& nickname() const { return nickname_; }
    int level() const { return level_; }
    int xp() const { return xp_; }
    int completedQuests() const { return completedQuests_; }
    void setNickname(std::string n) { nickname_ = std::move(n); }

    // Скільки XP треба набрати на поточному рівні, щоб піднятися вище.
    int xpToNextLevel() const;

    // Додає XP, піднімає рівні. Повертає список нових рівнів (для бонусів).
    std::vector<int> addXp(int amount);

    void incrementCompletedQuests() { ++completedQuests_; }

    // Для завантаження збереження.
    void loadState(std::string nickname, int level, int xp, int completed);

private:
    std::string nickname_;
    int level_ = 1;
    int xp_ = 0;
    int completedQuests_ = 0;
};
