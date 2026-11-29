#include <gtest/gtest.h>

#include "domain/DomainError.hpp"
#include "domain/Rental.hpp"
#include "support/test_support.hpp"

using namespace qbgotec;
using namespace qbgotec::test;

namespace {

struct RentalFixture {
    SpyMessage message;
    Client client{1, "Acme", Contact(Channel::WhatsApp, "+5491155550001")};
    PortableRestroom r1{1, "QR-001", Money::fromCents(1500000)};
    PortableRestroom r2{2, "QR-002", Money::fromCents(2000000)};
    Date today{2026, 11, 28};
};

}  // namespace

TEST(RentalTest, CreationIsPendingAndReserves) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1}, Date(2026, 12, 1),
                  Date(2026, 12, 3), "Av. Siempre Viva 742", fixture.today,
                  fixture.message);

    EXPECT_EQ(rental.status(), RentalStatus::PENDIENTE);
    EXPECT_EQ(fixture.r1.state(), RestroomState::RESERVADO);
    EXPECT_EQ(rental.days(), 3);
    EXPECT_EQ(rental.total().cents(), 4500000);
}

TEST(RentalTest, CreationOnStartDayIsActive) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1}, fixture.today,
                  fixture.today.addDays(1), "Calle 1", fixture.today,
                  fixture.message);

    EXPECT_EQ(rental.status(), RentalStatus::VIGENTE);
    EXPECT_EQ(rental.days(), 2);
}

TEST(RentalTest, TotalUsesInclusiveDaysAndAllRestrooms) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1, &fixture.r2},
                  Date(2026, 12, 1), Date(2026, 12, 3), "Calle 1",
                  fixture.today, fixture.message);

    EXPECT_EQ(rental.total().toString(), "105000.00");
}

TEST(RentalTest, RejectsInvalidDates) {
    RentalFixture fixture;

    expectCode(
        [&] {
            Rental rental(1, fixture.client, {&fixture.r1},
                          fixture.today.addDays(-1), fixture.today.addDays(1),
                          "Calle 1", fixture.today, fixture.message);
        },
        "MSG-030");

    expectCode(
        [&] {
            Rental rental(1, fixture.client, {&fixture.r1},
                          fixture.today.addDays(6), fixture.today.addDays(7),
                          "Calle 1", fixture.today, fixture.message);
        },
        "MSG-031");

    expectCode(
        [&] {
            Rental rental(1, fixture.client, {&fixture.r1},
                          fixture.today.addDays(2), fixture.today.addDays(1),
                          "Calle 1", fixture.today, fixture.message);
        },
        "MSG-032");

    expectCode(
        [&] {
            Rental rental(1, fixture.client, {&fixture.r1}, fixture.today,
                          fixture.today.addDays(30), "Calle 1", fixture.today,
                          fixture.message);
        },
        "MSG-033");
}

TEST(RentalTest, AcceptsThirtyInclusiveDays) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1}, fixture.today,
                  fixture.today.addDays(29), "Calle 1", fixture.today,
                  fixture.message);
    EXPECT_EQ(rental.days(), 30);
}

TEST(RentalTest, RejectsInvalidRestroomSet) {
    RentalFixture fixture;

    expectCode(
        [&] {
            Rental rental(1, fixture.client, {}, Date(2026, 12, 1),
                          Date(2026, 12, 2), "Calle 1", fixture.today,
                          fixture.message);
        },
        "MSG-027");

    expectCode(
        [&] {
            Rental rental(1, fixture.client, {&fixture.r1, &fixture.r1},
                          Date(2026, 12, 1), Date(2026, 12, 2), "Calle 1",
                          fixture.today, fixture.message);
        },
        "MSG-028");
}

TEST(RentalTest, RejectsReservedRestroomWithoutReservingOthers) {
    RentalFixture fixture;
    fixture.r1.reserve();

    expectCode(
        [&] {
            Rental rental(1, fixture.client, {&fixture.r1, &fixture.r2},
                          Date(2026, 12, 1), Date(2026, 12, 2), "Calle 1",
                          fixture.today, fixture.message);
        },
        "MSG-029");

    EXPECT_EQ(fixture.r2.state(), RestroomState::DISPONIBLE);
}

TEST(RentalTest, RejectsEmptyAddress) {
    RentalFixture fixture;
    expectCode(
        [&] {
            Rental rental(1, fixture.client, {&fixture.r1}, Date(2026, 12, 1),
                          Date(2026, 12, 2), "   ", fixture.today,
                          fixture.message);
        },
        "MSG-034");
}

