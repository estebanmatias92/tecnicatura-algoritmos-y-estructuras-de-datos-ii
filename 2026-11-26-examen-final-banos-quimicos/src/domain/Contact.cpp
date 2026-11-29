#include "domain/Contact.hpp"

#include <cctype>

#include "domain/DomainError.hpp"
#include "shared/Text.hpp"

namespace qbgotec {

std::string channelName(Channel channel) {
    switch (channel) {
        case Channel::WhatsApp:
            return "WhatsApp";
        case Channel::Facebook:
            return "Facebook";
        case Channel::Instagram:
            return "Instagram";
    }
    return "Desconocido";
}

Channel channelFromOption(int option) {
    switch (option) {
        case 1:
            return Channel::WhatsApp;
        case 2:
            return Channel::Facebook;
        case 3:
            return Channel::Instagram;
        default:
            throw DomainError("MSG-021");
    }
}

Contact::Contact(Channel channel, const std::string& address)
    : channel_(channel), address_(trim(address)) {
    if (address_.empty()) {
        throw DomainError("MSG-021");
    }

    if (channel_ == Channel::WhatsApp) {
        std::string digits = address_;
        if (digits.front() == '+') {
            digits.erase(digits.begin());
        }
        if (digits.size() < 8 || digits.size() > 15) {
            throw DomainError("MSG-021");
        }
        for (char character : digits) {
            if (!std::isdigit(static_cast<unsigned char>(character))) {
                throw DomainError("MSG-021");
            }
        }
        return;
    }

    if (address_.size() > 30) {
        throw DomainError("MSG-021");
    }
    for (char character : address_) {
        const unsigned char value = static_cast<unsigned char>(character);
        if (!std::isalnum(value) && character != '.' && character != '_') {
            throw DomainError("MSG-021");
        }
    }
}

}  // namespace qbgotec
