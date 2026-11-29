#pragma once

#include <vector>

#include "Invoice.hpp"
#include "Logger.hpp"
#include "Rental.hpp"
#include "Repositories.hpp"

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
