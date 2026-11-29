#include "application/InvoiceService.hpp"

#include "domain/DomainError.hpp"
#include "shared/MessageCatalog.hpp"

namespace qbgotec {

InvoiceService::InvoiceService(InvoiceRepository& invoices, Logger& logger)
    : invoices_(invoices), logger_(logger) {}

Invoice& InvoiceService::issue(Rental& rental, const Date& today) {
    if (invoices_.findByRental(rental.id()) != nullptr) {
        throw DomainError("MSG-046");
    }

    Invoice& invoice = invoices_.add(rental.id(), today, rental.total());
    logger_.log("MSG-019 " + messageText("MSG-019") + " " + invoice.number() +
                " alquiler=" + std::to_string(rental.id()));

    const std::string body = "Factura " + invoice.number() + " emitida por " +
                             invoice.total().toString() + ". Período " +
                             rental.desde().toString() + " a " +
                             rental.hasta().toString() + ".";
    rental.notify(NotificationEvent::InvoiceNotice, body);
    return invoice;
}

void InvoiceService::refund(Invoice& invoice) {
    if (invoice.status() == InvoiceStatus::REFUNDED) {
        return;
    }
    invoice.refund();
    logger_.log("MSG-011 " + messageText("MSG-011") + " " + invoice.number() +
                " REFUNDED");
}

Invoice* InvoiceService::findByRental(int rentalId) {
    return invoices_.findByRental(rentalId);
}

std::vector<Invoice*> InvoiceService::list() {
    return invoices_.all();
}

}  // namespace qbgotec
