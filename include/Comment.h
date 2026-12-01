#ifndef COMMENT_H
#define COMMENT_H

#include <string>

// 網友類型，對應 comments.txt 的「類型」欄
enum class CommentType { Fan, Troll, Memer, Flamer };

// 小編可以做的回應，對應 comments.txt 的「正確回應」欄
enum class Action { Like, Reply, Ignore, Apologize };

// 字串 ↔ enum 轉換；名稱不認得時 throw ParseError
CommentType parseCommentType(const std::string& s);   // "Fan" / "Troll" / "Memer" / "Flamer"
Action parseAction(const std::string& s);             // "按讚" / "回覆" / "忽略" / "道歉"
std::string toString(Action a);

// 題庫中的一則留言（純資料，不含判定邏輯）。
// comments.txt 一行格式：id|類型|留言|關鍵用語|正確回應|提示
class Comment {
private:
    std::string id;
    CommentType type;
    std::string text;
    std::string keyword;
    Action correctAction;
    std::string hint;

public:
    Comment(const std::string& id, CommentType type, const std::string& text,
            const std::string& keyword, Action correctAction, const std::string& hint);

    // 給 Repository<Comment> 使用：解析一行，格式錯誤時 throw ParseError
    static Comment fromLine(const std::string& line);

    // 給 Repository<Comment> 依 key 查找
    const std::string& getKey() const { return id; }

    const std::string& getId() const { return id; }
    CommentType getType() const { return type; }
    const std::string& getText() const { return text; }
    const std::string& getKeyword() const { return keyword; }
    Action getCorrectAction() const { return correctAction; }
    const std::string& getHint() const { return hint; }
};

#endif
