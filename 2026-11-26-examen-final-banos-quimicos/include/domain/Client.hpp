#pragma once

#include <string>

#include "domain/Contact.hpp"

namespace qbgotec {

class Client {
public:
    Client(int id, std::string name, Contact contact);

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    const Contact& contact() const { return contact_; }
    bool isDeleted() const { return deleted_; }

    void rename(const std::string& name);
    void changeContact(const Contact& contact);
    void markDeleted() { deleted_ = true; }

private:
    int id_;
    std::string name_;
    Contact contact_;
    bool deleted_{false};
};

}  // namespace qbgotec
