#pragma once

#include <string>

#include "domain/Contact.hpp"

namespace qbgotec {

enum class NotificationEvent {
    InvoiceNotice,
    DeliveryReminder,
    PickupReminder,
    ExpiryNotice,
    CancellationNotice
};

std::string notificationEventName(NotificationEvent event);

struct Notification {
    NotificationEvent event;
    Contact contact;
    std::string body;
};

}  // namespace qbgotec
