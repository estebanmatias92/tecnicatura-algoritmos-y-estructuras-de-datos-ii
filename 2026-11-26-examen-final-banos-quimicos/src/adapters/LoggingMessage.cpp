#include "adapters/LoggingMessage.hpp"

namespace qbgotec {

LoggingMessage::LoggingMessage(Message& inner, Logger& logger)
    : inner_(inner), logger_(logger) {}

void LoggingMessage::send(const Notification& notification) {
    inner_.send(notification);
    logger_.log("MSG-060 " + notificationEventName(notification.event) + " " +
                channelName(notification.contact.channel()) + " " +
                notification.contact.address() + ": " + notification.body);
}

}  // namespace qbgotec
