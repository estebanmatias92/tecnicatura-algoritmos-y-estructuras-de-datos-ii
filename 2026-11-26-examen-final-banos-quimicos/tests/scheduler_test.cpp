#include <gtest/gtest.h>

#include "system_fixture.hpp"

using namespace qbgotec;
using namespace qbgotec::test;

TEST(SchedulerTest, DisabledDoesNotAdvance) {
    SystemFixture fixture;
    Scheduler& scheduler = fixture.system->scheduler();

    EXPECT_EQ(scheduler.update(0), 0);
    EXPECT_EQ(scheduler.update(5000), 0);
    EXPECT_EQ(fixture.clock.today().toString(), "2026-11-28");
}

TEST(SchedulerTest, EnabledAdvancesOneDayPerSecond) {
    SystemFixture fixture;
    Scheduler& scheduler = fixture.system->scheduler();
    scheduler.setEnabled(true);

    EXPECT_EQ(scheduler.update(0), 0);
    EXPECT_EQ(scheduler.update(1000), 1);
    EXPECT_EQ(fixture.clock.today().toString(), "2026-11-29");

    EXPECT_EQ(scheduler.update(1999), 0);
    EXPECT_EQ(scheduler.update(2000), 1);
    EXPECT_EQ(fixture.clock.today().toString(), "2026-11-30");
}

TEST(SchedulerTest, AccumulatesRemainder) {
    SystemFixture fixture;
    Scheduler& scheduler = fixture.system->scheduler();
    scheduler.setEnabled(true);

    EXPECT_EQ(scheduler.update(0), 0);
    EXPECT_EQ(scheduler.update(2500), 2);
    EXPECT_EQ(fixture.clock.today().toString(), "2026-11-30");

    EXPECT_EQ(scheduler.update(2999), 0);
    EXPECT_EQ(scheduler.update(3000), 1);
    EXPECT_EQ(fixture.clock.today().toString(), "2026-12-01");
}

TEST(SchedulerTest, DisablingDiscardsAccumulated) {
    SystemFixture fixture;
    Scheduler& scheduler = fixture.system->scheduler();
    scheduler.setEnabled(true);
    EXPECT_EQ(scheduler.update(0), 0);
    EXPECT_EQ(scheduler.update(1500), 1);

    scheduler.setEnabled(false);
    scheduler.setEnabled(true);
    EXPECT_EQ(scheduler.update(10000), 0);
    EXPECT_EQ(scheduler.update(10499), 0);
    EXPECT_EQ(fixture.clock.today().toString(), "2026-11-29");
}

TEST(SchedulerTest, AdvancingTriggersExpiry) {
    SystemFixture fixture;
    Client& client = fixture.addClient();
    PortableRestroom& restroom = fixture.addRestroom("QR-001", 1500000);
    Rental& rental = fixture.system->rentalService().create(
        client.id(), {restroom.id()}, fixture.clock.today(),
        fixture.clock.today().addDays(1), "Calle 1");

    Scheduler& scheduler = fixture.system->scheduler();
    scheduler.setEnabled(true);
    scheduler.update(0);
    scheduler.update(2000);

    EXPECT_EQ(rental.status(), RentalStatus::VENCIDO);
    EXPECT_EQ(restroom.state(), RestroomState::DISPONIBLE);
    EXPECT_TRUE(fixture.messages->contains("ExpiryNotice"));
}
