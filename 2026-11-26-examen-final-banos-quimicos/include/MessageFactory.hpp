#pragma once

#include "Message.hpp"

namespace qbgotec {

class MessageFactory {
public:
    virtual ~MessageFactory() = default;
    virtual Message& forContact(const Contact& contact) = 0;
};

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
