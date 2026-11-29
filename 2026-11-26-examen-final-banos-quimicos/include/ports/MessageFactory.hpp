#pragma once

#include "ports/Message.hpp"

namespace qbgotec {

class MessageFactory {
public:
    virtual ~MessageFactory() = default;
    virtual Message& forContact(const Contact& contact) = 0;
};

}  // namespace qbgotec
