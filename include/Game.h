#ifndef GAME_H
#define GAME_H

#include "Comment.h"
#include "Company.h"
#include "Enemy.h"
#include "HintProvider.h"
#include "Item.h"
#include "Player.h"
#include "Repository.h"

#include <memory>
#include <string>
#include <vector>

// 遊戲流程，沿用題目提供的 Game。
// 必要修改：題目用 std::vector<Enemy>，存子類別會發生 object slicing（Troll 被切成 Enemy，
// 多型失效），所以改成 std::vector<std::unique_ptr<Commenter>>。
class Game {
private:
    static constexpr int kTotalDays = 5;
    static constexpr int kCommentsPerDay = 4;
    static constexpr int kActionPointsPerDay = 3;

    SocialEditor player;
    std::vector<std::unique_ptr<Commenter>> enemies;   // 當天的網友
    Company company;
    Repository<Comment> commentRepo;
    Repository<VocabCard> vocabRepo;
    LocalHint hintProvider;
    int day;
    const Comment* currentComment;                     // 正在處理的留言，給道具使用

public:
    explicit Game(const std::string& playerName);

    // 讀取 dataDir/comments.txt 與 dataDir/vocab.txt；失敗時例外往外丟給 main
    void loadData(const std::string& dataDir);

    // 主選單 → 新遊戲／讀檔 → 每日流程 → 結局
    void run();

    void addEnemy(std::unique_ptr<Commenter> enemy);
    void addItem(std::unique_ptr<Item> item);

    // 存檔／讀檔：天數、公司數值、錯題本
    void saveGame(const std::string& path) const;
    void loadGame(const std::string& path);

    // 給 Item::use() 使用
    const Comment* getCurrentComment() const { return currentComment; }
    const HintProvider& getHintProvider() const { return hintProvider; }
    const Repository<VocabCard>& getVocabRepo() const { return vocabRepo; }
    SocialEditor& getPlayer() { return player; }
    Company& getCompany() { return company; }

private:
    void playDay();
    void spawnCommenters();                 // 從題庫隨機抽 kCommentsPerDay 則，呼叫 createCommenter()
    StatDelta handleComment(Commenter& c);  // 一則留言的完整互動，回傳這則造成的變化
    Action askAction() const;               // 讀玩家輸入，錯誤時 throw InvalidInputError
    void printDailyReport(const StatDelta& total) const;
    bool isGameOver() const;
    void showEnding() const;
};

#endif
