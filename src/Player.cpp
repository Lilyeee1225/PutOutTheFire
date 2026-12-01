#include "Player.h"
#include "Exceptions.h"
#include "Game.h"

// ---------- Player ----------

void Player::gainExperience(int amount) {
    // TODO（朵拉）：決定升級門檻，例如每 100 經驗升一級
    experience += amount;
}

void Player::attack(Character& target) {
    // 題目原本的空實作；實際邏輯在 SocialEditor::attack()
    (void)target;
}

// ---------- SocialEditor ----------

SocialEditor::SocialEditor(const std::string& n)
  : Player(n), pendingAction(Action::Ignore), actionPoints(0) {}

void SocialEditor::attack(Character& target) {
    // TODO（朵拉）：依 pendingAction 調整網友的炎上值，例如回應正確 target.changeHealth(-30)
    (void)target;
}

bool SocialEditor::spendActionPoints(int cost) {
    if (actionPoints < cost) {
        return false;
    }
    actionPoints -= cost;
    return true;
}

void SocialEditor::addItem(std::unique_ptr<Item> item) {
    items.push_back(std::move(item));
}

void SocialEditor::useItem(std::size_t index, Game& game) {
    if (index >= items.size()) {
        throw InvalidInputError("沒有第 " + std::to_string(index + 1) + " 個道具");
    }
    items[index]->use(game);
    items.erase(items.begin() + static_cast<long>(index));
}
