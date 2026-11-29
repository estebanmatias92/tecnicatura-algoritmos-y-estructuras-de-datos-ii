#pragma once

#include <vector>

#include "domain/Invoice.hpp"
#include "ports/Logger.hpp"
#include "domain/Rental.hpp"
#include "ports/Repositories.hpp"

namespace qbgotec {

class InvoiceService {
public:
    InvoiceService(InvoiceRepository& invoices, Logger& logger);

    Invoice& issue(Rental& rental, const Date& today);
    void refund(Invoice& invoice);
    Invoice* findByRental(int rentalId);
    std::vector<Invoice*> list();

private:
    InvoiceRepository& invoices_;
    Logger& logger_;
};

}  // namespace qbgotec
