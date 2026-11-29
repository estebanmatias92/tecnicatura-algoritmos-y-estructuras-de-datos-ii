#include "domain/Rental.hpp"

#include <set>
#include <utility>

#include "domain/DomainError.hpp"
#include "shared/Text.hpp"

namespace qbgotec {

std::string rentalStatusName(RentalStatus status) {
    switch (status) {
        case RentalStatus::PENDIENTE:
            return "PENDIENTE";
        case RentalStatus::VIGENTE:
            return "VIGENTE";
        case RentalStatus::VENCIDO:
            return "VENCIDO";
        case RentalStatus::CANCELADO:
            return "CANCELADO";
    }
    return "DESCONOCIDO";
}

Rental::Rental(int id, Client& client, std::vector<PortableRestroom*> restrooms,
               Date desde, Date hasta, std::string address, Date today,
               Message& message)
    : id_(id),
      client_(client),
      restrooms_(std::move(restrooms)),
      desde_(desde),
      hasta_(hasta),
      address_(trim(address)),
      status_(RentalStatus::PENDIENTE),
      message_(message) {
    if (client_.isDeleted()) {
        throw DomainError("MSG-024");
    }
    if (restrooms_.empty()) {
        throw DomainError("MSG-027");
    }

    std::set<int> seen;
    for (const PortableRestroom* restroom : restrooms_) {
        if (restroom == nullptr || restroom->isDeleted()) {
            throw DomainError("MSG-025");
        }
        if (!seen.insert(restroom->id()).second) {
            throw DomainError("MSG-028");
        }
        if (restroom->state() != RestroomState::DISPONIBLE) {
            throw DomainError("MSG-029");
        }
    }

    if (address_.empty()) {
        throw DomainError("MSG-034");
    }

    const int anticipation = today.daysUntil(desde_);
    if (anticipation < 0) {
        throw DomainError("MSG-030");
    }
    if (anticipation > 5) {
        throw DomainError("MSG-031");
    }
    if (!(desde_ < hasta_)) {
        throw DomainError("MSG-032");
    }
    if (days() > 30) {
        throw DomainError("MSG-033");
    }

    status_ = desde_ == today ? RentalStatus::VIGENTE : RentalStatus::PENDIENTE;
    reserveAll();
}

int Rental::days() const {
    return desde_.daysUntil(hasta_) + 1;
}

Money Rental::total() const {
    Money total;
    for (const PortableRestroom* restroom : restrooms_) {
        total = total + restroom->dailyRate() * days();
    }
    return total;
}

void Rental::tick(const Date& today) {
    if (status_ == RentalStatus::VENCIDO || status_ == RentalStatus::CANCELADO) {
        return;
    }

    if (status_ == RentalStatus::PENDIENTE && !(today < desde_)) {
        status_ = RentalStatus::VIGENTE;
    }

    if (today == desde_.addDays(-1)) {
        sendOnce(NotificationEvent::DeliveryReminder, deliveryBody());
    }
    if (today == hasta_.addDays(-1)) {
        sendOnce(NotificationEvent::PickupReminder, pickupBody());
    }

    if (status_ == RentalStatus::VIGENTE && today > hasta_) {
        status_ = RentalStatus::VENCIDO;
        releaseAll();
        sendOnce(NotificationEvent::ExpiryNotice, expiryBody());
    }
}

bool Rental::cancel(const Date& today) {
    if (status_ == RentalStatus::VENCIDO || status_ == RentalStatus::CANCELADO) {
        throw DomainError("MSG-037");
    }

    const bool refundable = today < desde_;
    status_ = RentalStatus::CANCELADO;
    releaseAll();
    sendOnce(NotificationEvent::CancellationNotice, cancellationBody());
    return refundable;
}

void Rental::changeAddress(const std::string& address) {
    std::string value = trim(address);
    if (value.empty()) {
        throw DomainError("MSG-034");
    }
    address_ = std::move(value);
}

void Rental::notify(NotificationEvent event, const std::string& body) {
    sendOnce(event, body);
}

bool Rental::hasSent(NotificationEvent event) const {
    return sentEvents_.count(event) != 0;
}

void Rental::reserveAll() {
    for (PortableRestroom* restroom : restrooms_) {
        restroom->reserve();
    }
}

void Rental::releaseAll() {
    for (PortableRestroom* restroom : restrooms_) {
        restroom->release();
    }
}

void Rental::sendOnce(NotificationEvent event, const std::string& body) {
    if (sentEvents_.count(event) != 0) {
        return;
    }
    message_.send(Notification{event, client_.contact(), body});
    sentEvents_.insert(event);
}

std::string Rental::restroomCodes() const {
    std::string codes;
    for (const PortableRestroom* restroom : restrooms_) {
        if (!codes.empty()) {
            codes += ", ";
        }
        codes += restroom->code();
    }
    return codes;
}

std::string Rental::deliveryBody() const {
    return "Recordatorio: mañana entregamos " + restroomCodes() + " en " + address_ + ".";
}

std::string Rental::pickupBody() const {
    return "Recordatorio: mañana retiramos " + restroomCodes() + " en " + address_ + ".";
}

std::string Rental::expiryBody() const {
    return "El alquiler del período " + desde_.toString() + " a " + hasta_.toString() +
           " venció. Coordinamos el retiro en " + address_ + ".";
}

std::string Rental::cancellationBody() const {
    return "El alquiler del período " + desde_.toString() + " a " + hasta_.toString() +
           " fue cancelado.";
}

}  // namespace qbgotec
