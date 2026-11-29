#include <gtest/gtest.h>

#include "domain/Invoice.hpp"

using namespace qbgotec;

TEST(InvoiceTest, StartsPaidAndRefundsOnce) {
    Invoice invoice(1, "F-0001", 1, Date(2026, 11, 28),
                    Money::fromCents(10500000));
    EXPECT_EQ(invoice.status(), InvoiceStatus::PAID);
    EXPECT_EQ(invoice.total().toString(), "105000.00");

    invoice.refund();
    EXPECT_EQ(invoice.status(), InvoiceStatus::REFUNDED);

    invoice.refund();
    EXPECT_EQ(invoice.status(), InvoiceStatus::REFUNDED);
}

TEST(InvoiceTest, KeepsIssuedTotal) {
    const Invoice invoice(1, "F-0001", 1, Date(2026, 11, 28),
                          Money::fromCents(4500000));
    EXPECT_EQ(invoice.total().cents(), 4500000);
    EXPECT_EQ(invoice.issuedOn().toString(), "2026-11-28");
}
