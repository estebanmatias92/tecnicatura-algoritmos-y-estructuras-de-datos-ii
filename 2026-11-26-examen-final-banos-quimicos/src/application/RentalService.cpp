#include "application/RentalService.hpp"

#include <memory>
#include <utility>

#include "domain/DomainError.hpp"
#include "shared/MessageCatalog.hpp"

namespace qbgotec {

RentalService::RentalService(ClientRepository& clients, RestroomRepository& restrooms,
                             RentalRepository& rentals, Logger& logger,
                             const Clock& clock, MessageFactory& messages,
                             InvoiceService& invoices)
    : clients_(clients),
      restrooms_(restrooms),
      rentals_(rentals),
      logger_(logger),
      clock_(clock),
      messages_(messages),
      invoices_(invoices) {}

Rental& RentalService::create(int clientId, const std::vector<int>& restroomIds,
                              const Date& desde, const Date& hasta,
                              const std::string& address) {
    Client* client = clients_.find(clientId);
    if (client == nullptr || client->isDeleted()) {
        throw DomainError("MSG-024");
    }

    std::vector<PortableRestroom*> restrooms;
    restrooms.reserve(restroomIds.size());
    for (int restroomId : restroomIds) {
        PortableRestroom* restroom = restrooms_.find(restroomId);
        if (restroom == nullptr || restroom->isDeleted()) {
            throw DomainError("MSG-025");
        }
        restrooms.push_back(restroom);
    }

    Message& message = messages_.forContact(client->contact());
    const Date today = clock_.today();
    const int id = rentals_.nextId();
    auto rental = std::make_unique<Rental>(id, *client, restrooms, desde, hasta,
                                           address, today, message);
    Rental& stored = rentals_.add(std::move(rental));
    invoices_.issue(stored, today);
    stored.tick(today);

    logger_.log("MSG-010 " + messageText("MSG-010") + " id=" +
                std::to_string(stored.id()));
    return stored;
}

bool RentalService::cancel(int rentalId) {
    Rental* rental = rentals_.find(rentalId);
    if (rental == nullptr) {
        throw DomainError("MSG-026");
    }

    const bool refundable = rental->cancel(clock_.today());
    if (refundable) {
        Invoice* invoice = invoices_.findByRental(rentalId);
        if (invoice != nullptr) {
            invoices_.refund(*invoice);
        }
    }
    logger_.log("MSG-011 " + messageText("MSG-011") + " id=" +
                std::to_string(rentalId) +
                (refundable ? " refund" : " no-refund"));
    return refundable;
}

void RentalService::changeAddress(int rentalId, const std::string& address) {
    Rental* rental = rentals_.find(rentalId);
    if (rental == nullptr) {
        throw DomainError("MSG-026");
    }
    if (rental->status() == RentalStatus::VENCIDO ||
        rental->status() == RentalStatus::CANCELADO) {
        throw DomainError("MSG-038");
    }
    rental->changeAddress(address);
    logger_.log("MSG-012 " + messageText("MSG-012") + " id=" +
                std::to_string(rentalId));
}

void RentalService::tick() {
    const Date today = clock_.today();
    for (Rental* rental : rentals_.all()) {
        const RentalStatus before = rental->status();
        rental->tick(today);
        if (rental->status() != before) {
            logger_.log("MSG-018 " + messageText("MSG-018") + " alquiler=" +
                        std::to_string(rental->id()) + " " +
                        rentalStatusName(before) + "->" +
                        rentalStatusName(rental->status()));
        }
    }
    logger_.log("MSG-018 " + messageText("MSG-018") + " fecha=" +
                today.toString());
}

std::vector<Rental*> RentalService::list() {
    return rentals_.all();
}

}  // namespace qbgotec
