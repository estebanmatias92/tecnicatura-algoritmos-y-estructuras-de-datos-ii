#pragma once

#include <string>

namespace qbgotec {

class Date {
public:
    Date() = default;
    Date(int year, int month, int day);

    static Date parse(const std::string& text);
    static Date fromSerial(long long serial);

    long long serial() const { return serial_; }
    std::string toString() const;
    Date addDays(int days) const;
    int daysUntil(const Date& other) const;

    bool operator==(const Date& other) const { return serial_ == other.serial_; }
    bool operator!=(const Date& other) const { return serial_ != other.serial_; }
    bool operator<(const Date& other) const { return serial_ < other.serial_; }
    bool operator<=(const Date& other) const { return serial_ <= other.serial_; }
    bool operator>(const Date& other) const { return serial_ > other.serial_; }
    bool operator>=(const Date& other) const { return serial_ >= other.serial_; }

private:
    long long serial_{0};
};

}  // namespace qbgotec
