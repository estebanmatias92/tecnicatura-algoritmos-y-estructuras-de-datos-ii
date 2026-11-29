#pragma once

#include "ports/Logger.hpp"
#include "ports/Message.hpp"

namespace qbgotec {

class LoggingMessage : public Message {
public:
    LoggingMessage(Message& inner, Logger& logger);

    void send(const Notification& notification) override;

private:
    Message& inner_;
    Logger& logger_;
};

}  // namespace qbgotec
