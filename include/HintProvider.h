#ifndef HINT_PROVIDER_H
#define HINT_PROVIDER_H

#include <string>

class Comment;

// 提示策略（抽象）。之後若要加 ClaudeHint（串 API），只要再繼承一個子類別。
class HintProvider {
public:
    virtual ~HintProvider() = default;
    virtual std::string getHint(const Comment& comment) const = 0;
};

// 使用 comments.txt 裡預先寫好的「提示」欄
class LocalHint : public HintProvider {
public:
    std::string getHint(const Comment& comment) const override;
};

#endif
