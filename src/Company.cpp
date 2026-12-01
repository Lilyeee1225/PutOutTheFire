#include "Company.h"

StatDelta StatDelta::operator+(const StatDelta& other) const {
    StatDelta result = *this;
    result += other;
    return result;
}

StatDelta& StatDelta::operator+=(const StatDelta& other) {
    reputation += other.reputation;
    followers += other.followers;
    morale += other.morale;
    return *this;
}

std::ostream& operator<<(std::ostream& os, const StatDelta& d) {
    // TODO（朵拉）：正數前面加 +，例如「形象 -10 / 粉絲 +50 / 士氣 -5」
    os << "形象 " << d.reputation
       << " / 粉絲 " << d.followers
       << " / 士氣 " << d.morale;
    return os;
}

Company::Company(int reputation, int followers, int morale)
  : reputation(reputation), followers(followers), morale(morale) {}

Company& Company::operator+=(const StatDelta& d) {
    // TODO（朵拉）：決定數值上下限（例如士氣 0–100、粉絲不低於 0）
    reputation += d.reputation;
    followers += d.followers;
    morale += d.morale;
    return *this;
}

std::ostream& operator<<(std::ostream& os, const Company& c) {
    os << "形象 " << c.reputation
       << "｜粉絲 " << c.followers
       << "｜士氣 " << c.morale;
    return os;
}
