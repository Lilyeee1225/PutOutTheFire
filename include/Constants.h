#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string>

// 小編的四種回應。講義沒有教 enum，所以用整數常數。
const int ACTION_LIKE = 1;        // 按讚
const int ACTION_REPLY = 2;       // 回覆（要答題）
const int ACTION_IGNORE = 3;      // 忽略
const int ACTION_APOLOGIZE = 4;   // 道歉

// 回傳回應的中文名稱，例如 actionName(ACTION_LIKE) 回傳 "按讚"
std::string actionName(int action);

// 固定陣列的容量上限
const int MAX_QUESTIONS = 50;          // 題庫最多幾題
const int MAX_VOCAB = 100;             // 用語字典最多幾筆
const int MAX_ITEMS = 10;              // 小編最多帶幾個道具
const int MAX_NOTES = 50;              // 錯題本最多記幾題
const int MAX_COMMENTERS_PER_DAY = 5;  // 一天最多幾個網友

// 遊戲設定
const int COMMENTS_PER_DAY = 4;
const int ACTION_POINTS_PER_DAY = 3;
const int EASY_MAX_DIFFICULTY = 2;     // 前幾天只出比較簡單的題目，這是難度的上限（幾天見 MODE_EASY_DAYS）
const int MAX_DIFFICULTY = 3;          // 題目難度最高是 3

// 天數模式：玩家選 1、2、3，對應陣列的第 0、1、2 格
const int MAX_DAYS = 5;                // 最長的模式有幾天（陣列大小用）
const int DAY_MODE_COUNT = 3;
const int DEFAULT_DAY_MODE = 3;        // 舊存檔沒有記模式，當作 5 天
const std::string MODE_NAMES[DAY_MODE_COUNT] = { "試用期", "一般", "挑戰" };
const int MODE_DAYS[DAY_MODE_COUNT] = { 1, 3, 5 };
const int MODE_EASY_DAYS[DAY_MODE_COUNT] = { 1, 1, 2 };   // 前幾天只出簡單題

// 開局精神力，也是答對回復的上限：天數越多給越多（20／60／100）
int startHealthOf(int days);
// 神小編結局的形象門檻：天數越多門檻越高（12／16／20）
int goodEndingOf(int days);

// 數值規則（試玩版）。說明文字（StatInfo.cpp）也引用這些常數，改這裡說明會跟著變。
const int HEALTH_PER_DAY = 20;         // 開局精神力 = 這個數 × 天數
const int START_REPUTATION = 10;       // 公司開局形象
const int START_FOLLOWERS = 1000;      // 公司開局粉絲
const int START_MORALE = 50;           // 公司開局士氣
const int MAX_MORALE = 100;            // 士氣上限
const int FLAME_PER_STRESS = 12;       // 每則留言扣精神力 = 炎上值 ÷ 這個數 + 難度
const int HEAL_BASE = 1;               // 答對回復的精神力 = HEAL_BASE + HEAL_PER_DIFFICULTY × 難度
const int HEAL_PER_DIFFICULTY = 2;
const int FLAME_PER_PENALTY = 40;      // 答錯時，炎上值每滿這個數就多扣 1 點形象
const int FOLLOWERS_PER_REPUTATION = 50;  // 形象每 ±1，粉絲 ±50
const int MORALE_PER_REPUTATION = 2;      // 形象每 ±1，士氣 ±2
const int VOCAB_COST = 1;              // 查一次字典花的時間點數
const int START_HINT_CARDS = 2;        // 開局送的提示卡
const int GOOD_ENDING_PER_DAY = 2;     // 神小編門檻 = START_REPUTATION + 這個數 × 天數

#endif
