#include "Player.h"
#include <algorithm>

Player::Player(std::string nickname) : nickname_(std::move(nickname)) {}

int Player::xpToNextLevel() const {
    // Формула: на рівень L потрібно 80 + 40*L XP (L=1 → 120, L=5 → 280 ...).
    return 80 + 40 * level_;
}

std::vector<int> Player::addXp(int amount) {
    std::vector<int> leveled;
    if (amount < 0) amount = 0;
    xp_ += amount;
    while (xp_ >= xpToNextLevel()) {
        xp_ -= xpToNextLevel();
        ++level_;
        leveled.push_back(level_);
    }
    return leveled;
}

void Player::loadState(std::string nickname, int level, int xp, int completed) {
    nickname_ = std::move(nickname);
    level_ = std::max(1, level);
    xp_ = std::max(0, xp);
    completedQuests_ = std::max(0, completed);
}
