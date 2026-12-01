#ifndef REPOSITORY_H
#define REPOSITORY_H

#include "Exceptions.h"

#include <cstddef>
#include <fstream>
#include <string>
#include <vector>

// 依分隔字元切開一行，例如 splitLine("a|b|c", '|') → {"a", "b", "c"}
inline std::vector<std::string> splitLine(const std::string& line, char delim) {
    std::vector<std::string> fields;
    std::string current;
    for (char ch : line) {
        if (ch == delim) {
            fields.push_back(current);
            current.clear();
        } else {
            current += ch;
        }
    }
    fields.push_back(current);
    return fields;
}

// 通用的資料倉庫：從文字檔讀入一種資料，並依 key 查找。
// T 需要提供：
//   static T fromLine(const std::string& line);   // 解析一行，錯誤時 throw ParseError
//   const std::string& getKey() const;            // 查找用的 key
// 目前用在 Repository<Comment> 與 Repository<VocabCard>。
// template 的實作必須寫在 header 裡，所以沒有對應的 .cpp。
template <typename T>
class Repository {
private:
    std::vector<T> records;

public:
    // 開檔失敗 throw FileOpenError；某行格式錯誤 throw ParseError（訊息要帶行號）
    void loadFromFile(const std::string& path);

    // 找不到 throw NotFoundError
    const T& find(const std::string& key) const;

    // 找不到回傳 nullptr，不丟例外
    const T* tryFind(const std::string& key) const;

    const std::vector<T>& getAll() const { return records; }
    std::size_t size() const { return records.size(); }
    bool empty() const { return records.empty(); }
};

template <typename T>
void Repository<T>::loadFromFile(const std::string& path) {
    // TODO（莉莉）：
    // 1. std::ifstream 開檔，失敗就 throw FileOpenError(path)
    // 2. 用 std::getline 逐行讀，跳過空行與 # 開頭的註解行
    // 3. 每行呼叫 T::fromLine(line)；catch ParseError 後補上行號再 throw
    // 4. 解析成功的資料 push_back 進 records
    (void)path;
}

template <typename T>
const T& Repository<T>::find(const std::string& key) const {
    // TODO（莉莉）：可以直接用 tryFind()，回傳 nullptr 時 throw
    const T* found = tryFind(key);
    if (found == nullptr) {
        throw NotFoundError(key);
    }
    return *found;
}

template <typename T>
const T* Repository<T>::tryFind(const std::string& key) const {
    // TODO（莉莉）：走訪 records，比對 getKey() == key
    (void)key;
    return nullptr;
}

#endif
