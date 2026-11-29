#include "domain/Invoice.hpp"

namespace qbgotec {

std::string invoiceStatusName(InvoiceStatus status) {
    return status == InvoiceStatus::PAID ? "PAID" : "REFUNDED";
}

Invoice::Invoice(int id, std::string number, int rentalId, Date issuedOn, Money total)
    : id_(id),
      number_(std::move(number)),
      rentalId_(rentalId),
      issuedOn_(issuedOn),
      total_(total) {}

void Invoice::refund() {
    if (status_ == InvoiceStatus::PAID) {
        status_ = InvoiceStatus::REFUNDED;
    }
}

}  // namespace qbgotec
