#include <gtest/gtest.h>

#include <memory>
#include <vector>

#include "adapters/InMemoryRepositories.hpp"
#include "support/test_support.hpp"

namespace qbgotec::test {
namespace {

Contact whatsapp() {
    return Contact(Channel::WhatsApp, "+5491155550001");
}

}  // namespace

TEST(ClientRepositoryTest, AddsFindsAndListsActive) {
    InMemoryClientRepository clients;
    Client& first = clients.add("Acme", whatsapp());
    Client& second = clients.add("Beta", Contact(Channel::Instagram, "beta.sa"));

    EXPECT_EQ(first.id(), 1);
    EXPECT_EQ(second.id(), 2);
    EXPECT_EQ(clients.nextId(), 3);
    ASSERT_EQ(clients.all().size(), 2u);
    EXPECT_EQ(clients.all()[0], &first);
    EXPECT_EQ(clients.find(2), &second);
    EXPECT_EQ(clients.find(99), nullptr);

    const InMemoryClientRepository& view = clients;
    EXPECT_EQ(view.find(1), &first);
    EXPECT_EQ(view.find(99), nullptr);

    EXPECT_EQ(clients.active().size(), 2u);
    first.markDeleted();
    ASSERT_EQ(clients.active().size(), 1u);
    EXPECT_EQ(clients.active()[0], &second);
}

TEST(RestroomRepositoryTest, AddsFindsAndDetectsCodes) {
    InMemoryRestroomRepository restrooms;
    PortableRestroom& first = restrooms.add("QR-001", Money::fromCents(1500000));
    PortableRestroom& second = restrooms.add("QR-002", Money::fromCents(2000000));

    EXPECT_EQ(restrooms.nextId(), 3);
    EXPECT_EQ(restrooms.find(1), &first);
    EXPECT_EQ(restrooms.find(99), nullptr);

    const InMemoryRestroomRepository& view = restrooms;
    EXPECT_EQ(view.find(2), &second);
    EXPECT_EQ(view.find(99), nullptr);

    ASSERT_EQ(restrooms.all().size(), 2u);
    EXPECT_TRUE(restrooms.codeExists("QR-001"));
    EXPECT_FALSE(restrooms.codeExists("QR-001", 1));
    EXPECT_FALSE(restrooms.codeExists("QR-404"));

    first.markDeleted();
    EXPECT_FALSE(restrooms.codeExists("QR-001"));
    ASSERT_EQ(restrooms.active().size(), 1u);
    EXPECT_EQ(restrooms.active()[0], &second);
}

TEST(RentalRepositoryTest, AddsFindsAndChecksActiveRentals) {
    Client client(1, "Acme", whatsapp());
    PortableRestroom restroom(1, "QR-001", Money::fromCents(1500000));
    SpyMessage message;
    InMemoryRentalRepository rentals;

    auto rental = std::make_unique<Rental>(
        rentals.nextId(), client, std::vector<PortableRestroom*>{&restroom},
        Date(2026, 12, 1), Date(2026, 12, 3), "Av. Siempre Viva 742",
        Date(2026, 11, 28), message);
    Rental& stored = rentals.add(std::move(rental));

    EXPECT_EQ(stored.id(), 1);
    EXPECT_EQ(rentals.nextId(), 2);
    EXPECT_EQ(rentals.find(1), &stored);
    EXPECT_EQ(rentals.find(99), nullptr);

    const InMemoryRentalRepository& view = rentals;
    EXPECT_EQ(view.find(1), &stored);
    EXPECT_EQ(view.find(99), nullptr);
    ASSERT_EQ(rentals.all().size(), 1u);

    EXPECT_TRUE(rentals.hasActiveForClient(1));
    EXPECT_FALSE(rentals.hasActiveForClient(2));
    EXPECT_TRUE(rentals.hasActiveForRestroom(1));
    EXPECT_FALSE(rentals.hasActiveForRestroom(2));

    stored.cancel(Date(2026, 11, 28));
    EXPECT_FALSE(rentals.hasActiveForClient(1));
    EXPECT_FALSE(rentals.hasActiveForRestroom(1));
}

TEST(InvoiceRepositoryTest, AddsFindsByNumberAndRental) {
    InMemoryInvoiceRepository invoices;
    Invoice& first = invoices.add(1, Date(2026, 11, 28), Money::fromCents(10500000));
    Invoice& second = invoices.add(2, Date(2026, 11, 29), Money::fromCents(2000000));

    EXPECT_EQ(first.number(), "F-0001");
    EXPECT_EQ(second.number(), "F-0002");
    EXPECT_EQ(invoices.nextId(), 3);

    EXPECT_EQ(invoices.find(1), &first);
    EXPECT_EQ(invoices.find(99), nullptr);
    EXPECT_EQ(invoices.findByNumber("F-0002"), &second);
    EXPECT_EQ(invoices.findByNumber("F-9999"), nullptr);
    EXPECT_EQ(invoices.findByRental(1), &first);
    EXPECT_EQ(invoices.findByRental(99), nullptr);
    ASSERT_EQ(invoices.all().size(), 2u);
}

}  // namespace qbgotec::test
