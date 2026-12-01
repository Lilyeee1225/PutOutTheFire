#include "Item.h"
#include "Exceptions.h"
#include "Game.h"
#include "Repository.h"

#include <iostream>

VocabCard::VocabCard(const std::string& term, const std::string& meaning)
  : Item("用語卡：" + term), term(term), meaning(meaning) {}

VocabCard VocabCard::fromLine(const std::string& line) {
    // TODO（莉莉）：splitLine(line, '|') 切成 2 欄（用語|意思），數量不對 throw ParseError
    throw ParseError("VocabCard::fromLine 尚未實作：" + line);
}

void VocabCard::use(Game& game) {
    // TODO（莉莉）：印出用語與意思
    (void)game;
}

HintCard::HintCard() : Item("提示卡") {}

void HintCard::use(Game& game) {
    // TODO（莉莉）：
    // const Comment* c = game.getCurrentComment();
    // c 為 nullptr 時 throw InvalidInputError（沒有留言時不能用）
    // 否則印出 game.getHintProvider().getHint(*c)
    (void)game;
}
