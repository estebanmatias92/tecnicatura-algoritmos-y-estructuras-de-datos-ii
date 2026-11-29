#pragma once

#include <string>

#include "domain/Date.hpp"
#include "domain/Money.hpp"

namespace qbgotec {

enum class InvoiceStatus {
    PAID,
    REFUNDED
};

std::string invoiceStatusName(InvoiceStatus status);

class Invoice {
public:
    Invoice(int id, std::string number, int rentalId, Date issuedOn, Money total);

    int id() const { return id_; }
    const std::string& number() const { return number_; }
    int rentalId() const { return rentalId_; }
    const Date& issuedOn() const { return issuedOn_; }
    const Money& total() const { return total_; }
    InvoiceStatus status() const { return status_; }

    void refund();

private:
    int id_;
    std::string number_;
    int rentalId_;
    Date issuedOn_;
    Money total_;
    InvoiceStatus status_{InvoiceStatus::PAID};
};

}  // namespace qbgotec
