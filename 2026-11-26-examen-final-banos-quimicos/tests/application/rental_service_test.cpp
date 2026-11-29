#include <gtest/gtest.h>

#include "domain/DomainError.hpp"
#include "support/system_fixture.hpp"
#include "support/test_support.hpp"

using namespace qbgotec;
using namespace qbgotec::test;

TEST(RentalServiceTest, CreatesRentalWithInvoiceAndNotice) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& r1 = fixture.addRestroom("QR-001", 1500000);
    PortableRestroom& r2 = fixture.addRestroom("QR-002", 2000000);

    Rental& rental = fixture.system->rentalService().create(
        client.id(), {r1.id(), r2.id()}, Date(2026, 12, 1),
        Date(2026, 12, 3), "Av. Siempre Viva 742");

    EXPECT_EQ(rental.status(), RentalStatus::PENDIENTE);
    EXPECT_EQ(r1.state(), RestroomState::RESERVADO);
    EXPECT_EQ(r2.state(), RestroomState::RESERVADO);

    Invoice* invoice = fixture.system->invoices().findByRental(rental.id());
    ASSERT_NE(invoice, nullptr);
    EXPECT_EQ(invoice->number(), "F-0001");
    EXPECT_EQ(invoice->total().toString(), "105000.00");
    EXPECT_EQ(invoice->status(), InvoiceStatus::PAID);
    EXPECT_EQ(invoice->issuedOn().toString(), "2026-11-28");
    EXPECT_TRUE(fixture.messages->contains("InvoiceNotice"));
    EXPECT_TRUE(fixture.action->contains("MSG-010"));
}

TEST(RentalServiceTest, RejectsDeletedClient) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& restroom = fixture.addRestroom("QR-001", 1500000);
    fixture.system->clientService().remove(client.id());

    expectCode(
        [&] {
            fixture.system->rentalService().create(
                client.id(), {restroom.id()}, Date(2026, 12, 1),
                Date(2026, 12, 2), "Calle 1");
        },
        "MSG-024");
}

TEST(RentalServiceTest, RejectsReservedRestroomAtomically) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& r1 = fixture.addRestroom("QR-001", 1500000);
    PortableRestroom& r2 = fixture.addRestroom("QR-002", 2000000);

    fixture.system->rentalService().create(client.id(), {r1.id()},
                                           Date(2026, 12, 1),
                                           Date(2026, 12, 2), "Calle 1");

    expectCode(
        [&] {
            fixture.system->rentalService().create(
                client.id(), {r1.id(), r2.id()}, Date(2026, 12, 3),
                Date(2026, 12, 4), "Calle 2");
        },
        "MSG-029");

    EXPECT_EQ(r2.state(), RestroomState::DISPONIBLE);
    EXPECT_EQ(fixture.system->invoices().all().size(), 1U);
    EXPECT_EQ(fixture.system->rentals().all().size(), 1U);
}

TEST(RentalServiceTest, CancelBeforeStartRefundsInvoice) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& restroom = fixture.addRestroom("QR-001", 1500000);
    Rental& rental = fixture.system->rentalService().create(
        client.id(), {restroom.id()}, Date(2026, 12, 1), Date(2026, 12, 3),
        "Calle 1");

    EXPECT_TRUE(fixture.system->rentalService().cancel(rental.id()));
    EXPECT_EQ(rental.status(), RentalStatus::CANCELADO);
    EXPECT_EQ(restroom.state(), RestroomState::DISPONIBLE);

    Invoice* invoice = fixture.system->invoices().findByRental(rental.id());
    ASSERT_NE(invoice, nullptr);
    EXPECT_EQ(invoice->status(), InvoiceStatus::REFUNDED);
    EXPECT_TRUE(fixture.messages->contains("CancellationNotice"));
}

TEST(RentalServiceTest, CancelAfterStartDoesNotRefund) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& restroom = fixture.addRestroom("QR-001", 1500000);
    Rental& rental = fixture.system->rentalService().create(
        client.id(), {restroom.id()}, fixture.clock.today(),
        fixture.clock.today().addDays(1), "Calle 1");

    EXPECT_FALSE(fixture.system->rentalService().cancel(rental.id()));
    Invoice* invoice = fixture.system->invoices().findByRental(rental.id());
    ASSERT_NE(invoice, nullptr);
    EXPECT_EQ(invoice->status(), InvoiceStatus::PAID);
}

TEST(RentalServiceTest, ChangesAddressOnlyWhileActive) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& restroom = fixture.addRestroom("QR-001", 1500000);
    Rental& rental = fixture.system->rentalService().create(
        client.id(), {restroom.id()}, Date(2026, 12, 1), Date(2026, 12, 3),
        "Calle 1");

    fixture.system->rentalService().changeAddress(rental.id(), "Nueva 123");
    EXPECT_EQ(rental.address(), "Nueva 123");

    fixture.system->rentalService().cancel(rental.id());
    expectCode(
        [&] {
            fixture.system->rentalService().changeAddress(rental.id(),
                                                          "Otra 456");
        },
        "MSG-038");
}

