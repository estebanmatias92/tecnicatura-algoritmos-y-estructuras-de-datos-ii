#pragma once

#include <string>

namespace qbgotec {

enum class Channel {
    WhatsApp,
    Facebook,
    Instagram
};

std::string channelName(Channel channel);
Channel channelFromOption(int option);

class Contact {
public:
    Contact(Channel channel, const std::string& address);

    Channel channel() const { return channel_; }
    const std::string& address() const { return address_; }

private:
    Channel channel_;
    std::string address_;
};

}  // namespace qbgotec
