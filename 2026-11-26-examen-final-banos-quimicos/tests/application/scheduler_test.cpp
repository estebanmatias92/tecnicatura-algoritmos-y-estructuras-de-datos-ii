#include <gtest/gtest.h>

#include <vector>

#include "support/system_fixture.hpp"

using namespace qbgotec;
using namespace qbgotec::test;

TEST(SchedulerTest, DoesNotAdvanceToTodayOrPast) {
    SystemFixture fixture;
    Scheduler& scheduler = fixture.system->scheduler();

    EXPECT_TRUE(scheduler.advanceTo(fixture.clock.today()).empty());
    EXPECT_TRUE(scheduler.advanceTo(fixture.clock.today().addDays(-1)).empty());
    EXPECT_EQ(fixture.clock.today().toString(), "2026-11-28");
}

TEST(SchedulerTest, AdvancesOneDayAtATime) {
    SystemFixture fixture;
    const std::vector<Date> applied =
        fixture.system->scheduler().advanceTo(fixture.clock.today().addDays(3));

    ASSERT_EQ(applied.size(), 3u);
    EXPECT_EQ(applied[0].toString(), "2026-11-29");
    EXPECT_EQ(applied[1].toString(), "2026-11-30");
    EXPECT_EQ(applied[2].toString(), "2026-12-01");
    EXPECT_EQ(fixture.clock.today().toString(), "2026-12-01");
}

TEST(SchedulerTest, AdvancingTriggersExpiry) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& restroom = fixture.addRestroom("QR-001", 1500000);
    Rental& rental = fixture.system->rentalService().create(
        client.id(), {restroom.id()}, fixture.clock.today(),
        fixture.clock.today().addDays(1), "Calle 1");

    fixture.system->scheduler().advanceTo(fixture.clock.today().addDays(2));

    EXPECT_EQ(rental.status(), RentalStatus::VENCIDO);
    EXPECT_EQ(restroom.state(), RestroomState::DISPONIBLE);
    EXPECT_TRUE(fixture.messages->contains("ExpiryNotice"));
}

TEST(SchedulerTest, AdvancingReachesPendingRental) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& restroom = fixture.addRestroom("QR-001", 1500000);
    Rental& rental = fixture.system->rentalService().create(
        client.id(), {restroom.id()}, fixture.clock.today().addDays(2),
        fixture.clock.today().addDays(4), "Calle 1");
    EXPECT_EQ(rental.status(), RentalStatus::PENDIENTE);

    fixture.system->scheduler().advanceTo(fixture.clock.today().addDays(2));
    EXPECT_EQ(rental.status(), RentalStatus::VIGENTE);

    fixture.system->scheduler().advanceTo(fixture.clock.today().addDays(4));
    EXPECT_EQ(rental.status(), RentalStatus::VENCIDO);
}
