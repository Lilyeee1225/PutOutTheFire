#ifndef COMPANY_H
#define COMPANY_H

#include <ostream>

// 一次回應造成的數值變化。多個數值同時變動，所以用運算子多載合併。
struct StatDelta {
    int reputation = 0;   // 形象
    int followers = 0;    // 粉絲
    int morale = 0;       // 士氣

    StatDelta operator+(const StatDelta& other) const;
    StatDelta& operator+=(const StatDelta& other);
};

std::ostream& operator<<(std::ostream& os, const StatDelta& d);

// 公司狀態；形象 <= 0 就炎上倒閉
class Company {
private:
    int reputation;
    int followers;
    int morale;

public:
    Company(int reputation = 100, int followers = 1000, int morale = 100);

    Company& operator+=(const StatDelta& d);

    int getReputation() const { return reputation; }
    int getFollowers() const { return followers; }
    int getMorale() const { return morale; }
    bool isBankrupt() const { return reputation <= 0; }

    friend std::ostream& operator<<(std::ostream& os, const Company& c);
};

#endif
