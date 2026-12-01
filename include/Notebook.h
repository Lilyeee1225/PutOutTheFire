#ifndef NOTEBOOK_H
#define NOTEBOOK_H

#include <ostream>
#include <string>
#include <vector>

// 錯題本：記下答錯的關鍵用語，可以複習，也會寫進存檔。
class Notebook {
private:
    std::vector<std::string> terms;

public:
    // 已經記過的用語不重複加入
    void add(const std::string& term);
    bool contains(const std::string& term) const;

    bool empty() const { return terms.empty(); }
    const std::vector<std::string>& getTerms() const { return terms; }

    void print(std::ostream& os) const;
};

#endif
