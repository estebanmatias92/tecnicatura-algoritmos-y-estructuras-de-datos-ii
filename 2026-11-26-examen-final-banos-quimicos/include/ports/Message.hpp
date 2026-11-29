#pragma once

#include "domain/Notification.hpp"

namespace qbgotec {

class Message {
public:
    virtual ~Message() = default;
    virtual void send(const Notification& notification) = 0;
};

}  // namespace qbgotec
