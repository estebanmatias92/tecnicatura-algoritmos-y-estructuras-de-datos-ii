#pragma once

#include <ostream>
#include <string>

#include "ports/Message.hpp"

namespace qbgotec {

class ConsoleChannel : public Message {
public:
    ConsoleChannel(std::string name, std::ostream& out);

    void send(const Notification& notification) override;

private:
    std::string name_;
    std::ostream& out_;
};

}  // namespace qbgotec
