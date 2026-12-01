#ifndef ENEMY_H
#define ENEMY_H

#include "Character.h"
#include "Comment.h"
#include "Company.h"

#include <memory>
#include <string>

// 敵人，沿用題目提供的 Enemy。
class Enemy : public Character {
public:
    Enemy(const std::string& n, int hp)
      : Character(n, hp) {}

    void attack(Character& target) override;
};

// 網友（抽象）。health = 炎上值，小編回應正確會下降。
// 四種網友共用留言資料，只有 evaluate() 的判定邏輯不同。
class Commenter : public Enemy {
protected:
    Comment comment;

public:
    Commenter(const Comment& c, int flame);

    const Comment& getComment() const { return comment; }
    bool isCorrect(Action a) const { return a == comment.getCorrectAction(); }

    // 發出留言，對小編造成壓力（降低精神力）
    void attack(Character& target) override;

    // 判定小編的回應，回傳公司數值的變化
    virtual StatDelta evaluate(Action a) const = 0;
};

// 真心稱讚：按讚或回覆加分，道歉會被當成怪公司
class Fan : public Commenter {
public:
    explicit Fan(const Comment& c);
    StatDelta evaluate(Action a) const override;
};

// 反諷酸民：當成稱讚去按讚會被截圖，扣很多分
class Troll : public Commenter {
public:
    explicit Troll(const Comment& c);
    StatDelta evaluate(Action a) const override;
};

// 玩梗：要接得住梗，忽略沒事，道歉很尷尬
class Memer : public Commenter {
public:
    explicit Memer(const Comment& c);
    StatDelta evaluate(Action a) const override;
};

// 炎上引爆者：要即時道歉，忽略會延燒
class Flamer : public Commenter {
public:
    explicit Flamer(const Comment& c);
    StatDelta evaluate(Action a) const override;
};

// 依留言類型建立對應的網友物件（Game 只需要處理 Commenter*）
std::unique_ptr<Commenter> createCommenter(const Comment& c);

#endif
