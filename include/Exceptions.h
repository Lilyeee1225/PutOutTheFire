#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

// 遊戲內所有自訂例外的基底；main() 只要 catch 這一個就能接住全部。
class GameException : public std::runtime_error {
public:
    explicit GameException(const std::string& msg)
      : std::runtime_error(msg) {}
};

// 題庫、字典、存檔打不開
class FileOpenError : public GameException {
public:
    explicit FileOpenError(const std::string& path)
      : GameException("無法開啟檔案：" + path) {}
};

// 資料檔某一行格式錯誤（欄位數不對、類型名稱打錯等）
class ParseError : public GameException {
public:
    explicit ParseError(const std::string& msg)
      : GameException("資料格式錯誤：" + msg) {}
};

// 玩家輸入不合法（選單編號超出範圍、不是數字等）
class InvalidInputError : public GameException {
public:
    explicit InvalidInputError(const std::string& msg)
      : GameException("輸入無效：" + msg) {}
};

// Repository 依 key 查不到資料
class NotFoundError : public GameException {
public:
    explicit NotFoundError(const std::string& key)
      : GameException("找不到資料：" + key) {}
};

#endif
