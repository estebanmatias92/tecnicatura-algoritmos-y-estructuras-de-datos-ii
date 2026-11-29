#pragma once

#include <string>
#include <vector>

#include "ports/Clock.hpp"
#include "application/InvoiceService.hpp"
#include "ports/Logger.hpp"
#include "ports/MessageFactory.hpp"
#include "domain/Rental.hpp"
#include "ports/Repositories.hpp"

namespace qbgotec {

class RentalService {
public:
    RentalService(ClientRepository& clients, RestroomRepository& restrooms,
                  RentalRepository& rentals, Logger& logger, const Clock& clock,
                  MessageFactory& messages, InvoiceService& invoices);

    Rental& create(int clientId, const std::vector<int>& restroomIds,
                   const Date& desde, const Date& hasta, const std::string& address);
    bool cancel(int rentalId);
    void changeAddress(int rentalId, const std::string& address);
    void tick();
    std::vector<Rental*> list();

private:
    ClientRepository& clients_;
    RestroomRepository& restrooms_;
    RentalRepository& rentals_;
    Logger& logger_;
    const Clock& clock_;
    MessageFactory& messages_;
    InvoiceService& invoices_;
};

}  // namespace qbgotec
