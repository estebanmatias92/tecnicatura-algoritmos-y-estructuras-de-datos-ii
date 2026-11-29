#include "adapters/Channels.hpp"

#include <utility>

namespace qbgotec {

ConsoleChannel::ConsoleChannel(std::string name, std::ostream& out)
    : name_(std::move(name)), out_(out) {}

void ConsoleChannel::send(const Notification& notification) {
    out_ << "MSG-060 [" << name_ << " -> " << notification.contact.address()
         << "] " << notification.body << '\n';
}

}  // namespace qbgotec
