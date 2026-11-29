#pragma once

#include "ports/MessageFactory.hpp"

namespace qbgotec {

class ChannelMessageFactory : public MessageFactory {
public:
    ChannelMessageFactory(Message& whatsapp, Message& facebook, Message& instagram);

    Message& forContact(const Contact& contact) override;

private:
    Message& whatsapp_;
    Message& facebook_;
    Message& instagram_;
};

}  // namespace qbgotec
