#include "QuestManager.h"
#include <algorithm>
#include <random>
#include <sstream>

QuestManager::QuestManager() {
    seedBuiltIn();
}

void QuestManager::seedBuiltIn() {
    auto add = [&](const char* id, const char* t, const char* d, int xp, Difficulty diff) {
        quests_.push_back(std::make_shared<Quest>(id, t, d, xp, diff, false, false));
    };

    add("q1", "Прибрати кімнату", "Застели ліжко, прибери речі з підлоги, протрі поверхні.", 40, Difficulty::Medium);
    add("q2", "Помити посуд", "Раковина порожня, посуд сушиться.", 25, Difficulty::Easy);
    add("q3", "Вийти на прогулянку", "Мінімум 20 хвилин на вулиці.", 35, Difficulty::Easy);
    add("q4", "Зробити зарядку", "10+ хвилин розминки / тренування.", 30, Difficulty::Easy);
    add("q5", "Попрати білизну", "Завантаж пралку або розвішай чисте.", 35, Difficulty::Medium);
    add("q6", "Винести сміття", "Пакети винесені, нові пакети в відрі.", 15, Difficulty::Easy);
    add("q7", "Приготувати їжу", "Повноцінна домашня страва, не снек.", 50, Difficulty::Medium);
    add("q8", "Полити квіти", "Усі домашні рослини политі за потреби.", 15, Difficulty::Easy);
    add("q9", "Протерти пил", "Полиці / техніка без видимого пилу.", 30, Difficulty::Medium);
    add("q10", "Генеральне прибирання ванної", "Раковина, унітаз, підлога, дзеркало.", 70, Difficulty::Hard);
    add("q11", "30 хвилин без телефону", "Таймер. Замість стрічки — реальна справа.", 40, Difficulty::Medium);
    add("q12", "Розібрати завал на столі", "Робоча поверхня вільна.", 45, Difficulty::Hard);
}

void QuestManager::ensureDailyQuestsForToday(const std::string& todayIso) {
    if (dailyDate_ == todayIso) return;
    pickDaily(todayIso);
}

void QuestManager::pickDaily(const std::string& todayIso) {
    dailyDate_ = todayIso;
    for (auto& q : quests_) {
        q->setDaily(false);
        q->setCompletedToday(false);
    }

    std::vector<std::shared_ptr<Quest>> pool;
    for (auto& q : quests_) {
        if (!q->isCustom()) pool.push_back(q);
    }
    if (pool.empty()) return;

    // Детермінований RNG від дати — одні й ті самі щоденні протягом дня.
    std::seed_seq seed(todayIso.begin(), todayIso.end());
    std::mt19937 rng(seed);
    std::shuffle(pool.begin(), pool.end(), rng);

    const int n = std::min(3, static_cast<int>(pool.size()));
    for (int i = 0; i < n; ++i)
        pool[i]->setDaily(true);
}

std::shared_ptr<Quest> QuestManager::findById(const std::string& id) const {
    for (const auto& q : quests_)
        if (q->id() == id) return q;
    return nullptr;
}

std::vector<std::shared_ptr<Quest>> QuestManager::available() const {
    std::vector<std::shared_ptr<Quest>> out;
    for (const auto& q : quests_)
        if (!q->isCompletedToday()) out.push_back(q);
    return out;
}

void QuestManager::addCustomQuest(const std::string& title,
                                 const std::string& description,
                                 int xp,
                                 Difficulty d) {
    std::ostringstream id;
    id << "custom_" << nextCustomId_++;
    quests_.push_back(std::make_shared<Quest>(
        id.str(), title, description, std::max(5, xp), d, false, true));
}

void QuestManager::replaceAll(std::vector<std::shared_ptr<Quest>> q, std::string dailyDate) {
    quests_ = std::move(q);
    dailyDate_ = std::move(dailyDate);
    nextCustomId_ = 1;
    for (const auto& item : quests_) {
        if (item->isCustom() && item->id().rfind("custom_", 0) == 0) {
            try {
                int n = std::stoi(item->id().substr(7));
                if (n >= nextCustomId_) nextCustomId_ = n + 1;
            } catch (...) {}
        }
    }
}
