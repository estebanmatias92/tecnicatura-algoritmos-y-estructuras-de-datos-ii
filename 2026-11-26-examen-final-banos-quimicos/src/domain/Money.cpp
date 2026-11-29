#include "domain/Money.hpp"

#include <cctype>
#include <iomanip>
#include <sstream>

#include "domain/DomainError.hpp"
#include "shared/Text.hpp"

namespace qbgotec {

Money::Money(long long cents) : cents_(cents) {}

Money Money::fromCents(long long cents) {
    return Money(cents);
}

Money Money::parse(const std::string& text) {
    std::string value = trim(text);
    if (value.empty()) {
        throw DomainError("MSG-023");
    }

    bool negative = false;
    if (value.front() == '-') {
        negative = true;
        value.erase(value.begin());
    }
    if (value.empty()) {
        throw DomainError("MSG-023");
    }

    for (char& character : value) {
        if (character == ',') {
            character = '.';
        }
    }

    const size_t dot = value.find('.');
    const std::string whole = dot == std::string::npos ? value : value.substr(0, dot);
    const std::string fraction = dot == std::string::npos ? "" : value.substr(dot + 1);

    if (whole.empty() || whole.size() > 15 || fraction.size() > 2) {
        throw DomainError("MSG-023");
    }
    for (char character : whole) {
        if (!std::isdigit(static_cast<unsigned char>(character))) {
            throw DomainError("MSG-023");
        }
    }
    for (char character : fraction) {
        if (!std::isdigit(static_cast<unsigned char>(character))) {
            throw DomainError("MSG-023");
        }
    }

    long long units = 0;
    for (char character : whole) {
        units = units * 10 + (character - '0');
    }
    long long cents = units * 100;
    if (!fraction.empty()) {
        cents += (fraction[0] - '0') * 10;
        if (fraction.size() == 2) {
            cents += fraction[1] - '0';
        }
    }
    if (negative) {
        cents = -cents;
    }
    if (cents <= 0) {
        throw DomainError("MSG-023");
    }
    return Money(cents);
}

std::string Money::toString() const {
    long long value = cents_;
    const bool negative = value < 0;
    if (negative) {
        value = -value;
    }
    std::ostringstream out;
    if (negative) {
        out << '-';
    }
    out << value / 100 << '.' << std::setfill('0') << std::setw(2) << value % 100;
    return out.str();
}

Money Money::operator+(const Money& other) const {
    return Money(cents_ + other.cents_);
}

Money Money::operator*(int factor) const {
    return Money(cents_ * factor);
}

}  // namespace qbgotec
