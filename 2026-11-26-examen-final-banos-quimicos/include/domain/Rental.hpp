#pragma once

#include <set>
#include <string>
#include <vector>

#include "domain/Client.hpp"
#include "domain/Date.hpp"
#include "ports/Message.hpp"
#include "domain/Money.hpp"
#include "domain/Notification.hpp"
#include "domain/PortableRestroom.hpp"

namespace qbgotec {

enum class RentalStatus {
    PENDIENTE,
    VIGENTE,
    VENCIDO,
    CANCELADO
};

std::string rentalStatusName(RentalStatus status);

class Rental {
public:
    Rental(int id, Client& client, std::vector<PortableRestroom*> restrooms,
           Date desde, Date hasta, std::string address, Date today, Message& message);

    int id() const { return id_; }
    Client& client() const { return client_; }
    const std::vector<PortableRestroom*>& restrooms() const { return restrooms_; }
    const Date& desde() const { return desde_; }
    const Date& hasta() const { return hasta_; }
    const std::string& address() const { return address_; }
    RentalStatus status() const { return status_; }
    int days() const;
    Money total() const;

    void tick(const Date& today);
    bool cancel(const Date& today);
    void changeAddress(const std::string& address);
    void notify(NotificationEvent event, const std::string& body);
    bool hasSent(NotificationEvent event) const;

private:
    void reserveAll();
    void releaseAll();
    void sendOnce(NotificationEvent event, const std::string& body);
    std::string restroomCodes() const;
    std::string deliveryBody() const;
    std::string pickupBody() const;
    std::string expiryBody() const;
    std::string cancellationBody() const;

    int id_;
    Client& client_;
    std::vector<PortableRestroom*> restrooms_;
    Date desde_;
    Date hasta_;
    std::string address_;
    RentalStatus status_;
    std::set<NotificationEvent> sentEvents_;
    Message& message_;
};

}  // namespace qbgotec