TEST(RentalTest, SendsDeliveryReminderOnlyOnPreviousDay) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1}, Date(2026, 12, 1),
                  Date(2026, 12, 3), "Calle 1", fixture.today, fixture.message);

    rental.tick(Date(2026, 11, 29));
    EXPECT_FALSE(fixture.message.has(NotificationEvent::DeliveryReminder));

    rental.tick(Date(2026, 11, 30));
    EXPECT_TRUE(fixture.message.has(NotificationEvent::DeliveryReminder));
    EXPECT_EQ(fixture.message.count(NotificationEvent::DeliveryReminder), 1);

    rental.tick(Date(2026, 11, 30));
    EXPECT_EQ(fixture.message.count(NotificationEvent::DeliveryReminder), 1);
}

TEST(RentalTest, SendsPickupReminderOnlyOnPreviousDay) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1}, Date(2026, 12, 1),
                  Date(2026, 12, 3), "Calle 1", fixture.today, fixture.message);

    rental.tick(Date(2026, 12, 1));
    EXPECT_FALSE(fixture.message.has(NotificationEvent::PickupReminder));

    rental.tick(Date(2026, 12, 2));
    EXPECT_TRUE(fixture.message.has(NotificationEvent::PickupReminder));
    EXPECT_EQ(fixture.message.count(NotificationEvent::PickupReminder), 1);
}

TEST(RentalTest, BecomesActiveAtStartDate) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1}, Date(2026, 12, 1),
                  Date(2026, 12, 3), "Calle 1", fixture.today, fixture.message);

    rental.tick(Date(2026, 11, 30));
    EXPECT_EQ(rental.status(), RentalStatus::PENDIENTE);

    rental.tick(Date(2026, 12, 1));
    EXPECT_EQ(rental.status(), RentalStatus::VIGENTE);
}

TEST(RentalTest, ExpiresAfterLastDayAndReleases) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1}, fixture.today,
                  fixture.today.addDays(1), "Calle 1", fixture.today,
                  fixture.message);

    rental.tick(fixture.today.addDays(1));
    EXPECT_EQ(rental.status(), RentalStatus::VIGENTE);
    EXPECT_FALSE(fixture.message.has(NotificationEvent::ExpiryNotice));

    rental.tick(fixture.today.addDays(2));
    EXPECT_EQ(rental.status(), RentalStatus::VENCIDO);
    EXPECT_EQ(fixture.r1.state(), RestroomState::DISPONIBLE);
    EXPECT_TRUE(fixture.message.has(NotificationEvent::ExpiryNotice));
}

TEST(RentalTest, TickIsIdempotent) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1}, fixture.today,
                  fixture.today.addDays(1), "Calle 1", fixture.today,
                  fixture.message);

    rental.tick(fixture.today.addDays(2));
    rental.tick(fixture.today.addDays(2));
    rental.tick(fixture.today.addDays(5));

    EXPECT_EQ(rental.status(), RentalStatus::VENCIDO);
    EXPECT_EQ(fixture.message.count(NotificationEvent::ExpiryNotice), 1);
}

TEST(RentalTest, CancelBeforeStartRefunds) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1}, Date(2026, 12, 1),
                  Date(2026, 12, 3), "Calle 1", fixture.today, fixture.message);

    EXPECT_TRUE(rental.cancel(fixture.today));
    EXPECT_EQ(rental.status(), RentalStatus::CANCELADO);
    EXPECT_EQ(fixture.r1.state(), RestroomState::DISPONIBLE);
    EXPECT_TRUE(fixture.message.has(NotificationEvent::CancellationNotice));
}

TEST(RentalTest, CancelAfterStartDoesNotRefund) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1}, fixture.today,
                  fixture.today.addDays(1), "Calle 1", fixture.today,
                  fixture.message);

    EXPECT_FALSE(rental.cancel(fixture.today));
    EXPECT_EQ(rental.status(), RentalStatus::CANCELADO);
}

TEST(RentalTest, CancelTerminalIsRejected) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1}, fixture.today,
                  fixture.today.addDays(1), "Calle 1", fixture.today,
                  fixture.message);
    rental.tick(fixture.today.addDays(2));

    expectCode([&] { rental.cancel(fixture.today.addDays(2)); }, "MSG-037");
}

TEST(RentalTest, NotificationIsSentOnce) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1}, Date(2026, 12, 1),
                  Date(2026, 12, 3), "Calle 1", fixture.today, fixture.message);

    rental.notify(NotificationEvent::InvoiceNotice, "factura");
    rental.notify(NotificationEvent::InvoiceNotice, "factura");
    EXPECT_EQ(fixture.message.count(NotificationEvent::InvoiceNotice), 1);
    EXPECT_TRUE(rental.hasSent(NotificationEvent::InvoiceNotice));
}

TEST(RentalTest, ChangesAddressAndRejectsEmpty) {
    RentalFixture fixture;
    Rental rental(1, fixture.client, {&fixture.r1}, Date(2026, 12, 1),
                  Date(2026, 12, 3), "Calle 1", fixture.today, fixture.message);

    rental.changeAddress("Nueva 123");
    EXPECT_EQ(rental.address(), "Nueva 123");
    expectCode([&] { rental.changeAddress("  "); }, "MSG-034");
}