TEST(RentalServiceTest, TickTransitionsAndReminders) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& restroom = fixture.addRestroom("QR-001", 1500000);
    Rental& rental = fixture.system->rentalService().create(
        client.id(), {restroom.id()}, Date(2026, 12, 1), Date(2026, 12, 3),
        "Calle 1");

    fixture.clock.advance(1);
    fixture.system->rentalService().tick();
    EXPECT_FALSE(fixture.messages->contains("DeliveryReminder"));

    fixture.clock.advance(1);
    fixture.system->rentalService().tick();
    EXPECT_TRUE(fixture.messages->contains("DeliveryReminder"));

    fixture.clock.advance(1);
    fixture.system->rentalService().tick();
    EXPECT_EQ(rental.status(), RentalStatus::VIGENTE);

    fixture.clock.advance(1);
    fixture.system->rentalService().tick();
    EXPECT_TRUE(fixture.messages->contains("PickupReminder"));

    fixture.clock.advance(1);
    fixture.system->rentalService().tick();
    EXPECT_EQ(rental.status(), RentalStatus::VIGENTE);

    fixture.clock.advance(1);
    fixture.system->rentalService().tick();
    EXPECT_EQ(rental.status(), RentalStatus::VENCIDO);
    EXPECT_EQ(restroom.state(), RestroomState::DISPONIBLE);
    EXPECT_TRUE(fixture.messages->contains("ExpiryNotice"));
}

TEST(RentalServiceTest, TickIsIdempotent) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& restroom = fixture.addRestroom("QR-001", 1500000);
    fixture.system->rentalService().create(
        client.id(), {restroom.id()}, fixture.clock.today(),
        fixture.clock.today().addDays(1), "Calle 1");

    fixture.clock.advance(2);
    fixture.system->rentalService().tick();
    const int sent = fixture.messages->countContaining("ExpiryNotice");
    fixture.system->rentalService().tick();

    EXPECT_EQ(sent, 1);
    EXPECT_EQ(fixture.messages->countContaining("ExpiryNotice"), 1);
}

TEST(RentalServiceTest, ClientRemovalBlockedByActiveRental) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& restroom = fixture.addRestroom("QR-001", 1500000);
    fixture.system->rentalService().create(
        client.id(), {restroom.id()}, Date(2026, 12, 1), Date(2026, 12, 3),
        "Calle 1");

    expectCode([&] { fixture.system->clientService().remove(client.id()); },
               "MSG-035");
}

TEST(RentalServiceTest, RestroomRemovalBlockedWhenReserved) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& restroom = fixture.addRestroom("QR-001", 1500000);
    fixture.system->rentalService().create(
        client.id(), {restroom.id()}, Date(2026, 12, 1), Date(2026, 12, 3),
        "Calle 1");

    expectCode(
        [&] { fixture.system->restroomService().remove(restroom.id()); },
        "MSG-036");
}

TEST(RentalServiceTest, SoftDeletedEntitiesRemainInHistory) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& restroom = fixture.addRestroom("QR-001", 1500000);
    Rental& rental = fixture.system->rentalService().create(
        client.id(), {restroom.id()}, fixture.clock.today(),
        fixture.clock.today().addDays(1), "Calle 1");
    fixture.system->rentalService().cancel(rental.id());

    fixture.system->clientService().remove(client.id());
    fixture.system->restroomService().remove(restroom.id());

    EXPECT_TRUE(client.isDeleted());
    EXPECT_TRUE(restroom.isDeleted());
    EXPECT_EQ(rental.client().name(), "Acme");
    ASSERT_EQ(rental.restrooms().size(), 1U);
    EXPECT_EQ(rental.restrooms()[0]->code(), "QR-001");
}

TEST(RentalServiceTest, RateChangeDoesNotAffectIssuedInvoice) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& restroom = fixture.addRestroom("QR-001", 1500000);
    Rental& rental = fixture.system->rentalService().create(
        client.id(), {restroom.id()}, Date(2026, 12, 1), Date(2026, 12, 3),
        "Calle 1");
    Invoice* invoice = fixture.system->invoices().findByRental(rental.id());
    ASSERT_NE(invoice, nullptr);
    const long long original = invoice->total().cents();

    fixture.system->restroomService().update(restroom.id(), "QR-001",
                                             Money::fromCents(9999900));

    EXPECT_EQ(invoice->total().cents(), original);
}

TEST(RentalServiceTest, InvoiceNumbersAreSequential) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& r1 = fixture.addRestroom("QR-001", 1500000);
    PortableRestroom& r2 = fixture.addRestroom("QR-002", 2000000);

    Rental& first = fixture.system->rentalService().create(
        client.id(), {r1.id()}, Date(2026, 12, 1), Date(2026, 12, 2), "Calle 1");
    Rental& second = fixture.system->rentalService().create(
        client.id(), {r2.id()}, Date(2026, 12, 3), Date(2026, 12, 4), "Calle 2");

    EXPECT_EQ(fixture.system->invoices().findByRental(first.id())->number(),
              "F-0001");
    EXPECT_EQ(fixture.system->invoices().findByRental(second.id())->number(),
              "F-0002");
}
