#include "HintProvider.h"
#include "Comment.h"

std::string LocalHint::getHint(const Comment& comment) const {
    // TODO（莉莉）：提示欄空白時回傳預設文字，例如「這則沒有提示，相信你的直覺！」
    return comment.getHint();
}
