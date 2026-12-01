#include "Comment.h"
#include "Exceptions.h"
#include "Repository.h"

Comment::Comment(const std::string& id, CommentType type, const std::string& text,
                 const std::string& keyword, Action correctAction, const std::string& hint)
  : id(id), type(type), text(text), keyword(keyword),
    correctAction(correctAction), hint(hint) {}

CommentType parseCommentType(const std::string& s) {
    // TODO（莉莉）："Fan" / "Troll" / "Memer" / "Flamer" → 對應的 CommentType，其他 throw ParseError
    throw ParseError("未知的留言類型：" + s);
}

Action parseAction(const std::string& s) {
    // TODO（莉莉）："按讚" / "回覆" / "忽略" / "道歉" → 對應的 Action，其他 throw ParseError
    throw ParseError("未知的回應：" + s);
}

std::string toString(Action a) {
    switch (a) {
        case Action::Like:      return "按讚";
        case Action::Reply:     return "回覆";
        case Action::Ignore:    return "忽略";
        case Action::Apologize: return "道歉";
    }
    return "";
}

Comment Comment::fromLine(const std::string& line) {
    // TODO（莉莉）：
    // 1. splitLine(line, '|') 切成 6 欄，數量不對 throw ParseError
    // 2. 用 parseCommentType()、parseAction() 轉換第 2、5 欄
    // 3. return Comment(...)
    throw ParseError("Comment::fromLine 尚未實作：" + line);
}
