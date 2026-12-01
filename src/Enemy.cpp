#include "Enemy.h"
#include "Exceptions.h"

// ---------- Enemy ----------

void Enemy::attack(Character& target) {
    // 題目原本的空實作；實際邏輯在 Commenter::attack()
    (void)target;
}

// ---------- Commenter ----------

Commenter::Commenter(const Comment& c, int flame)
  : Enemy("網友 " + c.getId(), flame), comment(c) {}

void Commenter::attack(Character& target) {
    // TODO（朵拉）：留言對小編造成壓力，例如 target.changeHealth(-5)
    (void)target;
}

// ---------- 四種網友 ----------
// TODO（朵拉）：每種網友依「回應」回傳不同的 StatDelta，數值等蒂芬妮測試後再調

Fan::Fan(const Comment& c) : Commenter(c, 10) {}

StatDelta Fan::evaluate(Action a) const {
    (void)a;
    return StatDelta{};
}

Troll::Troll(const Comment& c) : Commenter(c, 40) {}

StatDelta Troll::evaluate(Action a) const {
    (void)a;
    return StatDelta{};
}

Memer::Memer(const Comment& c) : Commenter(c, 20) {}

StatDelta Memer::evaluate(Action a) const {
    (void)a;
    return StatDelta{};
}

Flamer::Flamer(const Comment& c) : Commenter(c, 80) {}

StatDelta Flamer::evaluate(Action a) const {
    (void)a;
    return StatDelta{};
}

// ---------- 工廠函式 ----------

std::unique_ptr<Commenter> createCommenter(const Comment& c) {
    switch (c.getType()) {
        case CommentType::Fan:    return std::make_unique<Fan>(c);
        case CommentType::Troll:  return std::make_unique<Troll>(c);
        case CommentType::Memer:  return std::make_unique<Memer>(c);
        case CommentType::Flamer: return std::make_unique<Flamer>(c);
    }
    throw ParseError("無法建立網友：" + c.getId());
}
