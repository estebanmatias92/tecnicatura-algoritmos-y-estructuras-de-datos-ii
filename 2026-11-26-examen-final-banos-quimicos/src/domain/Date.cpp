#include "domain/Date.hpp"

#include <cctype>
#include <iomanip>
#include <sstream>

#include "domain/DomainError.hpp"

namespace qbgotec {
namespace {

bool isLeap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int daysInMonth(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeap(year)) {
        return 29;
    }
    return days[month - 1];
}

long long daysFromCivil(int year, unsigned month, unsigned day) {
    year -= month <= 2;
    const int era = (year >= 0 ? year : year - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(year - era * 400);
    const unsigned doy = (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097LL + static_cast<long long>(doe) - 719468;
}

void civilFromDays(long long serial, int& year, unsigned& month, unsigned& day) {
    const long long z = serial + 719468;
    const long long era = (z >= 0 ? z : z - 146096) / 146097;
    const unsigned doe = static_cast<unsigned>(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    int y = static_cast<int>(yoe) + static_cast<int>(era) * 400;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    const unsigned d = doy - (153 * mp + 2) / 5 + 1;
    const unsigned m = mp + (mp < 10 ? 3 : -9);
    y += (m <= 2);
    year = y;
    month = m;
    day = d;
}

}  // namespace

Date::Date(int year, int month, int day) {
    if (year < 1 || year > 9999 || month < 1 || month > 12 || day < 1 ||
        day > daysInMonth(year, month)) {
        throw DomainError("MSG-049");
    }
    serial_ = daysFromCivil(year, static_cast<unsigned>(month), static_cast<unsigned>(day));
}

Date Date::parse(const std::string& text) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        throw DomainError("MSG-049");
    }
    for (int index : {0, 1, 2, 3, 5, 6, 8, 9}) {
        if (!std::isdigit(static_cast<unsigned char>(text[static_cast<size_t>(index)]))) {
            throw DomainError("MSG-049");
        }
    }
    try {
        const int year = std::stoi(text.substr(0, 4));
        const int month = std::stoi(text.substr(5, 2));
        const int day = std::stoi(text.substr(8, 2));
        return Date(year, month, day);
    } catch (const DomainError&) {
        throw;
    } catch (...) {
        throw DomainError("MSG-049");
    }
}

Date Date::fromSerial(long long serial) {
    Date date;
    date.serial_ = serial;
    return date;
}

std::string Date::toString() const {
    int year = 0;
    unsigned month = 0;
    unsigned day = 0;
    civilFromDays(serial_, year, month, day);
    std::ostringstream out;
    out << std::setfill('0') << std::setw(4) << year << '-' << std::setw(2) << month
        << '-' << std::setw(2) << day;
    return out.str();
}

Date Date::addDays(int days) const {
    return fromSerial(serial_ + days);
}

int Date::daysUntil(const Date& other) const {
    return static_cast<int>(other.serial_ - serial_);
}

}  // namespace qbgotec
