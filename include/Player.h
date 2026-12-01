#ifndef PLAYER_H
#define PLAYER_H

#include "Character.h"
#include "Comment.h"
#include "Item.h"
#include "Notebook.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class Game;

// 玩家，沿用題目提供的 Player。
// 修改：level / experience 從 private 改成 protected，讓 SocialEditor 可以使用。
class Player : public Character {
protected:
    int level;
    int experience;

public:
    explicit Player(const std::string& n)
      : Character(n, 100), level(0), experience(0) {}

    int getLevel() const { return level; }
    int getExperience() const { return experience; }

    // 增加經驗值，滿了就升級
    void gainExperience(int amount);

    void attack(Character& target) override;
};

// 社群小編。health = 精神力，被網友留言攻擊會下降。
class SocialEditor : public Player {
private:
    Action pendingAction;      // 這回合選擇的回應
    int actionPoints;          // 每天固定的時間點數，查字典要花
    Notebook notebook;         // 錯題本
    std::vector<std::unique_ptr<Item>> items;

public:
    explicit SocialEditor(const std::string& n);

    void setAction(Action a) { pendingAction = a; }
    Action getAction() const { return pendingAction; }

    // 對網友做出 pendingAction：回應正確會降低對方的炎上值（health）
    void attack(Character& target) override;

    int getActionPoints() const { return actionPoints; }
    void resetActionPoints(int points) { actionPoints = points; }
    // 點數不夠回傳 false，不扣點
    bool spendActionPoints(int cost);

    Notebook& getNotebook() { return notebook; }
    const Notebook& getNotebook() const { return notebook; }

    void addItem(std::unique_ptr<Item> item);
    const std::vector<std::unique_ptr<Item>>& getItems() const { return items; }

    // 使用第 index 個道具後移除；index 超出範圍 throw InvalidInputError
    void useItem(std::size_t index, Game& game);
};

#endif
