#include "Exceptions.h"
#include "Game.h"

#include <iostream>
#include <string>

int main() {
    try {
        std::cout << "請輸入小編的名字：";
        std::string name;
        std::getline(std::cin, name);

        Game game(name.empty() ? "小編" : name);
        game.loadData("data");
        game.run();
    } catch (const GameException& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
