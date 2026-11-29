#include "domain/Client.hpp"

#include "domain/DomainError.hpp"
#include "shared/Text.hpp"

namespace qbgotec {

Client::Client(int id, std::string name, Contact contact)
    : id_(id), name_(trim(name)), contact_(contact) {
    if (name_.empty()) {
        throw DomainError("MSG-020");
    }
}

void Client::rename(const std::string& name) {
    std::string value = trim(name);
    if (value.empty()) {
        throw DomainError("MSG-020");
    }
    name_ = std::move(value);
}

void Client::changeContact(const Contact& contact) {
    contact_ = contact;
}

}  // namespace qbgotec
