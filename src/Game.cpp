#include "Game.h"
#include "Exceptions.h"

#include <iostream>

Game::Game(const std::string& playerName)
  : player(playerName), company(), day(1), currentComment(nullptr) {}

void Game::loadData(const std::string& dataDir) {
    commentRepo.loadFromFile(dataDir + "/comments.txt");
    vocabRepo.loadFromFile(dataDir + "/vocab.txt");
}

void Game::run() {
    // TODO（朵拉）：
    // 1. 主選單：新遊戲／讀檔（讀檔失敗就 catch，改開新遊戲）
    // 2. while (!isGameOver()) { playDay(); ++day; }
    // 3. showEnding()
    std::cout << "PutOutTheFire 骨架已就緒，遊戲流程尚未實作。\n";
}

void Game::addEnemy(std::unique_ptr<Commenter> enemy) {
    enemies.push_back(std::move(enemy));
}

void Game::addItem(std::unique_ptr<Item> item) {
    player.addItem(std::move(item));
}

void Game::saveGame(const std::string& path) const {
    // TODO（莉莉）：寫入 day、公司三個數值、錯題本；開檔失敗 throw FileOpenError
    (void)path;
}

void Game::loadGame(const std::string& path) {
    // TODO（莉莉）：讀回 saveGame() 寫的格式；開檔失敗 throw FileOpenError，格式錯誤 throw ParseError
    (void)path;
}

void Game::playDay() {
    // TODO（朵拉）：
    // player.resetActionPoints(kActionPointsPerDay);
    // spawnCommenters();
    // StatDelta total;
    // for (auto& c : enemies) total += handleComment(*c);
    // printDailyReport(total);
}

void Game::spawnCommenters() {
    // TODO（朵拉）：清空 enemies，從 commentRepo.getAll() 隨機抽 kCommentsPerDay 則，
    //              每則 addEnemy(createCommenter(comment))
}

StatDelta Game::handleComment(Commenter& c) {
    // TODO（朵拉）：
    // currentComment = &c.getComment();
    // c.attack(player);                     // 留言造成壓力
    // 顯示選單：查字典（1 點）／用道具／回應
    // Action a = askAction();                // catch InvalidInputError 後重問
    // player.setAction(a);
    // StatDelta d = c.evaluate(a);           // 多型：不用判斷是哪種網友
    // company += d;
    // player.attack(c);
    // if (!c.isCorrect(a)) player.getNotebook().add(c.getComment().getKeyword());
    // currentComment = nullptr;
    // return d;
    (void)c;
    return StatDelta{};
}

Action Game::askAction() const {
    // TODO（朵拉）：讀 1–4，其他 throw InvalidInputError
    return Action::Ignore;
}

void Game::printDailyReport(const StatDelta& total) const {
    // TODO（蒂芬妮寫文案、朵拉接上）：用 corporate 口吻輸出當天日報
    std::cout << "第 " << day << " 天日報：" << total << '\n'
              << "公司現況：" << company << '\n';
}

bool Game::isGameOver() const {
    return company.isBankrupt() || day > kTotalDays;
}

void Game::showEnding() const {
    // TODO（朵拉）：形象 <= 0 → 炎上倒閉；撐過 5 天 → 依數值給不同結局
}
