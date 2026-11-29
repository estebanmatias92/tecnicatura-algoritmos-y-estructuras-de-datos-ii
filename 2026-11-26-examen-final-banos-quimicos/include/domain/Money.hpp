#pragma once

#include <string>

namespace qbgotec {

class Money {
public:
    Money() = default;
    explicit Money(long long cents);

    static Money fromCents(long long cents);
    static Money parse(const std::string& text);

    long long cents() const { return cents_; }
    bool isPositive() const { return cents_ > 0; }
    std::string toString() const;

    Money operator+(const Money& other) const;
    Money operator*(int factor) const;

    bool operator==(const Money& other) const { return cents_ == other.cents_; }
    bool operator!=(const Money& other) const { return cents_ != other.cents_; }
    bool operator<(const Money& other) const { return cents_ < other.cents_; }
    bool operator<=(const Money& other) const { return cents_ <= other.cents_; }
    bool operator>(const Money& other) const { return cents_ > other.cents_; }
    bool operator>=(const Money& other) const { return cents_ >= other.cents_; }

private:
    long long cents_{0};
};

}  // namespace qbgotec
