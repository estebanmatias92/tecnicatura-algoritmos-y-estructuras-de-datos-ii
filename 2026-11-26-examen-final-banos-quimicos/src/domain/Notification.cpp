#include "domain/Notification.hpp"

namespace qbgotec {

std::string notificationEventName(NotificationEvent event) {
    switch (event) {
        case NotificationEvent::InvoiceNotice:
            return "InvoiceNotice";
        case NotificationEvent::DeliveryReminder:
            return "DeliveryReminder";
        case NotificationEvent::PickupReminder:
            return "PickupReminder";
        case NotificationEvent::ExpiryNotice:
            return "ExpiryNotice";
        case NotificationEvent::CancellationNotice:
            return "CancellationNotice";
    }
    return "Unknown";
}

}  // namespace qbgotec
